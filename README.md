# Sonora

Sonora is a small desktop audio player with a classic hi-fi component look. It
plays local audio files through Qt Multimedia and includes a reorderable queue,
transport controls, seek and volume sliders, shuffle, and repeat.

## Build

Requirements: C++17, CMake 3.21+, Qt 6.2+ with Widgets and Multimedia.

```sh
cmake -S . -B build
cmake --build build
./build/sonora
```

Use **ADD TRACKS** to load audio files. Double-click a queue entry to play it.
Supported formats depend on the multimedia codecs available on your system.
