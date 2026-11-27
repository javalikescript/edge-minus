#include "EdgeMinusApi.h"

#include <atomic>
#include <combaseapi.h>

#include "EdgeMinusBridge.h"

namespace {
  std::atomic<EdgeMinusCallbacks> g_callbacks{EdgeMinusCallbacks{}};
}

extern "C" __declspec(dllexport) void __cdecl EdgeMinusSetCallbacks(EdgeMinusCallbacks callbacks) {
  g_callbacks.store(callbacks);
}

void EdgeMinusRuntime::EdgeMinusApi::log(Platform::String^ message) {
  const auto callbacks = g_callbacks.load();
  if (callbacks.log && message) {
    callbacks.log(callbacks.context, message->Data(), message->Length());
  }
}

void EdgeMinusRuntime::EdgeMinusApi::status(Platform::String^ message) {
  const auto callbacks = g_callbacks.load();
  if (callbacks.status && message) {
    callbacks.status(callbacks.context, message->Data(), message->Length());
  }
}

void EdgeMinusRuntime::EdgeMinusApi::notify(Platform::String^ id, Platform::String^ message) {
  const auto callbacks = g_callbacks.load();
  if (callbacks.notify && id && message) {
    callbacks.notify(callbacks.context, id->Data(), id->Length(), message->Data(), message->Length());
  }
}

Platform::String^ EdgeMinusRuntime::EdgeMinusApi::invokeLua(Platform::String^ chunk) {
  wchar_t* value = nullptr;
  unsigned int length = 0;
  const auto callbacks = g_callbacks.load();
  if (callbacks.invokeLua && chunk) {
    callbacks.invokeLua(callbacks.context, chunk->Data(), chunk->Length(), &value, &length);
  }
  if (!value || length == 0) {
    CoTaskMemFree(value);
    return ref new Platform::String(L"");
  }
  Platform::String^ result = ref new Platform::String(value, length);
  CoTaskMemFree(value);
  return result;
}
