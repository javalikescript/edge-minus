#include "EdgeMinusApi.h"

#include <atomic>

#include "EdgeMinusBridge.h"

namespace {
  std::atomic<EdgeMinusCallbacks> g_callbacks{EdgeMinusCallbacks{nullptr, nullptr, nullptr, nullptr}};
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
