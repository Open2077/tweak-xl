#pragma once

#include "Alias.hpp"

namespace Raw
{
constexpr auto InitTweakDB = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_Init,
    /* type = */ void (*)(void*, void*)>();

constexpr auto LoadTweakDB = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_Load,
    /* type = */ void (*)(Red::TweakDB*, bool, Red::CString&)>(); // 2.5 inserted the bool

constexpr auto TryLoadTweakDB = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_TryLoad,
    /* type = */ bool (*)(void* a1, Red::TweakDB*, Red::CString&, void* a4)>();

constexpr auto CreateRecord = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_CreateRecord,
    /* type = */ void (*)(Red::TweakDB*, uint32_t, Red::TweakDBID)>();

struct TweakDBIDSuffix
{
    const char* ptr; // 00
    uint32_t length; // 08
};

constexpr auto DeriveTweakDBID = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDBID_Derive,
    /* type = */ Red::TweakDBID* (*)(Red::TweakDBID* aOut, const TweakDBIDSuffix* aSuffix, Red::TweakDBID aBase)>();

// Cyberpunk 2.51 inlined the wrapper TweakXL called (2.5: aOut = derive(*aBase, aName), aName measured with
// strlen). Same call through the derive function; a null name is passed as "" (2.5 hashed it as an empty suffix,
// the 2.51 derive would return hash 0 for a null pointer). aOut keeps the 2.5 declaration (const, written anyway).
inline void CreateTweakDBID(const Red::TweakDBID* aBase, const Red::TweakDBID* aOut, const char* aName)
{
    const TweakDBIDSuffix suffix{aName ? aName : "", aName ? static_cast<uint32_t>(std::strlen(aName)) : 0u};
    DeriveTweakDBID(const_cast<Red::TweakDBID*>(aOut), &suffix, *aBase);
}
}
