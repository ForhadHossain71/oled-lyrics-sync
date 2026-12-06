# Changelog

All notable changes to this project are documented here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the
project uses [Semantic Versioning](https://semver.org/).

## [1.0.1] - 2026-12-06

### Changed
- Author credit is now Forhad only (code, README, license, Wokwi file)
- README: direct download link for `oled-lyrics-sync.zip`

### Removed
- GitHub Actions workflows (compile check and automatic release)

## [1.0.0] - 2026-12-06

### Added
- Main sketch `OledLyricsSync` with a Ready screen, a 3-2-1 countdown and non-blocking `millis()` timing
- Automatic word wrap with centred text (or top-left with `CENTER_TEXT = false`)
- Lyrics stored in flash (`PROGMEM`); the line count is calculated automatically
- `SYNC_OFFSET_MS` to shift the whole song earlier or later
- `DEBUG_SERIAL` option that prints real vs planned timing for each line
- `TapTimer` tool for recording lyric timestamps over Serial
- Wokwi simulation files, a circuit diagram and OLED preview images
- GitHub Actions: compile check on every push, and a zip release on every `v*` tag

[1.0.1]: https://github.com/ForhadHossain71/oled-lyrics-sync/releases/tag/v1.0.1
[1.0.0]: https://github.com/ForhadHossain71/oled-lyrics-sync/releases/tag/v1.0.0
