# TweakXL 1.12.0 + Open77 (Cyberpunk 2.51)

**Unofficial build for Cyberpunk 2077 2.51 only** (FILEVERSION 3.0.88.65183). On 2.5, use the official 1.12.0.
Branch `open77/1.12.0-cyberpunk-2.51` of [Open2077/tweak-xl](https://github.com/Open2077/tweak-xl): the official
[1.12.0](https://github.com/psiberx/cp2077-tweak-xl/releases/tag/v1.12.0) ported to 2.51. The plugin still
reports version 1.12.0. Compared with the official package, only `TweakXL.dll` is different, and this file is added.

## Why

2.51 is a recompile with heavy inlining. The address-library entries for `TweakDBID` derive and for several
RED4ext SDK functions are gone from it, so 2.5 builds stop the game at start.

## Changes on top of 1.12.0

- `5d9c11e`: patched RED4ext SDK headers in `vendor-patches/`. 5 functions are reached under new hashes. The
  others, which 2.51 inlined, are rebuilt from stable functions: TweakDB::Get, the script function constructors,
  allocator free/OOM, the job handles, CString, and CStackFrame.
- `89ee8c2`: 2.51 enums. 2.51 inserted `StatType.TripleTequilaStacks` (1620), so `StatType::Count` is now 1713
  (was 1712). TweakXL appends custom stats after it. `GameVersion.Current` is 2510.
- `4cdff71`: `TweakDBID` derive now calls 4128708098 directly. The 2.5 wrapper 326438016 was inlined.
- `c5e98c7`, `b9168aa`: build changes only. They search `vendor-patches/` first and hold mimalloc at 2.1.7 for
  TiltedCore.

Notes for each change are in Open77 `GameBuilds/2.51/port-archivexl-tweakxl.md` and `port-loaders-1286-1120.md`.
Not verified in game yet: custom stats, and scripts/natives registered through the SDK.

## Building

Same as upstream: `xmake f -m release -y`, then `xmake build -y`.
