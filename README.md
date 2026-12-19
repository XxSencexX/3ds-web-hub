# 3DS Web Hub

3DS Web Hub is a small, MIT-licensed Nintendo 3DS homebrew launcher-style menu for web services such as YouTube and Roblox.

## Important compatibility note

This project does **not** port Roblox or YouTube to the 3DS. The 3DS cannot run the modern Roblox client, and its built-in browser is too old for many current websites. Web Hub provides a simple on-device menu and clear links so users can try the services through an available browser or a compatible network setup. Roblox gameplay requires a supported Roblox device; this app cannot bypass that requirement.

## Features

- Native 3DS homebrew UI using `libctru`
- YouTube and Roblox shortcut screens
- D-pad navigation and touch-friendly on-screen instructions
- No bundled copyrighted content, credentials, or network proxy
- MIT license

## Build

Install [devkitPro](https://devkitpro.org/) with the 3DS development packages, then run:

```sh
make
```

The build produces `3ds-web-hub.3dsx`. Copy it to the `/3ds/3ds-web-hub/` folder on an SD card and launch it with Homebrew Launcher.

## Controls

- D-pad Up/Down: select a service
- A: show the selected service link and compatibility note
- B: return to the menu
- START: exit

## Contributing

Pull requests are welcome. Please keep the project focused on legal homebrew utilities and do not include proprietary game code, DRM bypasses, or copyrighted media.

## License

MIT. See [LICENSE](LICENSE).
