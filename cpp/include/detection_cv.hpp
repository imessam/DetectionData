#pragma once

#include "detection.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <string_view>

namespace detectiondata {

/**
 * @brief Error codes returned by DetectionCv OpenCV conversion helpers.
 */
enum class DetectionDataError : std::uint8_t {
  EmptyMask,
  UnsupportedChannels
};

/**
 * @brief Class wrapper for OpenCV <-> detectiondata::Mask conversions.
 */
class DetectionCv {
public:
  [[nodiscard]] static constexpr auto
  errorToString(DetectionDataError error) noexcept -> std::string_view {
    switch (error) {
    case DetectionDataError::EmptyMask:
      return "Mask or image is empty";
    case DetectionDataError::UnsupportedChannels:
      return "Unsupported channel count (expected 1, 3, or 4)";
    }
    return "Unknown DetectionData error";
  }

  /**
   * @brief Return a zero-copy CV_8UC1 cv::Mat view over a Mask buffer.
   *
   * The returned cv::Mat does not own its memory; it stays valid while `mask`
   * remains alive and unmodified.
   */
  [[nodiscard]] static auto maskToCvMatView(const Mask &mask)
      -> std::expected<cv::Mat, DetectionDataError> {
    if (mask.empty()) {
      return std::unexpected(DetectionDataError::EmptyMask);
    }
    return cv::Mat(mask.height, mask.width, CV_8UC1,
                   const_cast<std::uint8_t *>(mask.data.data()));
  }

  /**
   * @brief Copy a cv::Mat mask into an owning contiguous Mask (CV_8UC1).
   */
  [[nodiscard]] static auto maskFromCvMat(const cv::Mat &mat)
      -> std::expected<Mask, DetectionDataError> {
    if (mat.empty()) {
      return std::unexpected(DetectionDataError::EmptyMask);
    }

    cv::Mat single_channel;
    if (mat.channels() == CHANNELS_GRAY) {
      single_channel = mat;
    } else if (mat.channels() == CHANNELS_BGR) {
      cv::cvtColor(mat, single_channel, cv::COLOR_BGR2GRAY);
    } else if (mat.channels() == CHANNELS_BGRA) {
      cv::cvtColor(mat, single_channel, cv::COLOR_BGRA2GRAY);
    } else {
      return std::unexpected(DetectionDataError::UnsupportedChannels);
    }

    cv::Mat mask_u8;
    if (single_channel.type() == CV_8UC1) {
      mask_u8 = single_channel;
    } else {
      single_channel.convertTo(mask_u8, CV_8UC1);
    }

    if (!mask_u8.isContinuous()) {
      mask_u8 = mask_u8.clone();
    }

    Mask out;
    out.width = mask_u8.cols;
    out.height = mask_u8.rows;
    const std::size_t num_bytes = static_cast<std::size_t>(out.width) *
                                  static_cast<std::size_t>(out.height);
    out.data.resize(num_bytes);
    std::memcpy(out.data.data(), mask_u8.data, num_bytes);
    return out;
  }

private:
  static constexpr int CHANNELS_GRAY = 1;
  static constexpr int CHANNELS_BGR = 3;
  static constexpr int CHANNELS_BGRA = 4;
};

} // namespace detectiondata
