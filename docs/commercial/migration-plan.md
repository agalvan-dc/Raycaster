# Migration Plan

This plan moves the prototype from a 42-style single-binary game to a commercial,
content-driven release without a risky rewrite. Every phase must leave a playable build.

## Phase 0 — Baseline freeze

**Goal:** make the current prototype a stable reference.

- Tag the current tree as `prototype-0.x` in the commercial repository.
- Keep `make re`, `make test`, the headless smoke tests and `norminette` green.
- Record known behaviour: objective cycle, boss spawn rule, save version, crate rarity.
- Add a short `CHANGELOG.md` and a `CONTENT_VERSION` placeholder.

**Exit criteria:** a clean checkout builds and the logic tests pass on the reference
machine.

## Phase 1 — Repository and build hygiene

**Goal:** make the project safe to grow.

- Add CMake presets (`debug`, `release`, `asan`, `headless`, `tools`).
- Add a CI matrix: Linux, Windows, macOS; debug + release; sanitizers on Linux.
- Add formatting and static-analysis targets (`clang-format`, `clang-tidy`, `cppcheck`).
- Keep the Makefile as a thin compatibility wrapper or retire it after the migration.
- Add a `CONTRIBUTING.md`, issue templates and a code ownership map.

**Exit criteria:** CI builds and tests every target from a clean clone.

## Phase 2 — Platform abstraction

**Goal:** stop gameplay code from talking to SDL directly.

Introduce thin services:

- `platform_window`: window, renderer, present, resize, fullscreen;
- `platform_input`: keyboard, mouse, gamepad, rebinding;
- `platform_time`: monotonic clock and fixed-step accumulator;
- `platform_audio`: mixer buses, music, pause/ducking;
- `platform_files`: base path, user save path, content pack paths.

The simulation should accept an input snapshot and return a render snapshot. SDL should
only appear in the platform layer and the game shell.

**Exit criteria:** the game runs headless with a null platform and the logic tests do not
link SDL.

## Phase 3 — Data-driven content model

**Goal:** stop recompiling to add content.

Move these tables out of C:

- enemies and boss stats;
- weapons, ammo types and animations;
- abilities and skill nodes;
- loot tables and rarity weights;
- objectives and campaign rules;
- themes and palette metadata;
- audio event names.

Use a small, boring format: JSON for authored definitions, validated by a JSON Schema or
a hand-written validator. Bake to a compact binary pack at build time if parse cost or
file size becomes a problem.

**Exit criteria:** adding one enemy and one weapon requires only data files plus assets,
not a recompile.

## Phase 4 — Asset pipeline

**Goal:** ship authored art and audio.

- Define source and cooked formats for walls, floors, sprites, fonts and audio.
- Add an `assetc` tool that validates, downsamples, atlases and packs assets.
- Keep procedural generation as a fallback and as a style for special content.
- Add a manifest with hashes, sizes and license/provenance metadata.
- Add missing-asset fallbacks: checkerboard texture, silent sound, default font.

**Exit criteria:** a content pack can replace every generated texture and play a sound
without code changes.

## Phase 5 — Campaign and content structure

**Goal:** turn the endless level chain into a real campaign.

- Define chapters, level graphs, boss encounters and unlock gates.
- Separate handcrafted levels from procedural endless/roguelike modes.
- Add objective templates: hunt, scavenge, boss, escort, survive, key/door, extraction.
- Add difficulty modifiers and a director layer for pacing.
- Add meta progression: weapon unlocks, permanent upgrades, codex entries.
- Keep the current seed-based campaign as a "classic" mode.

**Exit criteria:** a 60–90 minute chapter can be authored entirely in data and completed
in a normal playthrough.

## Phase 6 — Content tooling

**Goal:** make authoring fast enough for a small team.

- Level editor with room/corridor painting, prefab placement, spawn and loot rules.
- Content browser with validation errors, previews and dependency checks.
- Balance dashboard that reads test-run telemetry and shows TTK, ammo economy and deaths.
- Audio event browser and preview.
- Localization string editor.

**Exit criteria:** a designer can create, validate and play a new level in under an hour.

## Phase 7 — Production hardening

**Goal:** make the game shippable.

- Save format v3 with checksum, backup slot and migrations from v2.
- Input rebinding, gamepad support, aim assist options.
- Accessibility: subtitles, captions, colour-blind palettes, FOV, motion reduction,
  screen-shake scale, text scale, difficulty options.
- Localization: external string tables, plural rules, font coverage.
- Crash reporting and opt-in telemetry with a clear privacy policy.
- Performance budgets per platform and automated regression checks.

**Exit criteria:** a release candidate survives a 2-hour soak test on every target.

## Phase 8 — Release

**Goal:** ship and support.

- Package for itch.io and Steam first, then other stores.
- Code signing (Windows) and notarization (macOS).
- Store pages, trailers, press kit and a demo build.
- Version policy: game SemVer, content version, save version, protocol/build number.
- Post-launch plan: hotfix branch, content patches, save compatibility guarantee.

**Exit criteria:** a signed build is downloadable and a save from the previous release
loads after migration.

## Do-not-break list

- Deterministic seeded dungeons.
- The raycaster look and billboard sprite rendering.
- `SAVE_VERSION` guards and progress fidelity.
- The boss no-soft-lock rule.
- The SPITTER projectile travel and collision model.
- Crate rarity feedback and the opening delay.
- Headless testability.

## Fork strategy

Two viable approaches:

1. **In-place evolution** — keep one repository and introduce commercial modules behind
   feature flags. Best for a very small team, but the 42 rules become hard to maintain.
2. **Forked commercial tree** — keep the 42 prototype as a reference and copy systems into
   a normal C project. Best for a growing team; requires a deliberate sync policy for
   data formats and gameplay fixes.

Recommendation: fork after Phase 1, share the content schema, and port gameplay fixes by
hand with tests on both sides.
