# SUM PLAYER

<<<<<<< HEAD
A native desktop media player built from scratch in C++ — hardware-accelerated
decoding, full subtitle support (text and bitmap), multi-audio track switching,
playlists, and a custom Qt-based UI. Built as a from-scratch systems programming
project, comparable in engineering scope to VLC/mpv rather than a tutorial toy.

![SUM PLAYER screenshot](Docs/Screenshot02.png)
![SUM PLAYER screenshot](Docs/Screenshot03.png)

## Features

- **Hardware-accelerated video decode** (D3D11VA) with automatic software fallback
- **Multi-audio track switching**, gapless, with no interruption to playback
- **Full subtitle support**:
  - Text subtitles (SRT, ASS/SSA) rendered via [libass](https://github.com/libass/libass)
  - Bitmap subtitles (PGS/Blu-ray) with correct signal-driven timing
  - Load external subtitle files at runtime
  - Adjustable subtitle text size
- **Playlists** — create, rename, delete; add local video files; thumbnails
  generated automatically; persists across restarts (cleared with cache)
- **Playback controls** — seek (click-anywhere progress bar), loop, aspect
  ratio modes (Fit / Fill / 16:9 / 4:3 / 1:1 / 2.35:1), volume with mute
- **Fullscreen** with auto-hiding controls
- **Settings** — subtitle size, default volume, persisted between sessions

## Built with

- **C++17**, MSVC toolchain, CMake
- **Qt6** (Widgets) — application UI
- **FFmpeg** — demuxing, decoding, format handling (GPL build)
- **libass** — subtitle rendering
- **vcpkg** — dependency management for libass and its dependencies

## Building from source

### Prerequisites

- Visual Studio 2022 Build Tools (MSVC, C++ workload)
- CMake 3.20+
- Qt 6 (Widgets, Multimedia)
- FFmpeg (GPL shared build) — [gyan.dev builds](https://www.gyan.dev/ffmpeg/builds/) recommended
- [vcpkg](https://github.com/microsoft/vcpkg) with `libass` installed

### Steps

```powershell
# Install libass via vcpkg
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg.exe install libass:x64-windows

# Clone and configure SumPlayer
git clone https://github.com/sumanth0021/SumPlayer.git
cd SumPlayer
```

Update the paths in `CMakeLists.txt` (`FFMPEG_DIR`, `VCPKG_DIR`) to match your local setup, then:

```powershell
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

The built executable and all required assets/DLLs will be in `build/Release/`.

## Download

Prebuilt Windows installers are available on the
[Releases page](https://github.com/sumanth0021/SumPlayer/releases).

## Project status

This is an active learning/portfolio project. See open items and architecture
notes in [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md) (if present).

## License

SUM PLAYER is licensed under the **GNU General Public License v3.0** — see
[LICENSE](LICENSE). This is required because SUM PLAYER links against the
GPL build of FFmpeg. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)
for a full list of third-party components and their licenses.

## Acknowledgments

- [FFmpeg](https://ffmpeg.org) for media handling
- [libass](https://github.com/libass/libass) for subtitle rendering
- [Lucide](https://lucide.dev) for icons
=======
SUM PLAYER is a Windows x64 desktop media player built with Qt 6, FFmpeg, and libass. To install it, download `SumPlayerSetup.exe` from the public release and run the installer. [Download SUM PLAYER](https://github.com/sumanth0021/SumPlayer-Public/releases/latest)

## Playback and settings

- Open local video or audio files, including MP4, MKV, WebM, MOV, AVI, and WAV. Hardware video decoding is available for supported media and GPUs. High-resolution playback also depends on the codec and hardware.
- Choose an audio or subtitle track from the playback controls. Load an external subtitle file or let the player pick up a matching file beside the video. Adjust subtitle timing, size, and vertical position during playback.
- Switch between fit, fill, and fixed aspect ratios. Toggle looping or fullscreen from the player.
- Create and rename playlists, add local files, and browse their thumbnails. Playlists are saved in `playlists.json` in the user cache. Clearing that cache can remove saved playlists.
- In **Settings**, choose the default volume and subtitle size, select a player theme, or import a custom JSON theme. **Resume Playback** remembers playback position. **Remember Last Video** reopens the last file on startup. Playback settings live in the user's application data directory, outside the installation folder.

## Checking for updates

SUM PLAYER checks for a newer stable release at startup. Under **Settings → General**, use **Check for updates** to check immediately or turn off **Automatically check for updates**. Both checks use the same [GitHub API endpoint](https://api.github.com/repos/sumanth0021/SumPlayer-Public/releases/latest).

When a newer version is available, the dialog shows the installed version, latest version, and release notes. Choose **Later** to keep playing or **Update now** to download the installer. You can cancel the download. Before opening Windows Setup, the player verifies that Windows trusts both executables and that their signing certificates match. After Windows starts the installer, the player closes so setup can replace its files.

If your installed version predates the updater, install the first updater-enabled release manually. An unsigned build or a change of signing certificate also requires a manual upgrade from the public release page.

## Keyboard shortcuts

| Key | Action |
| --- | --- |
| `Space` | Play or pause |
| `S` | Stop and return to the previous screen |
| `N` / `P` | Next / previous playlist item |
| `Left` / `Right` | Seek backward / forward 5 seconds |
| `Shift`, `Alt`, `Ctrl`, or `Ctrl+Alt` with `Left` / `Right` | Seek 5 seconds, 10 seconds, 1 minute, or 5 minutes, respectively |
| `0` through `9` | Jump to 0% through 90% of the media duration |
| `Ctrl+Up` / `Ctrl+Down`, `M` | Raise / lower volume, or toggle mute |
| `B` | Cycle audio tracks |
| `V` / `Alt+V`, `Shift+V` | Cycle subtitle tracks forward / backward, or toggle subtitles |
| `G` / `H` | Move subtitles earlier / later by 0.5 seconds |
| `A`, `L` | Cycle aspect ratios, or toggle looping |
| `T` | Show playback controls and time |
| `F`, `Esc` | Toggle fullscreen, or leave fullscreen |
| `Ctrl+O`, `Ctrl+Q` | Open a media file, or quit |

## Building and publishing a Windows update

1. Set [VERSION](VERSION) to the release number, for example `2.0.0`. CMake and Inno Setup both read this file. The version must be higher than the installed version for the update prompt to appear.
2. Build with an x64 MSVC toolchain, CMake 3.20 or newer, Qt 6 with Widgets, Multimedia, and Network, the FFmpeg shared libraries, and libass. Adjust the dependency paths in [CMakeLists.txt](CMakeLists.txt) for your machine. From the repository root, with CMake and the matching Qt deployment tool on your path, run

   ```powershell
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release
   windeployqt --release build/Release/SumPlayer.exe
   ```

3. Stage the x64 Visual C++ redistributable as `build/Release/vc_redist.x64.exe`. Confirm the release directory contains the Qt platform plugin, `Qt6Network.dll`, and `tls/qschannelbackend.dll` alongside the deployed media libraries and assets.
4. Authenticode-sign and timestamp `build/Release/SumPlayer.exe`. Compile [installer/SumPlayer.iss](installer/SumPlayer.iss) with Inno Setup 6, then sign and timestamp `installer/output/SumPlayerSetup.exe` with the same trusted code-signing certificate.
5. Test on Windows with an earlier signed player. Check the version and release notes, cancel a download, and then complete an upgrade. Relaunch and confirm settings and playlists are still present.
6. In the public repository, draft a release with the matching tag (for example, `v2.0.0`), enter the release notes, and attach the signed installer with the exact filename `SumPlayerSetup.exe`. Publish it as the latest stable release. [GitHub Releases](https://github.com/sumanth0021/SumPlayer-Public/releases)
>>>>>>> private/main
