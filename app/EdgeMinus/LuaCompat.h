#pragma once

#define l_popen(L, c, m) ((void)(L), (void)(c), (void)(m), luaL_error(L, "'popen' not supported"), (FILE*)0)
#define l_pclose(L, f) ((void)(L), (void)(f), -1)
