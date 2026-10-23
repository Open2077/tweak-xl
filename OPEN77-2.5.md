# TweakXL for Cyberpunk 2.5 (Open77 fork)

**Unofficial.** Branch `open77/cyberpunk-2.5` of [psiberx/cp2077-tweak-xl](https://github.com/psiberx/cp2077-tweak-xl),
from `b527894` (1.11.5), ported by the Open77 team to Cyberpunk 2077 2.5 (FILEVER 3.0.88.46235) while waiting for
the official update. It is not supported by psiberx: report problems with this build here, not upstream. When the
official 2.5 release ships, use it instead.

Releases are tagged `v1.11.5-open77.N`. The package is game-root relative, like the official one: extract it into
the game folder. It needs RED4ext built for 2.5.

## Building

As upstream (`xmake build -y`, then `tools/dist/package-mod.ps1 -ReleaseBin build/windows/x64/release`), with
three differences:

- `vendor/RED4ext.SDK` is pinned to `0f5eba42` on [wopss/RED4ext.SDK](https://github.com/wopss/RED4ext.SDK)
  ("Add support for patch 2.5").
- `vendor-patches/RED4ext.SDK/include/` holds the 33 generated enum headers whose members 2.5 renumbered
  (`StatType`, `EquipmentArea`, `ItemType`...), regenerated from the 2.5 RTTI. `xmake.lua` searches it before the
  SDK. TweakXL needs `StatType::Count` = 1712 there: custom stats are appended after it.
- mimalloc is held at 2.1.7 for TiltedCore (3.x dropped `mi_malloc_size`).

## What works

| Feature | 2.5 |
|---|---|
| TweakDB load, YAML / RED tweaks, scriptable tweaks | checked in game: the 2.5 TweakDB (213,586 records) loads, metadata loads, tweaks import without errors |
| Script extensions (`TweakDBManager`, `TweakDBInterface`, batches) | compile against the 2.5 script cache (REDscript 1.0.0-preview.22), not checked in game yet |
| Custom stats (`BaseStats.*` with a new `enumName`) | hooks unchanged on 2.5 (see below), not checked in game yet |
| Inheritance metadata | from patch 2.3, as upstream: see the limit below |

## Addresses

`src/Red/Addresses/Library.hpp`: 2.5 changed three address-library hashes, matched function by function between
the 2.31 and 2.5 executables:

- `TweakDB_Load` = 63182599 (`game::data::TweakDB::LoadOptimized`, named in both libraries). 2.5 inserted a bool:
  `(TweakDB*, bool, CString&)`; the TweakDB loader passes 1. TweakXL does not call it.
- `TweakDB_Init` = 4053739225: the same body, calling `GetTweakDB` twice, then `LoadOptimized` on `[this + 0x48]`.
- `TweakDB_TryLoad` = 464332086: the same arguments and calls (the `.bin` read, the header check, the flat, record,
  query and group-tag readers); 2.5 only reports its failures differently.

The other eight hashes are unchanged and still point at the same functions. The stats functions TweakXL hooks keep
their 2.31 code on 2.5: params at system + 0xE8 (12-byte entries), lock at + 0xFC, records at + 0xD8, the stat count
now 0x6B0 (was 0x6AD). `gamedataStat_Record` (0x140) and `gameStatsDataSystem` (0x150) keep their sizes. The
`TweakDB` layout is unchanged; 2.5's `LoadOptimized` increments the byte at + 0x160 (`unk160` in the SDK).

`RED4extProvider`: a zero address ID (a function not located on a game build) makes its hook fail instead of
terminating the game in the address resolver.

## Known limit

`data/InheritanceMap.dat` and `ExtraFlats.dat` come from the game's REDmod TweakDB sources of patch 2.3, as in the
upstream 1.11.5 release. 2.5 adds about 20,240 records (213,586 in `tweakdb_ep1.bin`, 193,354 on 2.31). They are
not in the inheritance map: a tweak that changes a base record still reaches the children the map lists, but not
the children 2.5 added. Regenerating it needs the 2.5 REDmod sources and `TweakXL.ExportMetadata()` in game.

## Licence

MIT, as upstream (`LICENSE`). TweakXL is made by Pavel Siberx (psiberx); this fork only adapts it to 2.5.
