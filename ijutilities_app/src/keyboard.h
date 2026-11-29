// Copyright 2014-2026 the IchigoJam authors. All rights reserved. MIT license.
#ifndef __KEYBOARD_H__
#define __KEYBOARD_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#include <windows.h>
#else
#include <unistd.h>
#include <pthread.h>
#endif

#define KEY_RING_SIZE 8192
static volatile unsigned char g_key_ring[KEY_RING_SIZE];
static volatile int g_key_head = 0;
static volatile int g_key_tail = 0;
#ifdef _WIN32
static CRITICAL_SECTION g_key_cs;
static int g_key_cs_init = 0;
#define IJ_KEY_LOCK() do { if (!g_key_cs_init) { InitializeCriticalSection(&g_key_cs); g_key_cs_init = 1; } EnterCriticalSection(&g_key_cs); } while(0)
#define IJ_KEY_UNLOCK() LeaveCriticalSection(&g_key_cs)
#else
static pthread_mutex_t g_key_mutex = PTHREAD_MUTEX_INITIALIZER;
#define IJ_KEY_LOCK() pthread_mutex_lock(&g_key_mutex)
#define IJ_KEY_UNLOCK() pthread_mutex_unlock(&g_key_mutex)
#endif
static int g_input_started = 0;

// --check mode state
static char g_chk_outbuf[256];
static int g_chk_outlen = 0;
static int g_chk_booted = 0;
static int g_chk_cur_lineno = 0;
static int g_chk_err_count = 0;
static char g_chk_inbuf[512];
static int g_chk_inpos = 0;
static int g_chk_inlen = 0;
static int g_chk_eof = 0;

static void ij_chk_finish(void) {
  int free_bytes = (IJB_SIZEOF_LIST - 2) - _g.listsize;
  fprintf(stdout, "CHECK_DONE:%d:%d\n", g_chk_err_count, free_bytes);
  fflush(stdout);
  _exit(0);
}

static int ij_chk_is_cmd_token(int code) {
  if (code == TOKEN_AT) return 1;
  if (code >= TOKEN_USR && code < N_TOKEN) return 1;
  return 0;
}

static void ij_chk_syntax_line(int lineno, const char* cmd) {
  char buf[512];
  snprintf(buf, sizeof(buf), "%s", cmd);
  pc = buf;
  _g.tokenmode = 0;

  while (pc && *pc) {
    token_getChar();
    if (*pc == '\0') break;
    if (*pc == ':') {
      pc++;
      continue;
    }
    if (*pc == '\'') {
      break;
    }

    Token t = token_get();
    if (t.code == TOKEN_REM_1 || t.code == TOKEN_REM_2 || t.code == TOKEN_ELSE) {
      break;
    } else if (t.code == TOKEN_AT) {
      while (*pc && *pc != ':') pc++;
      continue;
    } else if (t.code == TOKEN_VAR || t.code == TOKEN_ARRAY) {
      if (t.code == TOKEN_ARRAY) {
        int depth = 1;
        while (*pc && depth > 0) {
          if (*pc == '[') depth++;
          else if (*pc == ']') depth--;
          pc++;
        }
      }
      token_getChar();
      if (*pc != '=') {
        g_chk_err_count++;
        fprintf(stdout, "ERR:%d:Syntax error\n", lineno);
        fflush(stdout);
        return;
      }
    } else if (!ij_chk_is_cmd_token(t.code)) {
      g_chk_err_count++;
      fprintf(stdout, "ERR:%d:Syntax error\n", lineno);
      fflush(stdout);
      return;
    }

    // Check remaining tokens in the statement up to ':' or '\'' or end of line
    int is_print = (t.code == TOKEN_PRINT_1 || t.code == TOKEN_PRINT_2);
    int prev_is_val = 0;
    int paren_depth = 0;
    while (*pc) {
      token_getChar();
      if (*pc == '\0' || *pc == ':') break;
      if (*pc == '\'') return;
      if (*pc == ',' || *pc == ';') {
        pc++;
        prev_is_val = 0;
        continue;
      }
      if (*pc == '"') {
        pc++;
        while (*pc && *pc != '"') pc++;
        if (*pc == '"') pc++;
        prev_is_val = 1;
        continue;
      }
      const char* prev_pc = pc;
      Token nt = token_get();
      if (nt.code == TOKEN_ERROR) {
        g_chk_err_count++;
        fprintf(stdout, "ERR:%d:Syntax error\n", lineno);
        fflush(stdout);
        return;
      }
      if (nt.code == TOKEN_THEN) {
        // After THEN, either a line number or another statement
        prev_is_val = 0;
        continue;
      }
      if (nt.code == TOKEN_PAREN_B || nt.code == TOKEN_ARRAY || (pc > prev_pc && pc[-1] == '(')) {
        paren_depth++;
        prev_is_val = 0;
        continue;
      }
      if (nt.code == TOKEN_PAREN_E || nt.code == TOKEN_ARRAY_E) {
        paren_depth--;
        if (paren_depth < 0) {
          g_chk_err_count++;
          fprintf(stdout, "ERR:%d:Syntax error\n", lineno);
          fflush(stdout);
          return;
        }
        prev_is_val = 1;
        continue;
      }
      int cur_is_val = (nt.code == TOKEN_VAR || nt.code == TOKEN_NUMBER || nt.code == TOKEN_STRING);
      if (prev_is_val && cur_is_val && !is_print) {
        g_chk_err_count++;
        fprintf(stdout, "ERR:%d:Syntax error\n", lineno);
        fflush(stdout);
        return;
      }
      prev_is_val = cur_is_val;
    }
  }
}

