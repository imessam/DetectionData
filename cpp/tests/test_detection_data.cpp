#include "detection.h"
#ifdef HAVE_OPENCV
#include "detection_cv.hpp"
#endif
#include <gtest/gtest.h>

TEST(DetectionDataTest, StructConstructionAndDefaults) {
  const detectiondata::BoundingBox box(10, 20, 30, 40);
  EXPECT_EQ(box.x_left, 10);
  EXPECT_EQ(box.y_top, 20);
  EXPECT_EQ(box.width, 30);
  EXPECT_EQ(box.height, 40);

  const detectiondata::NormalizedBoundingBox nbox(0.1F, 0.2F, 0.3F, 0.4F);
  EXPECT_FLOAT_EQ(nbox.x_left, 0.1F);
  EXPECT_FLOAT_EQ(nbox.height, 0.4F);

  detectiondata::Detection det;
  det.box = box;
  det.normalized_box = nbox;
  det.conf = 0.9F;
  det.class_id = 2;
  EXPECT_TRUE(det.mask.empty());
  EXPECT_FALSE(det.is_tracked);
  EXPECT_EQ(det.track_id, -1);

  detectiondata::Detections batch;
  batch.vec_detections.push_back(det);
  batch.fps_detection = 30.0F;
  ASSERT_EQ(batch.vec_detections.size(), 1U);
  EXPECT_EQ(batch.vec_detections.front().class_id, 2);
}

#ifdef HAVE_OPENCV
TEST(DetectionDataTest, MaskOpenCvRoundTrip) {
  cv::Mat mask = cv::Mat::zeros(16, 24, CV_8UC1);
  mask(cv::Rect(4, 4, 8, 8)).setTo(255);
  const auto raw = detectiondata::DetectionCv::maskFromCvMat(mask);
  ASSERT_TRUE(raw.has_value());
  ASSERT_FALSE(raw->empty());
  EXPECT_EQ(raw->height, 16);
  EXPECT_EQ(raw->width, 24);

  const auto view = detectiondata::DetectionCv::maskToCvMatView(*raw);
  ASSERT_TRUE(view.has_value());
  EXPECT_EQ(cv::countNonZero(*view), 64);

  const detectiondata::Mask empty_mask;
  const auto empty_view =
      detectiondata::DetectionCv::maskToCvMatView(empty_mask);
  ASSERT_FALSE(empty_view.has_value());
  EXPECT_EQ(empty_view.error(), detectiondata::DetectionDataError::EmptyMask);

  const cv::Mat empty_mat;
  const auto empty_raw = detectiondata::DetectionCv::maskFromCvMat(empty_mat);
  ASSERT_FALSE(empty_raw.has_value());
  EXPECT_EQ(empty_raw.error(), detectiondata::DetectionDataError::EmptyMask);

  const cv::Mat two_ch = cv::Mat::zeros(4, 4, CV_8UC2);
  const auto bad_ch = detectiondata::DetectionCv::maskFromCvMat(two_ch);
  ASSERT_FALSE(bad_ch.has_value());
  EXPECT_EQ(bad_ch.error(),
            detectiondata::DetectionDataError::UnsupportedChannels);
  EXPECT_FALSE(
      detectiondata::DetectionCv::errorToString(bad_ch.error()).empty());
}
#endif
