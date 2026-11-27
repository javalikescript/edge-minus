#pragma once

using EdgeMinusLogCallback = void(__cdecl*)(void* context, wchar_t const* value, unsigned int length);
using EdgeMinusStatusCallback = void(__cdecl*)(void* context, wchar_t const* value, unsigned int length);
using EdgeMinusNotifyCallback = void(__cdecl*)(void* context, wchar_t const* title,
                                               unsigned int titleLength, wchar_t const* message,
                                               unsigned int messageLength);
using EdgeMinusInvokeLuaCallback = void(__cdecl*)(void* context, wchar_t const* chunk, unsigned int chunkLength,
                                                 wchar_t** result, unsigned int* resultLength);

struct EdgeMinusCallbacks {
  void* context;
  EdgeMinusLogCallback log;
  EdgeMinusStatusCallback status;
  EdgeMinusNotifyCallback notify;
  EdgeMinusInvokeLuaCallback invokeLua;
};

using EdgeMinusSetCallbacksFn = void(__cdecl*)(EdgeMinusCallbacks callbacks);

inline constexpr char kEdgeMinusSetCallbacksName[] = "EdgeMinusSetCallbacks";