static void ij_chk_read_next_line(void) {
  while (1) {
    if (!fgets(g_chk_inbuf, sizeof(g_chk_inbuf) - 2, stdin)) {
      g_chk_eof = 1;
      ij_chk_finish();
      return;
    }
    size_t len = strlen(g_chk_inbuf);
    while (len > 0 && (g_chk_inbuf[len - 1] == '\n' || g_chk_inbuf[len - 1] == '\r')) {
      g_chk_inbuf[--len] = '\0';
    }
    // Skip empty lines or non-numbered direct commands (like RUN/LIST) during static program check
    const char* p = g_chk_inbuf;
    while (*p == ' ' || *p == '\t') p++;
    if (!isdigit((unsigned char)*p)) {
      continue;
    }
    g_chk_cur_lineno = atoi(p);
    while (isdigit((unsigned char)*p)) p++;
    ij_chk_syntax_line(g_chk_cur_lineno, p);

    g_chk_inbuf[len++] = '\n';
    g_chk_inbuf[len] = '\0';
    g_chk_inlen = (int)len;
    g_chk_inpos = 0;
    return;
  }
}

#ifdef _WIN32
static DWORD WINAPI ij_stdin_thread(LPVOID arg) {
  (void)arg;
  _setmode(_fileno(stdin), _O_BINARY);
  unsigned char ch;
  while (_read(_fileno(stdin), &ch, 1) == 1) {
    if (ch == '\r') {
      ch = '\n';
    }
    if (ch == 0x1b) {
      _g.key_flg_esc = 1;
    }
    IJ_KEY_LOCK();
    int next = (g_key_head + 1) % KEY_RING_SIZE;
    if (next != g_key_tail) {
      g_key_ring[g_key_head] = ch;
      g_key_head = next;
    }
    IJ_KEY_UNLOCK();
  }
  ExitProcess(0);
  return 0;
}
#else
static void* ij_stdin_thread(void* arg) {
  (void)arg;
  unsigned char ch;
  while (read(STDIN_FILENO, &ch, 1) == 1) {
    if (ch == '\r') {
      ch = '\n';
    }
    if (ch == 0x1b) {
      _g.key_flg_esc = 1;
    }
    IJ_KEY_LOCK();
    int next = (g_key_head + 1) % KEY_RING_SIZE;
    if (next != g_key_tail) {
      g_key_ring[g_key_head] = ch;
      g_key_head = next;
    }
    IJ_KEY_UNLOCK();
  }
  _exit(0);
  return NULL;
}
#endif

// --debug mode state
static int g_dbg_running = 0;
static int g_dbg_pending_run = 0;
static int g_dbg_step = 1;
static int g_dbg_last_line = -1;
static char* g_dbg_last_pc = NULL;
static int g_dbg_bps[64];
static int g_dbg_bp_count = 0;
static char g_dbg_outbuf[256];
static int g_dbg_outlen = 0;
static char g_dbg_inbuf[512];
static int g_dbg_inpos = 0;
static int g_dbg_inlen = 0;

static void ij_dbg_print_vars(void) {
  fprintf(stdout, "DBG_VARS:");
  for (int i = 0; i < 26; i++) {
    if (i > 0) fprintf(stdout, ",");
    fprintf(stdout, "%d", (int)var[IJB_SIZEOF_ARRAY + i]);
  }
  fprintf(stdout, "\n");
  fflush(stdout);
}

static void ij_dbg_flush_out(void) {
  if (g_dbg_outlen > 0) {
    g_dbg_outbuf[g_dbg_outlen] = '\0';
    fprintf(stdout, "DBG_OUT:%s\n", g_dbg_outbuf);
    fflush(stdout);
    g_dbg_outlen = 0;
  }
}

static void ij_dbg_parse_bps(const char* s) {
  g_dbg_bp_count = 0;
  while (*s && g_dbg_bp_count < 64) {
    while (*s && !isdigit((unsigned char)*s)) s++;
    if (!*s) break;
    g_dbg_bps[g_dbg_bp_count++] = atoi(s);
    while (isdigit((unsigned char)*s)) s++;
  }
}

