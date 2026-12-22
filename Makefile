# Quick build entry points: make [debug|release|test|install|clean|help]
# Wraps the CMake presets (build/debug, build/release).

.DEFAULT_GOAL := debug

.PHONY: all debug release test install clean help

all: debug

debug:
	cmake --preset debug
	cmake --build --preset debug -- -j$$(nproc)
	@echo "Debug build ready: build/debug/bin/notepad-plus-plus-linux"

release:
	cmake --preset release
	cmake --build --preset release -- -j$$(nproc)
	@echo "Release build ready: build/release/bin/notepad-plus-plus-linux"

test: debug
	ctest --preset debug --output-on-failure

install: release
	sudo cmake --install build/release

clean:
	rm -rf build/debug build/release

help:
	@echo "Targets:"
	@echo "  debug     configure + build the debug preset (default)"
	@echo "  release   configure + build the release preset"
	@echo "  test      build debug and run ctest"
	@echo "  install   build release and install (sudo cmake --install, prefix /usr/local)"
	@echo "  clean     remove build/debug and build/release"
