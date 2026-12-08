# Commercial Migration & Content Scaling

This folder is the planning home for turning the current 42-style raycaster prototype
into a commercial, content-heavy first-person game. It is documentation only: the
playable source tree and its 42 Norminette constraints are untouched.

## Current baseline

The prototype already has a complete game loop:

- a software DDA raycaster with floor/ceiling casting and z-buffered billboards;
- procedural dungeon generation with rooms, corridors, hidden rooms and nine themes;
- seven enemy types, including the WARDEN boss and SPITTER projectiles;
- eight weapons, three active abilities and a passive + active skill tree;
- rarity-tiered loot crates, HUNT / SCAVENGE / BOSS objectives and campaign progression;
- a versioned `SAVE_VERSION 2` campaign save;
- a headless smoke path, `make test` logic tests and 100% Norminette compliance.

That is a strong vertical slice. It is not yet a commercial content pipeline: most
content is compiled into C tables, assets are generated at runtime and the 42 rules cap
file size, function count and parameter count.

## Migration principles

1. **Keep the feel.** The raycaster, sprite billboards, procedural dungeon mood and
   arcade combat are the identity. The migration changes how content is authored and
   shipped, not what the game feels like.
2. **Separate simulation from presentation.** Gameplay state must be testable without
   SDL, a window or real audio. The current `make test` harness is the seed of that split.
3. **Make content data, not code.** Enemies, weapons, loot tables, objectives, levels,
   audio events and text should be loaded from validated data files.
4. **Keep deterministic replay.** Seed + input + content version must reproduce a run.
   This is required for debugging, QA and speedrunning.
5. **Protect saves.** Every save format change needs a version bump, a migration path and
   a round-trip test.
6. **Relax 42 constraints only in the commercial fork.** The Norminette build can remain
   as the "prototype" target; commercial modules use normal C style, larger files and
   unit-test frameworks where they buy clarity.
7. **Ship in slices.** Each migration phase must leave a runnable game and a green test
   suite.

## What has to change

| Area | Prototype | Commercial target |
| --- | --- | --- |
| Content | C tables and procedural code | External definitions + asset packs |
| Assets | Generated at startup | Authored textures, sprites, audio, fonts |
| Audio | `ft_audio_play` records `sfx_last` | SDL_mixer backend, mixer buses, music |
| Levels | Procedural only | Handcrafted levels + procedural modes |
| Campaign | Endless level chain | Chapters, bosses, meta progression |
| Build | Single Makefile | CMake presets + CI matrix |
| Tests | One logic harness | Unit, integration, golden, soak, fuzz |
| Save | Raw struct v2 | Versioned, migrated, checksummed v3+ |
| Platform | Linux-first SDL2 | Linux, Windows, macOS, Steam Deck |
| Tooling | None | Asset compiler, level editor, validators |

## Risk register

| Risk | Impact | Mitigation |
| --- | --- | --- |
| Save corruption during format changes | Player progress loss | Versioned migrations, round-trip tests, backup slot |
| Content pipeline becomes bespoke | Slow authoring | Start with JSON + schemas + one CLI validator |
| Renderer rewrite breaks the look | Loss of identity | Keep the software renderer as the reference; add backends behind it |
| Scope grows faster than the team | Missed milestones | Phase gates, vertical slices, content budgets |
| Audio licensing | Store rejection | Provenance file, license audit, fallback silent assets |
| Platform-specific bugs | Bad reviews | CI on all targets, input/device QA matrix |
| Norminette fork divergence | Two codebases drift | Shared data formats, port fixes deliberately, not automatically |

## Document index

| Document | Purpose |
| --- | --- |
| [`migration-plan.md`](migration-plan.md) | Phased path from prototype to commercial build |
| [`target-architecture.md`](target-architecture.md) | Proposed module, data and runtime architecture |
| [`content-pipeline.md`](content-pipeline.md) | How levels, enemies, loot and text are authored and validated |
| [`asset-audio-tooling.md`](asset-audio-tooling.md) | Asset formats, audio backend, import tools and licensing |
| [`build-release.md`](build-release.md) | Build system, CI, packaging, stores and versioning |
| [`testing-qa.md`](testing-qa.md) | Test pyramid, automation, performance and QA matrix |
| [`roadmap.md`](roadmap.md) | Milestones, team shape, KPIs and open questions |

## Definition of done

The migration is complete when a fresh checkout can:

1. build the game on Linux, Windows and macOS from one command;
2. load a content pack without recompiling the engine;
3. validate every content definition in CI;
4. run the logic, save and content tests headlessly;
5. ship a signed build to at least one store with a tested save migration;
6. keep the original raycaster feel and deterministic seeds.
