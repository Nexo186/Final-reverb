# Final Reverb

Final Reverb is the source repository for **Sonora**, a lightweight desktop
audio player with a classic hi-fi component interface.

Built with C++17 and Qt 6, Sonora plays local audio files and keeps playback
simple: add tracks, arrange the queue, and use the familiar transport controls.

## Features

- Local audio-file playback with Qt Multimedia
- Reorderable, file-droppable playback queue
- Play, pause, previous, and next controls
- Seek bar and elapsed/duration display
- Volume control
- Shuffle and repeat modes
- Keyboard shortcuts for playback and seeking
- Vintage stereo-component interface

## Supported formats

Audio format support depends on the Qt Multimedia backend and codecs installed
on your system. MP3, WAV, OGG, FLAC, M4A, AAC, and WMA are accepted by the file
picker.

## Requirements

- C++17-compatible compiler
- CMake 3.21 or newer
- Qt 6.2 or newer with the `Widgets` and `Multimedia` modules

## Build and run

```sh
cmake -S . -B build
cmake --build build
./build/sonora
```

On Linux, install the Qt development packages and multimedia plugins provided
by your distribution. Package names vary, but commonly include Qt 6 Widgets,
Qt 6 Multimedia, CMake, and a C++ compiler.

## Usage

1. Use **ADD TRACKS** or drag audio files into the window.
2. Double-click a queue entry to play it.
3. Drag queue entries to reorder them.
4. Use **REMOVE** or **CLEAR QUEUE** to manage the list.

| Shortcut | Action |
| --- | --- |
| Space | Play or pause |
| Right arrow | Seek forward 5 seconds |
| Left arrow | Seek backward 5 seconds |

## License

Final Reverb is licensed under the [Apache License 2.0](LICENSE).
