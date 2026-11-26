include config.mk

SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)
DEP := $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ) | build
	@echo $(MSG)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

install: $(TARGET)
	@mkdir -p $(INSTALL)
	cp $(TARGET) "$(INSTALL)/"

uninstall:
	@rm -f "$(INSTALL)/$(notdir TARGET)"

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	@mkdir -p build

clean:
	@rm -rf build

-include $(DEP)

.PHONY: all install uninstall clean
