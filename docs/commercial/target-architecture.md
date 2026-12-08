# Target Architecture

The commercial target keeps the raycaster simulation but separates it from SDL, content
loading and tooling. The goal is a testable core that can be driven by the game, a
headless replay or a content validator.

## Layers

```text
+--------------------------------------------------------------+
|  Game shell: menus, campaign flow, save UI, settings         |
+--------------------------------------------------------------+
|  Presentation: renderer, HUD, audio, input mapping, text     |
+--------------------------------------------------------------+
|  Simulation: player, enemies, projectiles, loot, objectives  |
+--------------------------------------------------------------+
|  Content runtime: definitions, instances, validation, packs  |
+--------------------------------------------------------------+
|  Platform: window, input, time, files, audio device          |
+--------------------------------------------------------------+
```

Dependencies point downward. The simulation must not include SDL headers. The renderer
may read simulation snapshots but must not mutate gameplay state.

## Proposed source tree

```text
commercial/
├── CMakeLists.txt
├── cmake/
├── assets/                 # source assets, not shipped directly
│   ├── textures/
│   ├── sprites/
│   ├── audio/
│   ├── fonts/
│   └── levels/
├── content/                # authored definitions and cooked packs
│   ├── enemies/
│   ├── weapons/
│   ├── loot/
│   ├── objectives/
│   ├── chapters/
│   ├── themes/
│   └── strings/
├── src/
│   ├── platform/
│   ├── core/               # math, rng, containers, logging
│   ├── content/            # loaders, schemas, validation, packs
│   ├── sim/                # player, enemies, projectiles, loot, objectives
│   ├── render/             # raycaster, sprites, HUD, effects
│   ├── audio/
│   ├── shell/              # game loop, menus, settings, save UI
│   └── main.c
├── tools/
│   ├── assetc/
│   ├── levelc/
│   ├── pack/
│   └── validate/
├── tests/
│   ├── unit/
│   ├── integration/
│   ├── golden/
│   └── fuzz/
└── docs/
```

## Core data model

Separate **definitions** (immutable, loaded from content) from **instances** (mutable,
created at runtime).

```c
typedef struct s_enemy_def {
    const char *id;
    const char *name_key;
    int health;
    int damage;
    double speed;
    double reach;
    double scale;
    double cooldown;
    double range;
    int score;
    int projectile;          /* 0 = melee, 1 = projectile */
    const char *sprite_id;
} t_enemy_def;

typedef struct s_enemy_instance {
    const t_enemy_def *def;
    double x, y;
    double vel_x, vel_y;
    int health;
    double attack_cd;
    double hurt_timer;
    int state;
} t_enemy_instance;
```

Stable string IDs are required so saves and content packs survive table reordering. The
current integer enum indices are an implementation detail and should not be serialised in
the commercial save format.

## Determinism

- Use a dedicated RNG stream per subsystem (map, loot, AI, effects) seeded from the run
  seed and a stream id.
- Never call `rand()` from gameplay code.
- Fixed simulation step (for example 60 Hz) with an accumulator; render interpolation is
  presentation-only.
- Record input snapshots for replay tests.

## Content runtime

1. Load a pack manifest.
2. Validate every definition against its schema and cross-references.
3. Build immutable definition tables keyed by stable ID.
4. Create instances for the current level from spawn rules.
5. On level change, destroy instances but keep definitions.

Validation must run in CI and at startup. A bad pack should fail loudly in development and
fall back to a safe default in shipping builds.

## Rendering

Keep the current software raycaster as the reference backend:

- one DDA ray per column with a z-buffer;
- textured floors and ceilings;
- billboard sprites with per-column depth test;
- procedural fallbacks when an asset is missing.

Add a backend interface so a later GPU path can be evaluated without changing gameplay:

```c
typedef struct s_render_backend {
    int  (*init)(void *user);
    void (*frame)(void *user, const t_frame *frame);
    void (*shutdown)(void *user);
} t_render_backend;
```

The first commercial release does not need a GPU renderer. Do not rewrite the renderer
until the content pipeline and campaign are stable.

## Audio

Replace the current `ft_audio_play` hook with an audio service:

- mixer buses: master, music, sfx, ui, voice;
- one-shot sfx with polyphony limits;
- streaming music with crossfade;
- ducking during dialogue or boss intros;
- mute and volume persistence.

The existing `t_sfx` enum becomes a stable event ID table loaded from content, not a
compile-time list.

## Save system

Move to a versioned, checksummed container:

```text
header: magic, container_version, save_version, content_version, checksum
body:   run state, meta progression, settings, statistics
trailer: optional compressed payload
```

Requirements:

- atomic write: write to `.tmp`, fsync, rename;
- one backup slot;
- migrations from v2 through every later version;
- refuse to load a newer save than the binary understands;
- never crash on a truncated or corrupt file.

## Platform services

```c
typedef struct s_services {
    t_window   *window;
    t_input    *input;
    t_audio    *audio;
    t_files    *files;
    t_clock    *clock;
    t_log      *log;
} t_services;
```

The shell constructs the services and passes them to the game. Tests construct null or
in-memory services.

## Mapping from the prototype

| Prototype | Target |
| --- | --- |
| `src/engine/*` | `src/render/*` and `src/sim/*` split |
| `src/game/*` | `src/shell/*` plus `src/content/*` rules |
| `src/engine/enemy_stats.c` | `content/enemies/*.json` + loader |
| `src/engine/weapon_stats.c` | `content/weapons/*.json` + loader |
| `src/engine/sprite_loot_*` | `content/loot/*.json` + runtime |
| `src/maze/*` | `src/content/levelgen/*` and procedural level module |
| `src/game/save*.c` | `src/content/save/*` with migrations |
| `tests/test_logic.c` | `tests/unit/*` with a real test framework |
| `raycaster.h` | split headers by module |

## Non-goals for the first commercial release

- a full 3D engine or GPU-first rewrite;
- multiplayer;
- console certification;
- a custom scripting language;
- an in-engine editor for every content type.

Those can come later if the core game proves the demand.
