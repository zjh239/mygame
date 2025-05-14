## SDL2 tutorial practice

The c++20 modules feature is used during the study of SDL2, since the compiler support is not complete, some notes are put here.

### Compiling the standard library

Instead of including the header of standard library, the std library need to be compiled to module before compiling our own code. As follows:

```bash
g++ -fmodules-ts -x c++-system-header iostream
g++ -fmodules-ts -x c++-system-header vector
```

### Compiling the SDL3 library

```bash
g++ -fmodules-ts -x c++header -fdiractives-only /usr/include/SDL3/SDL.h -DSDL_cpuinfo_h_
```

Note that, the SDL2 library is imported differently in conventional way and in modules.

```cpp
import <SDL3/SDL.h>;    // In modules
#include "SDL3/SDL.h"   // The old way
```

### Compiling the code (GNU compiler)

Suppose we have three files, `main.cpp`, `lib.cpp`, and `lib.cxx`. With GNU compiler the compiling is

```bash
g++ main.cpp lib.cpp lib.cxx -lsdl3                 # The old way
g++ -fmodules-ts main.cpp lib.cpp lib.cxx -lSDL3    # In modules
```

Also, in some documents the `.cppm` suffix is used for the module files. Because it is not a recogenizable suffix for GNU C++ compiler in default, the `-x c++` option must be used when compiling these files.

```bash
g++ -fmodules-ts main.cpp lib.cpp -x c++ lib.cppm
```

And, after creating `lib.o`, the conventional command also works.

```bash
g++ -fmodules-ts main.cpp lib.o
```
