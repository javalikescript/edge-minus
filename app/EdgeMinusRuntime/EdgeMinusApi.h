#pragma once

#include <windows.foundation.metadata.h>

namespace EdgeMinusRuntime
{
  [Windows::Foundation::Metadata::AllowForWeb]
  public ref class EdgeMinusApi sealed
  {
  public:
    void log(Platform::String^ message);
    void status(Platform::String^ message);
    void notify(Platform::String^ id, Platform::String^ message);
    Platform::String^ invokeLua(Platform::String^ chunk);
  };
}
