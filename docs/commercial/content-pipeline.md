# Content Pipeline

The commercial game should scale content without recompiling the engine. This document
defines the content categories, data formats, validation rules and authoring workflow.

## Content categories

| Category | Examples | Owner |
| --- | --- | --- |
| Themes | palette, wall set, floor, ceiling, ambience | Art / design |
| Sprites | enemies, pickups, props, projectiles, exit | Art |
| Enemies | stats, AI profile, attack pattern, loot | Design |
| Weapons | damage, pellets, spread, cooldown, ammo, animation | Design |
| Abilities | cooldown, effect, radius, unlock gate | Design |
| Loot | rarity weights, rewards, open time, feedback | Design |
| Objectives | hunt, scavenge, boss, escort, survive, extraction | Design |
| Levels | rooms, corridors, spawns, props, lighting, music | Level design |
| Chapters | level order, unlocks, boss gates, story beats | Narrative / design |
| Audio | sfx events, music tracks, ambience loops | Audio |
| Text | names, descriptions, HUD, subtitles, codex | Narrative / loc |

## Format choice

Use JSON for authored definitions. It is diff-friendly, tooling-friendly and easy to
validate. Bake to a compact binary pack for shipping if parse time or size matters.

```json
{
  "id": "enemy.warden",
  "name_key": "enemy.warden.name",
  "health": 900,
  "damage": 26,
  "speed": 0.80,
  "reach": 1.85,
  "scale": 1.90,
  "cooldown": 1.10,
  "range": 0.0,
  "score": 1200,
  "boss": true,
  "sprite": "sprite.warden"
}
```

```json
{
  "id": "weapon.shotgun",
  "name_key": "weapon.shotgun.name",
  "damage": 16,
  "pellets": 6,
  "spread": 0.11,
  "cooldown": 0.85,
  "range": 8.0,
  "ammo_cost": 1,
  "ammo_type": "ammo.shells",
  "max_ammo": 60,
  "pickup_ammo": 8,
  "animation": "anim.shotgun"
}
```

```json
{
  "id": "loot.crate.standard",
  "open_time": 0.35,
  "rarities": [
    { "id": "common", "weight": 60, "ammo_bonus": 0, "score_bonus": 0 },
    { "id": "rare", "weight": 30, "ammo_bonus": 50, "score_bonus": 50 },
    { "id": "epic", "weight": 10, "ammo_bonus": 100, "score_bonus": 100 }
  ]
}
```

```json
{
  "id": "objective.boss",
  "type": "boss",
  "target": 1,
  "accepts": "boss_kill",
  "gate": "exit",
  "hud_text_key": "objective.slay_warden",
  "fallback": "open_gate_if_missing"
}
```

## Stable IDs

Every definition needs a stable string ID:

- `enemy.<name>`
- `weapon.<name>`
- `ammo.<name>`
- `loot.<name>`
- `objective.<name>`
- `theme.<name>`
- `level.<chapter>.<name>`
- `audio.<event>`
- `text.<key>`

Saves store IDs, not table indices. Renaming an ID requires a migration table.

## Validation rules

The validator should fail CI on:

- duplicate IDs;
- missing sprite, audio or text references;
- negative health, damage, cooldown, weights or targets;
- impossible ranges (for example `reach > range` on a ranged enemy);
- loot weights that do not sum to a positive value;
- objectives that can never complete;
- boss objectives on levels with no boss spawn;
- levels with no entry, no exit or unreachable exits;
- missing localization keys;
- save-version fields that do not match the current migration table.

The current prototype's no-soft-lock boss rule must become a validator rule *and* a
runtime fallback.

## Authoring workflow

```text
design doc
   |
   v
edit JSON / level files  --->  local validate  --->  preview in game
   |                               |                     |
   |                               v                     v
   |                         CI validation         playtest
   |                               |                     |
   +---------> review <-----------+---------------------+
                  |
                  v
             content pack build
                  |
                  v
             release candidate
```

Rules:

1. Content changes go through the same review as code.
2. Every new content type gets a schema and a validator test.
3. Every new level gets an automated reachability check.
4. Every boss level gets a "boss can spawn" test and a fallback test.
5. Balance changes are tracked with before/after numbers.

## Level authoring

Support two level sources:

- **Handcrafted campaign levels:** room graph, prefab placement, explicit spawns, scripted
  events, boss arena, music and lighting. Stored as data.
- **Procedural modes:** the current seeded generator, extended with biome weights,
  difficulty curves and objective templates.

A level definition should include:

```json
{
  "id": "level.ch1.boiler",
  "theme": "theme.industrial",
  "size": [49, 33],
  "rooms": 18,
  "hidden": 2,
  "complexity": 3,
  "entry": "room.start",
  "exit": "room.far",
  "objective": "objective.boss",
  "boss": "enemy.warden",
  "music": "music.boiler",
  "spawns": [
    { "type": "enemy.spitter", "count": 4, "min_distance": 6 },
    { "type": "loot.crate.standard", "count": 3 }
  ]
}
```

## Content scale targets

| Content | Prototype | First commercial slice | Launch target |
| --- | --- | --- | --- |
| Themes | 9 | 12 | 18+ |
| Enemy types | 7 | 10 | 16+ |
| Bosses | 1 | 2 | 6+ |
| Weapons | 8 | 10 | 14+ |
| Abilities | 3 | 5 | 8+ |
| Objectives | 3 | 6 | 10+ |
| Chapters | endless | 1 | 4–6 |
| Levels | procedural | 6–8 | 30+ |
| Audio events | 5 hooks | 30 | 120+ |

These are planning numbers, not promises. The important part is that each category is
data-driven and validated.

## Localization

- All player-facing text lives in string tables.
- HUD strings use short keys; codex and dialogue use long keys with context notes.
- Fonts must cover Latin, accents and the target languages.
- Subtitles and captions are content, not code.

## Content versioning

Track three versions independently:

- **game version** — SemVer for the executable;
- **content version** — changes when definitions or assets change;
- **save version** — changes only when persisted fields change.

A save must record the content version it was created with so migrations can handle
renamed or removed content.
