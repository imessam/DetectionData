# Changelog

## Unreleased (`feat/initial-detection-data`)

- Initial standalone repository extracted from `ComputerVision-core`.
- Provides `detection_data::detection_data` CMake INTERFACE target (`detection.h`, `detection_cv.hpp`) and Python `detection_data` package.
- Adds GTest suite, pytest suite, MkDocs docs, and GitHub Actions CI.
- **refactor:** upgrade to C++23 (`cxx_std_23`), restore `cpp/cmake/common.cmake`, and wrap `detection_cv.hpp` helpers into `DetectionCv` returning `std::expected<..., DetectionDataError>`.
