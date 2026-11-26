# Compilation mode.
MODE ?= debug

# Build artifacts.
TARGET  := build/clgain.clap
INSTALL := $(HOME)/.clap

# Compiler options.
CC ?= gcc

# Flags.
CPPFLAGS := -I./src/ -I./clap/include
CFLAGS   := -std=gnu23 -pedantic -Wall -Wextra -fPIC
LDFLAGS  := -shared

# Mode specific flags.
ifeq ($(MODE),debug)
	CPPFLAGS += -DDEBUG
	CFLAGS   += -ggdb -O0
	LDFLAGS  +=
	MSG      := "Building in DEBUG mode..."
else
	CPPFLAGS += -DNDEBUG
	CFLAGS   += -O3 -march=native -s
	LDFLAGS  += -s
	MSG      := "Building in RELEASE mode..."
endif
