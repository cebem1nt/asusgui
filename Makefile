CC = clang

CFLAGS = -Wall -Wextra $(shell pkg-config --cflags gtk+-3.0)
LDFLAGS = $(shell pkg-config --libs gtk+-3.0) $(shell pkg-config --libs dbus-1)

SRC = src/main.c src/dbus.c src/platform.c
OUT_DIR = dist

TARGET = $(OUT_DIR)/asusgui

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

run: $(TARGET)
	$(TARGET)

debug: $(TARGET)
	GTK_DEBUG=interactive $(TARGET)

# Clean target
clean:
	rm -rf $(OUT_DIR)