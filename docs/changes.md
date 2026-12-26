# Changelog

## Unreleased (`feat/initial-detection-data`)

- Initial standalone repository extracted from `ComputerVision-core`.
- Provides `detection_data::detection_data` CMake INTERFACE target and Python `detection_data` package.
- **refactor:** upgrade to C++23 (`cxx_std_23`), restore `cpp/cmake/common.cmake`, and wrap `detection_cv.hpp` helpers into `DetectionCv` returning `std::expected<..., DetectionDataError>`.
