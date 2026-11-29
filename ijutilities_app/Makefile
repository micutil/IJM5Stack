# Copyright 2014-2026 the IchigoJam authors. All rights reserved. MIT license.
CC ?= clang
WIN_CC ?= x86_64-w64-mingw32-gcc
XCODE_SDK := /Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk
SDK_FLAG := $(if $(wildcard $(XCODE_SDK)),-isysroot $(XCODE_SDK),)
ARCH_FLAGS := -arch arm64 -arch x86_64
CFLAGS := -std=gnu99 -DC99 -O2 -DIJ_DEBUG_HOOK $(SDK_FLAG) $(ARCH_FLAGS)
WIN_CFLAGS := -std=gnu99 -DC99 -O2 -DIJ_DEBUG_HOOK

TARGET := IchigoJam_App
WIN_TARGET := IchigoJam_App.exe
IJUTILITIES_DST := ../../IJUtilities/$(TARGET)

all: $(TARGET)

$(TARGET): ../IchigoJam_BASIC/main.c src/config.h src/system.h src/keyboard.h src/flashstorage.h
	$(CC) $(CFLAGS) -I./src -I../IchigoJam_BASIC -I../console/src ../IchigoJam_BASIC/main.c -o $(TARGET) -lpthread
	rm -f $(IJUTILITIES_DST)
	cp $(TARGET) $(IJUTILITIES_DST)

win: $(WIN_TARGET)

$(WIN_TARGET): ../IchigoJam_BASIC/main.c src/config.h src/system.h src/keyboard.h src/flashstorage.h
	$(WIN_CC) $(WIN_CFLAGS) -I./src -I../IchigoJam_BASIC -I../console/src ../IchigoJam_BASIC/main.c -o $(WIN_TARGET)

clean:
	rm -f $(TARGET) $(WIN_TARGET)
