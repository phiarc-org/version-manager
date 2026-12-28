# Version Manager

A lightweight C++23 library and CMake module for version number parsing, formatting, and numeric version conversion.

## Requirements

* `C++23` compatible compiler and standard library.
* CMake `3.21` or later.

## FetchContent

```cmake
include(FetchContent)
FetchContent_Declare(PhiARC_VersionManager
    GIT_REPOSITORY https://gitlab.com/phiarc/version-manager.git
    GIT_TAG v1.0.0-alpha.1
)

FetchContent_MakeAvailable(PhiARC_VersionManager)
target_link_libraries(ExampleProject PRIVATE PhiARC::Version)
list(APPEND CMAKE_MODULE_PATH "${phiarc_versionmanager_SOURCE_DIR}/cmake/phiarc")
```

## C++ Usage

Include the public header:

`#include <phiarc/version/VersionNumber.hpp>`

Parse a version `string`:

```c++
#include <iostream>

#include <phiarc/version/VersionNumber.hpp>

int main() {
    const auto version = VersionNumber::Parse("1.2.3-alpha.1");
    if (version.has_value()) {
        std::cerr << "Invalid version number.\n";
        return 1;
    }
    
    std::cout << version->ToCoreVer() << '\n';
    std::cout << version->ToSemVer() << '\n';
    std::cout << version->ToNumVer() << '\n';
}
```

`VersionNumber` also supports `std::format`:

`std::cout << std::format("{}", *version);`

## CMake Module

The project provides `NumericVersion.cmake`, which defines:

`get_numeric_version(SEM_VERSION NUMERIC_VERSION)`

To use the module, add its directory to `CMAKE_MODULE_PATH`:

```cmake
include(NumericVersion)

get_numeric_version("1.2.3-alpha.1" NUMERIC_VERSION)
message(STATUS "Numeric version: ${NUMERIC_VERSION}")
```

## Version Format

The version format is:

```text
MAJOR.MINOR.PATCH
MAJOR.MINOR.PATCH-alpha.N
MAJOR.MINOR.PATCH-beta.N
MAJOR.MINOR.PATCH-rc.N
```

Release tags use the v prefix.

Numeric version mapping:

| Version Type | Numeric Offset|
|--------------|-------------------|
| Alpha        | 00000      |
| Beta         | 10000     | 
| RC           | 20000          |
| Stable       | 60000       | 

## Testing

The project uses GoogleTest for C++ tests and CTest for test execution.


## License

Copyright (c) 2026 PhiARC Inc.  
Licensed under the Apache License, Version 2.0.

See [LICENSE](/LICENSE) for details.
