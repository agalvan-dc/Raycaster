# Testing & QA

The prototype already has a headless smoke path and a small logic suite. Commercial
testing expands that into a pyramid: fast unit tests, deterministic integration tests,
content validation, soak tests and human playtests.

## Test pyramid

```text
                 playtest / telemetry
              integration / golden runs
           content validation / save migrations
              unit tests (fast, headless)
```

Most tests should be headless and deterministic. Rendering tests should compare stable
outputs, not pixel-perfect frames on every GPU.

## Current coverage

| Test | Command | What it checks |
| --- | --- | --- |
| Logic suite | `make test` | objectives, boss gate, enemies, rarity, XP, skills |
| Build | `make re` | warnings-as-errors build |
| Style | `norminette src raycaster.h main.c tests` | 42 constraints |
| Smoke | `SDL_VIDEODRIVER=dummy ... timeout 2 ./raycaster` | boot and game loop |
| Smoke + config | same with `config_seed.txt` | seeded map path |
| Save round trip | harness | v2 save fields restore |

## Unit tests

Cover pure logic with no SDL:

- objective target calculation and acceptance rules;
- boss gate fallback when no boss exists;
- enemy type helpers and boss classification;
- loot rarity weights and level-based shift;
- XP thresholds, skill gating and purchase;
- weapon ammo and damage helpers;
- save field clamping and migration functions;
- RNG stream determinism.

Use a real test framework (Unity, CMocka, greatest or a small custom harness) and one
assertion per behaviour. Keep tests fast enough to run on every save.

## Integration tests

Drive the simulation with a null platform:

- generate a seeded level and assert room count, entry and exit validity;
- run 10,000 fixed steps with scripted input and compare a state hash;
- spawn a boss level and assert the gate opens only after a boss kill;
- fire a SPITTER projectile and assert wall/player collision outcomes;
- open a crate and assert rarity rewards and objective progress;
- save, reload and compare the full run snapshot.

Golden tests should store a hash or a compact snapshot, not a full binary blob, so diffs
are readable.

## Content validation

Run on every content change:

- schema validation;
- duplicate and missing IDs;
- broken references;
- unreachable exits;
- boss objectives with no boss spawn;
- loot weights that cannot roll;
- localization key coverage;
- missing or oversized assets;
- audio format and loop-point checks.

The validator is also a runtime startup check in development builds. Shipping builds
should fall back gracefully and log the error.

## Save migration tests

For every save version:

1. keep a fixture file from each public release;
2. load it with the current binary;
3. assert critical fields and a state hash;
4. assert a newer-than-supported save is rejected cleanly;
5. assert a truncated or corrupt file does not crash.

The current v2 format stores a raw struct. The commercial v3 format should add a
checksum, a backup slot and an explicit migration chain.

## Fuzzing

Target the parsers and save loader:

- content JSON parser;
- pack manifest reader;
- save container reader;
- config parser;
- level file parser.

Use libFuzzer or AFL with ASan/UBSan. A fuzz target should never crash, hang or allocate
unbounded memory.

## Performance tests

Budgets should be per platform and measured automatically:

| Metric | Prototype target | Commercial target |
| --- | --- | --- |
| Frame time, 720p internal | < 8 ms | < 6 ms on min spec |
| Frame time, 1080p output | n/a | < 16 ms |
| Level generation | < 100 ms | < 200 ms |
| Load time | < 1 s | < 3 s |
| Memory | < 100 MB | < 512 MB |
| Save size | < 4 KB | < 64 KB |

Track p50, p95 and p99 frame times. A single slow frame is a bug if it repeats.

## Soak tests

Run the game with scripted input for 2+ hours:

- campaign level transitions;
- boss levels;
- loot opening;
- save/load at intervals;
- menu open/close;
- audio start/stop;
- window resize and focus loss.

Watch for leaks, handle growth, audio voice leaks and save corruption.

## QA matrix

| Dimension | Values |
| --- | --- |
| Platform | Linux, Windows, macOS, Steam Deck |
| Renderer | software, future GPU backend |
| Resolution | 1280×720, 1920×1080, ultrawide, 4K |
| Input | keyboard/mouse, Xbox pad, DualSense, Steam Deck controls |
| Audio | stereo, headphones, muted, device switch |
| Save | fresh, v2 migration, corrupt, newer version |
| Accessibility | subtitles, colour-blind palettes, motion reduction, text scale |
| Language | English plus each shipped locale |

## Manual playtest checklist

- Movement, collision and mouse look feel correct.
- Every weapon is usable, distinct and balanced against the enemy roster.
- SPITTER projectiles are visible, dodgeable and fair.
- The WARDEN is threatening but readable; its health bar is clear.
- Crates communicate rarity before and after opening.
- Objectives are understandable without reading the README.
- Boss levels cannot soft-lock.
- Save/load and `--continue` preserve the run.
- The run summary appears between levels.
- No audio clipping, missing sounds or stuck loops.
- Menus are navigable with keyboard and gamepad.
- The game is playable with reduced motion and colour-blind palettes.

## Bug triage

| Severity | Definition | Response |
| --- | --- | --- |
| S0 | Crash, save loss, boot failure | Hotfix immediately |
| S1 | Soft-lock, progression blocker | Hotfix in next patch |
| S2 | Major gameplay or balance defect | Next scheduled patch |
| S3 | Cosmetic or minor | Backlog |

Every S0/S1 gets a regression test before the fix is merged.

## Telemetry (opt-in)

If telemetry is added, keep it minimal and consensual:

- run start/end, level, deaths, boss attempts, completion time;
- crash stack and build/content version;
- no personal data, no keystrokes, no file paths;
- clear opt-in, easy opt-out, documented retention.

Telemetry is a nice-to-have. A reliable save and a green test suite matter more.
