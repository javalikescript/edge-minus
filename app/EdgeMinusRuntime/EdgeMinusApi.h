#pragma once

#include <windows.foundation.metadata.h>

namespace EdgeMinusRuntime
{
  [Windows::Foundation::Metadata::AllowForWeb]
  public ref class EdgeMinusApi sealed
  {
  public:
    void log(Platform::String^ message);
  };
}
