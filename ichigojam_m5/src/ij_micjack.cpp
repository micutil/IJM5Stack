#include "ij_micjack.h"
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WiFiUdp.h>
#include <Preferences.h>
#include <time.h>

extern "C" {
  void ij_push_key(unsigned char ch);
}

static Preferences g_mj_prefs;
static char g_mj_line[512];
static int g_mj_pos = 0;
static String g_aplist[10];

static bool g_mj_posting = false;
static bool g_mj_post_ssl = false;
static String g_mj_post_url;
static String g_mj_post_body;

static void mj_reply_raw(const char* s) {
  if (!s) return;
  while (*s) {
    ij_push_key((unsigned char)*s++);
  }
}

static void mj_reply_line(const char* s) {
  mj_reply_raw(s);
  ij_push_key('\n');
}

static void mj_reply_comment(const String& s) {
  ij_push_key('\'');
  mj_reply_raw(s.c_str());
  ij_push_key('\n');
}

static String normalize_url(const String& raw, bool ssl) {
  String u = raw;
  u.trim();
  if (u.startsWith("http://") || u.startsWith("https://")) {
    return u;
  }
  return (ssl ? "https://" : "http://") + u;
}

static void mj_http_get(const String& raw_url, bool ssl) {
  if (WiFi.status() != WL_CONNECTED) {
    mj_reply_comment("ERR: WiFi not connected");
    return;
  }
  String url = normalize_url(raw_url, ssl);
  HTTPClient http;
  http.setTimeout(10000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setUserAgent("MixJuice/1.0");
  bool ok = false;
  if (ssl) {
    WiFiClientSecure client;
    client.setInsecure();
    ok = http.begin(client, url);
    if (ok) {
      int code = http.GET();
      if (code > 0) {
        String body = http.getString();
        mj_reply_raw(body.c_str());
        if (!body.endsWith("\n")) ij_push_key('\n');
      } else {
        mj_reply_comment("ERR: HTTP " + String(code));
      }
      http.end();
    }
  } else {
    WiFiClient client;
    ok = http.begin(client, url);
    if (ok) {
      int code = http.GET();
      if (code > 0) {
        String body = http.getString();
        mj_reply_raw(body.c_str());
        if (!body.endsWith("\n")) ij_push_key('\n');
      } else {
        mj_reply_comment("ERR: HTTP " + String(code));
      }
      http.end();
    }
  }
  if (!ok) {
    mj_reply_comment("ERR: begin failed");
  }
}

static void mj_http_post(const String& raw_url, const String& body, bool ssl) {
  if (WiFi.status() != WL_CONNECTED) {
    mj_reply_comment("ERR: WiFi not connected");
    return;
  }
  String url = normalize_url(raw_url, ssl);
  HTTPClient http;
  http.setTimeout(10000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setUserAgent("MixJuice/1.0");
  bool ok = false;
  if (ssl) {
    WiFiClientSecure client;
    client.setInsecure();
    ok = http.begin(client, url);
    if (ok) {
      http.addHeader("Content-Type", "application/x-www-form-urlencoded");
      int code = http.POST(body);
      if (code > 0) {
        String res = http.getString();
        mj_reply_raw(res.c_str());
        if (!res.endsWith("\n")) ij_push_key('\n');
      } else {
        mj_reply_comment("ERR: HTTP " + String(code));
      }
      http.end();
    }
  } else {
    WiFiClient client;
    ok = http.begin(client, url);
    if (ok) {
      http.addHeader("Content-Type", "application/x-www-form-urlencoded");
      int code = http.POST(body);
      if (code > 0) {
        String res = http.getString();
        mj_reply_raw(res.c_str());
        if (!res.endsWith("\n")) ij_push_key('\n');
      } else {
        mj_reply_comment("ERR: HTTP " + String(code));
      }
      http.end();
    }
  }
  if (!ok) {
    mj_reply_comment("ERR: begin failed");
  }
}

static void mj_handle_command(const String& cmd_raw) {
  String cmd = cmd_raw;
  cmd.trim();

  if (g_mj_posting) {
    if (cmd.equalsIgnoreCase("MJ POST END") || cmd.equalsIgnoreCase("MJ POSTS END")) {
      g_mj_posting = false;
      mj_http_post(g_mj_post_url, g_mj_post_body, g_mj_post_ssl);
      g_mj_post_body = "";
      return;
    }
    if (cmd.equalsIgnoreCase("MJ POST CANCEL") || cmd.equalsIgnoreCase("MJ POSTS CANCEL") ||
        cmd.equalsIgnoreCase("MJ POST STOP") || cmd.equalsIgnoreCase("MJ POSTS STOP")) {
      g_mj_posting = false;
      g_mj_post_body = "";
      mj_reply_comment("POST CANCELED");
      return;
    }
    if (g_mj_post_body.length() > 0) g_mj_post_body += "\n";
    g_mj_post_body += cmd_raw;
    return;
  }

  String upper = cmd;
  upper.toUpperCase();
  if (!upper.startsWith("MJ ")) return;
  String arg = cmd.substring(3);
  arg.trim();
  String argU = arg;
  argU.toUpperCase();

  if (argU == "MJVER") {
    mj_reply_comment("MicJack-M5 1.4");
  } else if (argU == "PCT" || argU == "APS" || argU == "APC") {
    if (WiFi.status() == WL_CONNECTED) {
      mj_reply_comment("1 (" + WiFi.localIP().toString() + ")");
    } else {
      mj_reply_comment("0");
    }
  } else if (argU == "LIP") {
    mj_reply_comment(WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : "0.0.0.0");
  } else if (argU == "MAC" || argU == "MACADDR") {
    mj_reply_comment(WiFi.macAddress());
  } else if (argU == "SSID") {
    if (g_mj_prefs.begin("micjack", true)) {
      String s = g_mj_prefs.getString("ssid", "");
      g_mj_prefs.end();
      mj_reply_comment(s);
    }
  } else if (argU == "APD") {
    WiFi.disconnect(false);
    mj_reply_comment("DISCONNECTED");
  } else if (argU == "APL") {
    if (WiFi.getMode() != WIFI_STA) {
      WiFi.mode(WIFI_STA);
      delay(100);
    }
    if (WiFi.status() != WL_CONNECTED) {
      WiFi.disconnect(false);
      delay(100);
    }
    int n = WiFi.scanNetworks();
    if (n <= 0) {
      mj_reply_comment("NO AP (" + String(n) + ")");
    } else {
      for (int i = 0; i < 10; i++) g_aplist[i] = "";
      for (int i = 0; i < n && i < 16; i++) {
        String s = WiFi.SSID(i);
        if (i < 10) {
          g_aplist[i] = s;
          mj_reply_comment(String(i) + ":" + s + " (" + String(WiFi.RSSI(i)) + "dBm)");
        } else {
          mj_reply_comment(s + " (" + String(WiFi.RSSI(i)) + "dBm)");
        }
      }
    }
    WiFi.scanDelete();
  } else if (argU.startsWith("APC ") || argU.startsWith("APS ")) {
    String rest = arg.substring(4);
    rest.trim();
    int sp = rest.indexOf(' ');
    String ssid = (sp >= 0) ? rest.substring(0, sp) : rest;
    String pwd = (sp >= 0) ? rest.substring(sp + 1) : "";
    ssid.trim();
    pwd.trim();
    if (ssid.length() == 1 && ssid[0] >= '0' && ssid[0] <= '9') {
      int apn = ssid[0] - '0';
      if (g_aplist[apn].length() > 0) {
        ssid = g_aplist[apn];
      }
    }
    if (g_mj_prefs.begin("micjack", false)) {
      g_mj_prefs.putString("ssid", ssid);
      g_mj_prefs.putString("pwd", pwd);
      g_mj_prefs.end();
    }
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid.c_str(), pwd.c_str());
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) {
      delay(100);
    }
    if (WiFi.status() == WL_CONNECTED) {
      mj_reply_comment("CONNECTED " + WiFi.localIP().toString());
    } else {
      mj_reply_comment("ERR: CONNECT TIMEOUT");
    }
  } else if (argU.startsWith("GETS ")) {
    mj_http_get(arg.substring(5), true);
  } else if (argU.startsWith("GET ")) {
    mj_http_get(arg.substring(4), false);
  } else if (argU.startsWith("GKP ")) {
    String id = arg.substring(4);
    id.trim();
    mj_http_get("kidspod.club/mj/" + id, true);
  } else if (argU.startsWith("PKP ")) {
    String id = arg.substring(4);
    id.trim();
    g_mj_post_url = "kidspod.club/mj/" + id;
    g_mj_post_body = "";
    g_mj_post_ssl = true;
    g_mj_posting = true;
    mj_reply_line("LIST");
  } else if (argU.startsWith("POSTS START ")) {
    g_mj_post_url = arg.substring(12);
    g_mj_post_body = "";
    g_mj_post_ssl = true;
    g_mj_posting = true;
  } else if (argU.startsWith("POST START ")) {
    g_mj_post_url = arg.substring(11);
    g_mj_post_body = "";
    g_mj_post_ssl = false;
    g_mj_posting = true;
  } else if (argU.startsWith("UDP ")) {
    if (WiFi.status() != WL_CONNECTED) {
      mj_reply_comment("ERR: WiFi not connected");
      return;
    }
    String rest = arg.substring(4);
    rest.trim();
    int sp1 = rest.indexOf(' ');
    int sp2 = (sp1 >= 0) ? rest.indexOf(' ', sp1 + 1) : -1;
    if (sp1 > 0 && sp2 > sp1) {
      String host = rest.substring(0, sp1);
      int port = rest.substring(sp1 + 1, sp2).toInt();
      String msg = rest.substring(sp2 + 1);
      WiFiUDP udp;
      if (udp.beginPacket(host.c_str(), (uint16_t)port)) {
        udp.print(msg);
        udp.endPacket();
        mj_reply_comment("UDP OK");
      } else {
        mj_reply_comment("ERR: UDP FAIL");
      }
    }
  } else if (argU == "NTP") {
    if (WiFi.status() != WL_CONNECTED) {
      mj_reply_comment("ERR: WiFi not connected");
      return;
    }
    configTime(9 * 3600, 0, "ntp.jst.mfeed.ad.jp", "pool.ntp.org");
    struct tm timeinfo;
    if (getLocalTime(&timeinfo, 5000)) {
      char buf[32];
      strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
      mj_reply_comment(String(buf));
    } else {
      mj_reply_comment("ERR: NTP TIMEOUT");
    }
  } else {
    mj_reply_comment("ERR: UNKNOWN MJ CMD");
  }
}

void ij_micjack_init(void) {
  if (g_mj_prefs.begin("micjack", true)) {
    String ssid = g_mj_prefs.getString("ssid", "");
    String pwd = g_mj_prefs.getString("pwd", "");
    g_mj_prefs.end();
    if (ssid.length() > 0) {
      WiFi.mode(WIFI_STA);
      WiFi.begin(ssid.c_str(), pwd.c_str());
    }
  }
}

void ij_micjack_feed_byte(uint8_t b) {
  if (b == '\r' || b == '\n') {
    if (g_mj_pos > 0) {
      g_mj_line[g_mj_pos] = '\0';
      g_mj_pos = 0;
      if (g_mj_posting || strncasecmp(g_mj_line, "MJ ", 3) == 0) {
        mj_handle_command(String(g_mj_line));
      }
    }
    return;
  }
  if (b >= 0x20 && g_mj_pos < (int)sizeof(g_mj_line) - 1) {
    g_mj_line[g_mj_pos++] = (char)b;
  } else if (b < 0x20) {
    // Control bytes like 0x13/0x15/0x16 reset partial line capture
    g_mj_pos = 0;
  }
}
