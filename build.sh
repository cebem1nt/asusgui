mkdir -p dist
echo "Building..."
gcc `pkg-config --cflags gtk+-3.0` -o dist/app src/main.c src/dbus.c src/platform.c `pkg-config --libs gtk+-3.0` `pkg-config --libs dbus-1`
echo "Build finished, running"
dist/app