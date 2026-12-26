# C++ API

Include `detection.h` for OpenCV-free structures in `namespace detectiondata`:

- `BoundingBox` (`x_left`, `y_top`, `width`, `height`)
- `NormalizedBoundingBox` (`x_left`, `y_top`, `width`, `height`)
- `Mask` (`data`, `width`, `height`)
- `Detection` (`box`, `normalized_box`, `conf`, `class_id`, `track_id`, `is_tracked`, `mask`)
- `Detections` (`vec_detections`, `fps_detection`)

Include `detection_cv.hpp` when OpenCV is available for `DetectionCv::maskFromCvMat()` and `DetectionCv::maskToCvMatView()`, returning `std::expected<..., DetectionDataError>`.
