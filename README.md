# MMRY Clipboard Manager

A fast, lightweight clipboard manager written in C++ with X11 support.

## Building

### Option 1: Using Make
```bash
# Build the project
make

# Or build and run
make run

# Clean build artifacts
make clean

# Install to system
make install

# Run tests
make test

# See all options
make help
```

### Option 2: Using Build Script (Recommended)

**Note!**\
If you get:\
CMake Error: The source directory "/home/baiguai/documents/development/cpp/mmry" does not appear to contain CMakeLists.txt.\
Try deleting the build directories and try again.

```bash
# Build using the script
./build.sh

# Build Windows executable
./build-windows.sh

# Release Build using the script
./build.sh r

# Release Build Windows executable
./build-windows.sh r

# Build and run
./run.sh
```


### Option 3: Using CMake directly
```bash
mkdir build && cd build
cmake ..
make
```

## Portability

This project uses **relative paths** throughout, making it fully portable:

- All test scripts use `$(dirname "$0")/..` to reference project root
- No hardcoded absolute paths in build system
- CMake configuration is location-independent
- Makefile works from any directory containing the project

Simply copy the entire project directory to any location and it will build and run without modifications.

## Usage

Start the application:
```bash
./build/bin/mmry_cpp
# or
make run
# or (if installed)
mmry_cpp
```

### Hotkeys
Defaults shown below; all bindings are configurable in `config/keys.conf`.

- `Ctrl+Alt+C` - Show/hide clipboard window
- `?` - Show help dialog
- `m` - Bookmark dialogs (`a` adds a child group, `l`/`h` enter/leave groups)
- `` ` `` - View bookmarks (`l`/`h` enter/leave groups)
- `/` - Filter clipboard items
- `Escape` - Hide window
- `Shift+Q` - Quit application

### Configuration
Configuration files are stored in `data` beside the executable.

Key bindings and help topics come from `config/keys.conf`. The build scripts copy it to `build/bin/data/keys.conf` and `build-windows/data/keys.conf`. At runtime MMRY loads `<executable directory>/data/keys.conf`, with `data/keys.conf` and `config/keys.conf` as development fallbacks. If no file is found, defaults are written to `<executable directory>/data/keys.conf`.

The file has three sections: `[settings]` for help filter prefixes, `[keys]` for action-to-key bindings, and `[help]` for help sections/topics. Multiple bindings for one action are comma separated.

## Testing

Run the test suite:
```bash
make test
# or
./tests/test_build.sh
```

Individual tests can be run:
```bash
./tests/test_basic_functionality.sh
./tests/test_clipboard_operations.sh
# etc.
```

## Dependencies

- CMake 3.16+
- C++17 compiler (GCC, Clang)
- X11 libraries (Linux)
- Cocoa/CoreFoundation (macOS)
- User32/Kernel32/GDI32 (Windows)
