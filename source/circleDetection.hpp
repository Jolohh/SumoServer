#ifndef CIRCLE_DETECTION_HPP
#define CIRCLE_DETECTION_HPP

#include <opencv2/opencv.hpp>
#include <vector>

int circleDetection(cv::Mat *_frame, short int *_radius, cv::Point *_center);

#endif // CIRCLE_DETECTION_HPP
