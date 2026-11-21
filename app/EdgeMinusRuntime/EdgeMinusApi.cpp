#include "EdgeMinusApi.h"

#include <atomic>

#include "EdgeMinusBridge.h"

namespace {
  std::atomic<EdgeMinusLogCallback> g_logCallback{nullptr};
}

extern "C" __declspec(dllexport) void __cdecl EdgeMinusSetLogCallback(EdgeMinusLogCallback callback) {
  g_logCallback.store(callback);
}

void EdgeMinusRuntime::EdgeMinusApi::log(Platform::String^ message) {
  auto callback = g_logCallback.load();
  if (callback && message) {
    callback(message->Data(), message->Length());
  }
}