static int ij_dbg_is_bp(int lineno) {
  for (int i = 0; i < g_dbg_bp_count; i++) {
    if (g_dbg_bps[i] == lineno) return 1;
  }
  return 0;
}

static int ij_debug_hook(void) {
  if (!g_debug_mode || !g_dbg_running) return 0;
  if (pc < list || pc >= list + _g.listsize) return 0;

  int index = 0;
  int cur_line = 0;
  while (index < _g.listsize) {
    int n = list_getNumber(index);
    if (n == 0) break;
    int len = list_getLength(index);
    char* line_start = list + index;
    char* line_end = list + index + 4 + len;
    if (pc >= line_start && pc < line_end) {
      cur_line = n;
      break;
    }
    index += len + 4;
  }
  if (cur_line == 0) return 0;

  // Same line multi-statement (':') continues without stopping unless jumped back
  if (cur_line == g_dbg_last_line && pc > g_dbg_last_pc) {
    return 0;
  }

  int should_stop = g_dbg_step || ij_dbg_is_bp(cur_line);
  if (!should_stop) {
    g_dbg_last_line = cur_line;
    g_dbg_last_pc = pc;
    return 0;
  }

  ij_dbg_flush_out();
  fprintf(stdout, "DBG_POS:%d\n", cur_line);
  ij_dbg_print_vars();

  char cmd[256];
  while (1) {
    if (!fgets(cmd, sizeof(cmd), stdin)) {
      _exit(0);
    }
    size_t clen = strlen(cmd);
    while (clen > 0 && (cmd[clen - 1] == '\n' || cmd[clen - 1] == '\r')) {
      cmd[--clen] = '\0';
    }
    if (strcmp(cmd, "STEP") == 0) {
      g_dbg_step = 1;
      g_dbg_last_line = cur_line;
      g_dbg_last_pc = pc;
      return 0;
    } else if (strcmp(cmd, "CONT") == 0) {
      g_dbg_step = 0;
      g_dbg_last_line = cur_line;
      g_dbg_last_pc = pc;
      return 0;
    } else if (strncmp(cmd, "BRKS", 4) == 0) {
      ij_dbg_parse_bps(cmd + 4);
    } else if (strcmp(cmd, "STOP") == 0) {
      return 1;
    }
  }
}

static void ij_dbg_read_next_line(void) {
  while (1) {
    if (!fgets(g_dbg_inbuf, sizeof(g_dbg_inbuf) - 2, stdin)) {
      _exit(0);
    }
    size_t len = strlen(g_dbg_inbuf);
    while (len > 0 && (g_dbg_inbuf[len - 1] == '\n' || g_dbg_inbuf[len - 1] == '\r')) {
      g_dbg_inbuf[--len] = '\0';
    }
    if (len == 0) continue;
    if (strncmp(g_dbg_inbuf, "BRKS", 4) == 0) {
      ij_dbg_parse_bps(g_dbg_inbuf + 4);
      continue;
    }
    if (strcmp(g_dbg_inbuf, "STOP") == 0) {
      _exit(0);
    }
    if (strcmp(g_dbg_inbuf, "RUN") == 0) {
      g_dbg_pending_run = 1;
      g_dbg_step = 1;
      g_dbg_last_line = -1;
      g_dbg_last_pc = NULL;
    } else if (strcmp(g_dbg_inbuf, "CONT") == 0) {
      strcpy(g_dbg_inbuf, "RUN");
      len = 3;
      g_dbg_pending_run = 1;
      g_dbg_step = 0;
      g_dbg_last_line = -1;
      g_dbg_last_pc = NULL;
    }
    g_dbg_inbuf[len++] = '\n';
    g_dbg_inbuf[len] = '\0';
    g_dbg_inlen = (int)len;
    g_dbg_inpos = 0;
    return;
  }
}

static void ij_start_input_thread(void) {
  if (g_check_mode || g_debug_mode) return;
  if (!g_input_started) {
    g_input_started = 1;
#ifdef _WIN32
    HANDLE h = CreateThread(NULL, 0, ij_stdin_thread, NULL, 0, NULL);
    if (h) CloseHandle(h);
#else
    pthread_t th;
    if (pthread_create(&th, NULL, ij_stdin_thread, NULL) == 0) {
      pthread_detach(th);
    }
#endif
  }
}

S_INLINE uint key_getKeyboardID() {
  return 0;
}

struct keyflg_def key_flg;
uint8 displaymode;

S_INLINE void key_init() {
  ij_start_input_thread();
}

S_INLINE void key_send_reset() {
}

S_INLINE void key_enable(uint8 b) {
  (void)b;
}

INLINE int key_btn(int n) {
  (void)n;
  return 0;
}

