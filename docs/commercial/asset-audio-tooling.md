# Asset & Audio Tooling

The prototype generates every texture at startup and only records audio events. A
commercial build needs authored assets, a repeatable import pipeline and a real audio
backend.

## Asset classes

| Class | Source | Cooked | Notes |
| --- | --- | --- | --- |
| Wall / floor / ceiling | PNG or PSD export | Packed RGBA or BC-compressed | Keep a 64×64 software-renderer fallback |
| Sprites | PNG with alpha | Atlas + JSON metadata | Billboard-friendly pivot and scale |
| Weapon frames | PNG sequence | Atlas + animation metadata | Six frames per weapon today |
| Fonts | TTF/OTF or bitmap | Bitmap atlas + metrics | Must cover target languages |
| Music | WAV/FLAC | OGG/Opus | Streaming, loop points |
| SFX | WAV | OGG/Opus or raw PCM | One-shot, polyphony limit |
| Levels | JSON + editor export | Binary pack | Validated and reachability-checked |
| Localization | CSV/JSON | Binary table | Stable keys, plural rules |

The software raycaster expects power-of-two textures and 64×64 source art. Keep the
procedural generators as a fallback and as a stylistic option for special content.

## Folder layout

```text
assets/
├── textures/
│   ├── themes/backrooms/wall_01.png
│   ├── themes/backrooms/floor.png
│   └── themes/backrooms/ceiling.png
├── sprites/
│   ├── enemies/warden.png
│   ├── enemies/spitter.png
│   └── projectiles/spit.png
├── weapons/shotgun/frame_00.png ... frame_05.png
├── audio/sfx/shot_01.wav
├── audio/music/ch1_boiler.ogg
├── fonts/ui_main.ttf
└── levels/ch1/boiler.json
```

Naming rules:

- lowercase, digits and underscores only;
- stable IDs in metadata, not filenames alone;
- no spaces or non-ASCII in asset paths;
- one source file per logical asset;
- include a `LICENSE.txt` and `PROVENANCE.md` per asset folder.

## Import pipeline

```text
source asset
   |
   v
assetc validate  -- format, dimensions, alpha, loop points, loudness
   |
   v
assetc cook      -- downsample, atlas, compress, generate mips/palettes
   |
   v
assetc pack      -- write content pack + manifest + hashes
   |
   v
game / editor / CI
```

The cooker should be deterministic: same input + same tool version = same output hash.
That makes content diffs reviewable and release builds reproducible.

### Manifest

```json
{
  "content_version": "0.1.0",
  "packs": [
    {
      "id": "base",
      "file": "base.pak",
      "hash": "sha256:...",
      "size": 12345678
    }
  ],
  "assets": [
    { "id": "sprite.warden", "type": "sprite", "source": "sprites/enemies/warden.png" },
    { "id": "audio.sfx.shot", "type": "sfx", "source": "audio/sfx/shot_01.wav" }
  ]
}
```

## Audio backend

Current state:

```c
void ft_audio_play(t_engine *engine, int event)
{
    if (event < 0 || event >= SFX_COUNT)
        return ;
    engine->sfx_last = event;
}
```

That is an integration point, not audio. The commercial backend should provide:

- **Buses:** master, music, sfx, ui, voice.
- **Voices:** fixed pool per bus with stealing policy.
- **Music:** streamed, loop points, crossfade.
- **Ducking:** lower music during dialogue, boss intros and menu focus.
- **Spatialization:** optional simple pan/volume by distance for world sounds.
- **Persistence:** volumes, mute and output device in settings.
- **Fallbacks:** silent mode and a null audio device for headless tests.

Suggested API:

```c
typedef struct s_audio_service t_audio_service;

t_audio_service *audio_init(const t_audio_config *cfg);
void audio_play(t_audio_service *a, t_sound_id id, float volume, float pan);
void audio_music(t_audio_service *a, t_music_id id, float fade_seconds);
void audio_set_bus(t_audio_service *a, t_bus bus, float volume);
void audio_update(t_audio_service *a, double dt);
void audio_shutdown(t_audio_service *a);
```

SDL_mixer, miniaudio or a platform mixer are all viable. Pick one, wrap it, and keep the
game code on the service API.

## Tooling

| Tool | Purpose |
| --- | --- |
| `assetc` | Validate, cook and pack textures, sprites, fonts and audio |
| `levelc` | Validate level JSON, reachability, spawn budgets and boss gates |
| `pack` | Build a content pack and manifest with hashes |
| `validate` | Run all content rules; used by CI and the editor |
| `preview` | Open one asset or level without launching the full game |
| `audio_probe` | Check loudness, clipping, loop points and format |

Tools should be small CLI programs with `--help`, deterministic output and non-zero exit
codes on validation failure.

## Licensing and provenance

Commercial release needs a clean audit:

- record the license and source of every asset;
- keep model/source files for edits;
- avoid unclear "found on the internet" assets;
- document fonts, music and sound licenses in the credits;
- provide a fallback asset for every licensed asset that may be replaced.

## Accessibility assets

- subtitles and captions for dialogue and important sounds;
- colour-blind-safe palettes for HUD, minimap and rarity colours;
- scalable UI font with a readable minimum size;
- visual alternatives for audio cues (hit direction, boss warning, low ammo);
- motion-reduction option that scales screen shake and flash intensity.

## Asset QA checklist

- Every asset referenced by content exists.
- Every asset has a stable ID and a license entry.
- Textures are the expected size and format.
- Sprites have correct alpha and pivots.
- Audio has no clipping, correct loop points and sane loudness.
- Missing assets fall back gracefully instead of crashing.
- Pack hashes match the manifest.
- A clean machine can build and run from the pack alone.
