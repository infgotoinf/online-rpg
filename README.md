[![Build Project - Linux](https://github.com/infgotoinf/online-rpg/actions/workflows/build_linux.yml/badge.svg)](https://github.com/infgotoinf/online-rpg/actions/workflows/build_linux.yml)
[![Build Project - Windows](https://github.com/infgotoinf/online-rpg/actions/workflows/build_windows.yml/badge.svg)](https://github.com/infgotoinf/online-rpg/actions/workflows/build_windows.yml)
[![Build Project - WebAssembly](https://github.com/infgotoinf/online-rpg/actions/workflows/build_webassembly.yml/badge.svg)](https://github.com/infgotoinf/online-rpg/actions/workflows/build_webassembly.yml)


![Online RPG](./assets/logo.png)

Online RPG. Right now you can only create an accont or login into existing one stored in SQLite database and create or host a lobby. You connect to a lobby with a code generated upon lobby creation. Right now you can't do anything in lobby, but to copy a code. Connection is made with just C sockets.

![login](./screenshots/login.png)
![main_menu](./screenshots/main_menu.png)
![join](./screenshots/join.png)
![room](./screenshots/room.png)

<!-- _[![YouTube trailer](https://img.youtube.com/vi/VIDEO_ID/0.jpg)](https://www.youtube.com/watch?v=VIDEO_ID)_ -->
<!-- _[![YouTube Gameplay](https://img.youtube.com/vi/VIDEO_ID/0.jpg)](https://www.youtube.com/watch?v=VIDEO_ID)_ -->
<!-- _[itch.io Release](https://link)_ -->
<!-- _[Steam Release](https://link)_ -->

## Build dependencies

> [!NOTE]
> You need emscripten only if you build for the Web.

### Windows

You must install [MSYS2](https://www.msys2.org/) and launch **UCRT64** console in order to install dependencies and build the project:
```
pacman -S mingw-w64-ucrt-x86_64-gcc \
    mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja make \
    mingw-w64-ucrt-x86_64-emscripten
```

### Generic GNU/Linux

Follow [official raylib guide](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux)

### NixOS

Install [direnv](https://github.com/nix-community/nix-direnv) and run inside project folder:

```
direnv allow
```

### MacOS

Follow [official raylib guide](https://github.com/raysan5/raylib/wiki/Working-on-macOS)

## Build instructions

`make build` - build the game
`make run` - run the game
`make help` - view help options

## Made with

### Libraries and other assets

- [Raylib](https://www.raylib.com/index.html): Zlib
- [Raygui](https://github.com/raysan5/raygui): Zlib
- [SQLite3](https://sqlite.org/index.html): public domain
- [curl](https://curl.se/): curl License (MIT-like)

### Programs

- [Krita](https://krita.org/)

<!-- ## Controls -->

<!-- | Key | Action | -->
<!-- | --- | ------ | -->
<!-- | $(Key) | $(Action) | -->
<!-- | $(Key) | $(Action) | -->
<!-- | $(Key) | $(Action) | -->
