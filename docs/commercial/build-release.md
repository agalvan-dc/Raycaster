# Build & Release

The prototype builds with a single Makefile and runs on Linux with SDL2. A commercial
release needs reproducible builds, a CI matrix and store-ready packaging.

## Current build

```bash
make          # build
make re       # clean rebuild
make test     # logic tests
make clean    # objects
make fclean   # objects + binary
```

Flags: `-Wall -Wextra -Werror -O2`, libraries `-lSDL2 -lm`. The Makefile has no header
dependency tracking, so header changes require `make clean` or `make re`.

## Target build system

Use CMake with presets and Ninja:

```text
CMakePresets.json
├── linux-debug
├── linux-release
├── linux-asan
├── linux-tsan
├── windows-release
├── macos-release
├── headless
└── tools
```

Rules:

- one command builds the game and its tools;
- tests are a first-class target, not a side effect;
- release builds enable LTO and strip symbols into a separate package;
- debug builds keep symbols and enable assertions;
- ASan/UBSan run in CI, not in shipping builds.

Example:

```bash
cmake --preset linux-release
cmake --build --preset linux-release -j
ctest --preset linux-release
```

## Dependencies

Keep the dependency surface small and pinned:

- **SDL2 or SDL3** for window, input and presentation;
- **SDL_mixer** or **miniaudio** for audio;
- **stb_image** or libpng for texture import;
- **stb_truetype** or FreeType for fonts;
- **cJSON** or a small parser for content;
- **zlib** or **zstd** for packs.

Vendor small single-file libraries under `third_party/` with license files. Use a package
manager for system SDL if the platform prefers it, but document both paths.

## CI matrix

| Job | Platform | Build | Tests |
| --- | --- | --- | --- |
| linux-debug | Ubuntu LTS | Debug | unit + integration + smoke |
| linux-release | Ubuntu LTS | Release | unit + integration + smoke |
| linux-asan | Ubuntu LTS | ASan/UBSan | unit + fuzz smoke |
| windows | Windows Server | Release | unit + smoke |
| macos | macOS runner | Release | unit + smoke |
| content | Linux | Tools | schema + content validation |
| packaging | Linux | Release | artifact upload |

CI must fail on:

- compiler warnings;
- formatting or static-analysis errors;
- failed tests;
- invalid content;
- missing asset references;
- non-deterministic golden tests.

## Versioning

Track these independently:

- **game version** — SemVer (`1.4.2`);
- **build number** — monotonic CI number;
- **content version** — changes when definitions or assets change;
- **save version** — changes only when persisted fields change;
- **network/protocol version** — only if multiplayer or telemetry is added.

Embed the game and content versions in the binary and show them on the title screen and
in crash reports.

## Packaging

| Target | Format | Notes |
| --- | --- | --- |
| itch.io | ZIP / app bundle | Fast iteration, demo-friendly |
| Steam | depot upload | Steamworks SDK, achievements, cloud saves |
| GOG | installer | Offline installer and Galaxy optional |
| Linux distro | Flatpak / AppImage | Sandbox paths and audio permissions |
| Steam Deck | Proton / native | Verify controls and text size |

Ship only cooked assets. Keep source assets out of the package. Separate the executable,
content packs, licenses and credits.

## Store requirements

- clear save location and cloud-save compatibility;
- achievements and stats mapped to stable IDs;
- controller support with rebinding and glyphs;
- windowed, fullscreen and borderless modes;
- resolution-independent UI;
- crash reporting with opt-in consent;
- privacy policy for telemetry;
- accessibility statement;
- age ratings and content descriptors where required.

## Code signing and notarization

- Windows: sign the executable and installer; timestamp the signature.
- macOS: sign the app bundle, harden runtime, notarize and staple.
- Linux: publish checksums and a signing key; Flatpak manifests should be reproducible.

## Release checklist

- [ ] version and content version bumped;
- [ ] changelog written;
- [ ] save migration tested from the previous public version;
- [ ] all CI jobs green;
- [ ] content validation green;
- [ ] smoke test on every target;
- [ ] 2-hour soak test on the release candidate;
- [ ] accessibility pass;
- [ ] credits and licenses audited;
- [ ] store metadata and screenshots updated;
- [ ] crash reporting and telemetry consent reviewed;
- [ ] demo build tested separately;
- [ ] rollback plan ready.

## Reproducibility

- pin compiler and dependency versions in CI;
- set `SOURCE_DATE_EPOCH` for deterministic timestamps;
- sort file lists and manifest entries;
- avoid embedding random build IDs in content;
- verify that two clean builds produce identical pack hashes.

## Hotfix policy

- hotfix from the release branch, not `main`;
- cherry-pick the fix and add a regression test;
- bump the patch version and build number;
- keep save compatibility within a minor version;
- publish a short post-mortem for gameplay-affecting bugs.
