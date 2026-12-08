# Roadmap

This roadmap turns the migration documents into milestones. Dates are intentionally
relative; the order and exit criteria matter more than the calendar.

## Milestones

### M0 — Reference freeze

**Duration:** 1–2 weeks

- Tag the prototype.
- Keep `make re`, `make test`, smoke tests and Norminette green.
- Write the changelog and content-version placeholder.
- Decide fork vs in-place evolution.

**Exit:** a clean checkout reproduces the current game and tests.

### M1 — Build and CI foundation

**Duration:** 2–3 weeks

- CMake presets and Ninja.
- Linux/Windows/macOS CI.
- ASan/UBSan job.
- Formatting and static-analysis jobs.
- Artifact upload for every green build.

**Exit:** every platform builds and tests from a clean clone.

### M2 — Platform layer

**Duration:** 3–4 weeks

- Window, input, time, files and audio services.
- Null platform for headless runs.
- Input snapshot and fixed-step loop.
- Gamepad and rebinding foundation.

**Exit:** the simulation links without SDL; headless tests run.

### M3 — Data-driven content

**Duration:** 4–6 weeks

- JSON schemas for enemies, weapons, loot, objectives, themes and levels.
- Runtime loader with validation and fallbacks.
- Bake tool for compact packs.
- Move the current seven enemies, eight weapons, abilities and loot to data.

**Exit:** add one enemy and one weapon without recompiling.

### M4 — Asset and audio pipeline

**Duration:** 4–6 weeks

- `assetc` for textures, sprites, fonts and audio.
- Content pack manifest and hashes.
- SDL_mixer/miniaudio backend with buses and music.
- Replace the five audio hooks with real events.
- Missing-asset fallbacks.

**Exit:** a content pack can replace all generated art and play audio.

### M5 — Campaign slice

**Duration:** 6–8 weeks

- Chapter/level data model.
- One handcrafted chapter with 6–8 levels.
- Two boss encounters, including a reworked WARDEN.
- Objective templates and a level-end summary.
- Save v3 with migration from v2.

**Exit:** a 60–90 minute chapter is playable start to finish.

### M6 — Content tooling

**Duration:** 4–6 weeks

- Level editor and content browser.
- Validator integrated into the editor and CI.
- Balance dashboard and test-run telemetry.
- Audio preview and localization editor.

**Exit:** a designer ships a validated level in under an hour.

### M7 — Release candidate

**Duration:** 4–6 weeks

- Accessibility pass.
- Localization pass.
- Performance and soak tests.
- Store packaging and signing.
- Demo build and press kit.

**Exit:** a signed release candidate passes the release checklist.

### M8 — Launch and live support

**Duration:** ongoing

- Hotfix branch and patch cadence.
- Content updates and seasonal events.
- Save compatibility guarantee.
- Community feedback loop.

**Exit:** launch, then keep the crash-free session rate and review score healthy.

## Content targets

| Milestone | Enemies | Bosses | Weapons | Themes | Chapters | Levels |
| --- | --- | --- | --- | --- | --- | --- |
| M0 | 7 | 1 | 8 | 9 | endless | procedural |
| M5 | 10 | 2 | 10 | 12 | 1 | 6–8 |
| Launch | 16+ | 6+ | 14+ | 18+ | 4–6 | 30+ |

## KPIs

Track these from the first playable slice:

- crash-free sessions (target 99.5%+);
- save corruption rate (target 0);
- chapter completion rate;
- time-to-first-death and time-to-first-boss;
- weapon usage spread (no single dominant weapon);
- boss attempt count and win rate;
- median session length;
- performance p95 frame time;
- content authoring time per level;
- validator failure rate in CI.

## Team shape

| Role | M0–M2 | M3–M5 | M6+ |
| --- | --- | --- | --- |
| Engine / tools programmer | 1 | 1–2 | 2 |
| Gameplay programmer | 1 | 1–2 | 2 |
| Technical artist | 0.5 | 1 | 1–2 |
| Level / content designer | 0.5 | 1–2 | 2–3 |
| Audio | 0 | 0.5 | 1 |
| QA | 0 | 0.5 | 1–2 |
| Producer / community | 0 | 0.5 | 1 |

A small team can run M0–M4 with two engineers and one designer if the scope stays tight.

## Open questions

1. Fork the commercial tree or evolve in place?
2. SDL2 or SDL3 for the long term?
3. Software renderer forever, or GPU backend after launch?
4. JSON at runtime or baked binary packs only?
5. Handcrafted campaign, procedural roguelike, or both as separate modes?
6. Steam first, itch.io first, or both?
7. How much meta progression is healthy for a 4–6 chapter game?
8. Is multiplayer out of scope permanently?
9. Which locales ship at launch?
10. What is the minimum spec device (Steam Deck is the obvious floor)?

## Risks and mitigation

| Risk | Mitigation |
| --- | --- |
| Content pipeline over-engineered | Ship the smallest validator and pack format that works |
| Campaign scope explosion | One chapter vertical slice before greenlighting more |
| Renderer rewrite distracts | Keep the software renderer as reference until launch |
| Save breakage | Versioned migrations, backup slot, fixture tests |
| Audio licensing | Provenance audit and replaceable fallbacks |
| Platform bugs | CI matrix and device QA from M1 |
| Team burnout | Milestone gates, clear cuts, no crunch plan |

## Immediate next steps

1. Freeze the prototype and record its exact behaviour.
2. Add CMake presets and CI without changing gameplay.
3. Write the first JSON schemas for enemies, weapons and loot.
4. Replace one generated texture with a cooked asset end to end.
5. Replace one audio hook with a real mixer event end to end.
6. Build one handcrafted level and one boss encounter as the vertical slice.
7. Run a playtest and decide whether the commercial direction is worth the investment.
