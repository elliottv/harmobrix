# Harmobrix

A take on the classic brick-breaker formula with neon vector graphics and a reactive synth soundtrack.

![Gameplay](screenshot.jpg)

## Download

[GitHub releases](https://github.com/elliottv/harmobrix/releases/latest)

## Run from source

Requirements: `gcc`, `make`, `xxd`, [raylib](https://www.raylib.com) 6.2.

```sh
make run
make build
make clean
```

On macOS:

```sh
brew install raylib
make run
```

Run the editor:

```sh
make editor
```

Build debug APK (requires JDK 17 and the Android SDK/NDK):

```sh
make apk
```

Build for Windows (requires `mingw-w64` and `cmake`):

```sh
make windows
```

## License

[GPL-3.0](LICENSE.md)

## Credits

 - [raylib](https://www.raylib.com) 
 - [raygui](https://github.com/raysan5/raygui)
 - [raymob](https://github.com/Bigfoot71/raymob)
 - [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB).