char* keybuf = (char*)RAM_KEYBUF + 1;

int key_getKey() {
  if (g_check_mode) {
    if (!g_chk_booted) {
      g_chk_booted = 1;
    }
    if (g_chk_inpos >= g_chk_inlen) {
      ij_chk_read_next_line();
    }
    return (unsigned char)g_chk_inbuf[g_chk_inpos++];
  }

  if (g_debug_mode) {
    if (g_dbg_running) {
      return -1; // Non-blocking for INKEY() during debug run
    }
    if (!g_chk_booted) {
      g_chk_booted = 1;
      fprintf(stdout, "DBG_READY\n");
      fflush(stdout);
    }
    if (g_dbg_inpos >= g_dbg_inlen) {
      ij_dbg_read_next_line();
    }
    unsigned char ch = (unsigned char)g_dbg_inbuf[g_dbg_inpos++];
    if (g_dbg_pending_run && ch == '\n') {
      g_dbg_pending_run = 0;
      g_dbg_running = 1;
    }
    return ch;
  }

  int ret = -1;
  IJ_KEY_LOCK();
  if (g_key_head != g_key_tail) {
    ret = (int)g_key_ring[g_key_tail];
    g_key_tail = (g_key_tail + 1) % KEY_RING_SIZE;
  }
  IJ_KEY_UNLOCK();
  if (ret < 0) {
    IJ_USLEEP(1000);
  }
  return ret;
}

void key_clearKey() {
  *keybuf = 0;
  IJ_KEY_LOCK();
  g_key_head = 0;
  g_key_tail = 0;
  IJ_KEY_UNLOCK();
}

void ij_uart_vram_poke(int cx, int cy, unsigned char ch) {
  if (g_check_mode || g_debug_mode) return;
  if (cx < 0 || cx >= 32 || cy < 0 || cy >= 24) return;
  unsigned char pkt[4];
  pkt[0] = 0x16;
  pkt[1] = (unsigned char)(32 + cx);
  pkt[2] = (unsigned char)(32 + cy);
  pkt[3] = ch;
  fwrite(pkt, 1, 4, stdout);
  fflush(stdout);
}

S_INLINE void uart_init() {
  _g.uartmode_txd = (g_check_mode || g_debug_mode) ? 1 : 2;
}

INLINE void IJB_uart(int16 txd, int16 rxd) {
  (void)txd;
  (void)rxd;
}

void uart_putc(char c) {
  if (g_debug_mode) {
    if (!g_dbg_running) {
      return;
    }
    if (c == '\n' || c == '\r') {
      g_dbg_outbuf[g_dbg_outlen] = '\0';
      if (strcmp(g_dbg_outbuf, "OK") == 0) {
        g_dbg_outlen = 0;
        ij_dbg_print_vars();
        fprintf(stdout, "DBG_END:OK\n");
        fflush(stdout);
        g_dbg_running = 0;
      } else if (strncmp(g_dbg_outbuf, "Break", 5) == 0 || strstr(g_dbg_outbuf, "error") != NULL) {
        char msg[256];
        snprintf(msg, sizeof(msg), "%s", g_dbg_outbuf);
        g_dbg_outlen = 0;
        ij_dbg_print_vars();
        fprintf(stdout, "DBG_END:ERR:%s\n", msg);
        fflush(stdout);
        g_dbg_running = 0;
      } else if (g_dbg_outlen > 0) {
        ij_dbg_flush_out();
      }
    } else if (g_dbg_outlen < (int)sizeof(g_dbg_outbuf) - 1) {
      if ((unsigned char)c >= 0x20) {
        g_dbg_outbuf[g_dbg_outlen++] = c;
      }
    }
    return;
  }
  if (g_check_mode) {
    if (c == '\n' || c == '\r') {
      g_chk_outbuf[g_chk_outlen] = '\0';
      if (g_chk_booted && g_chk_outlen > 0) {
        if (strcmp(g_chk_outbuf, "OK") != 0 &&
            strncmp(g_chk_outbuf, "IchigoJam BASIC", 15) != 0) {
          g_chk_err_count++;
          fprintf(stdout, "ERR:%d:%s\n", g_chk_cur_lineno, g_chk_outbuf);
          fflush(stdout);
        }
      }
      g_chk_outlen = 0;
    } else if (g_chk_outlen < (int)sizeof(g_chk_outbuf) - 1) {
      if ((unsigned char)c >= 0x20) {
        g_chk_outbuf[g_chk_outlen++] = c;
      }
    }
    return;
  }
  putchar((unsigned char)c);
  fflush(stdout);
}

void uart_bps(int n) {
  (void)n;
}

void put_chr(char c) {
  if (_g.uartmode_txd > 0) {
    uart_putc(c);
  }
  screen_putc(c);
}

INLINE int stopExecute() {
  return _g.key_flg_esc;
}

#endif
