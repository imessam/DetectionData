# DetectionData

Shared OpenCV-free **C++23** and **Python** detection data structures (`BoundingBox`, `NormalizedBoundingBox`, `Mask`, `Detection`, `Detections`) with an optional OpenCV `Mask` bridge (`detection_cv.hpp`, `DetectionCv` returning `std::expected<..., DetectionDataError>`).

## CMake Submodule Usage

```cmake
include(${CMAKE_CURRENT_LIST_DIR}/DetectionData/cpp/src/CMakeLists.txt)
target_link_libraries(my_target PUBLIC detection_data::detection_data)
```

Headers: `#include "detection.h"` and optional `#include "detection_cv.hpp"` (OpenCV bridge).

## Standalone Build & Test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DENABLE_TESTS=ON
cmake --build build -j$(nproc)
ctest --test-dir build --output-on-failure
pytest
```
