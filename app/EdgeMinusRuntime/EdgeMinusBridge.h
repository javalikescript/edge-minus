#pragma once

using EdgeMinusLogCallback = void(__cdecl*)(wchar_t const* value, unsigned int length);
using EdgeMinusSetLogCallbackFn = void(__cdecl*)(EdgeMinusLogCallback);

inline constexpr char kEdgeMinusSetLogCallbackName[] = "EdgeMinusSetLogCallback";
