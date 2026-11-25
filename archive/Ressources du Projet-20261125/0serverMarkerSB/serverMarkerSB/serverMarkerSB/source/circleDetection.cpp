#include "circleDetection.hpp"

int circleDetection(cv::Mat *_frame, short int *_radius, cv::Point *_center){
    static int timesNb = 0;
    static int radiusMean = 0;
    static int centerXMean = 0;
    static int centerYMean = 0;

    cv::Mat gray, binary;
    cv::cvtColor(*_frame, gray, cv::COLOR_BGR2GRAY);
    cv::medianBlur(gray, gray, 5);

    // binary
    cv::threshold(gray, binary, 175, 255, cv::THRESH_BINARY);
    int rows = gray.rows;

    std::vector<cv::Vec3f> circles;
    
    cv::HoughCircles(
        binary,
        circles,
        cv::HOUGH_GRADIENT,
        1,            // dp
        1000,         // minDist
        100,          // param1
        15,           // param2
        static_cast<int>(rows * 0.4), // minRadius
        static_cast<int>(rows * 1.0)  // maxRadius
    );


    if (!circles.empty() && timesNb < 50) {
        _center->x = cvRound(circles[0][0]); 
        _center->y = cvRound(circles[0][1]);
        *_radius = cvRound(circles[0][2]);

        int size = 10;
        cv::Scalar color(0, 0, 255);
        int thickness = 2;     
        cv::line(*_frame, cv::Point(_center->x - size, _center->y - size), 
                          cv::Point(_center->x + size, _center->y + size), color, thickness);
        cv::line(*_frame, cv::Point(_center->x - size, _center->y + size), 
                          cv::Point(_center->x + size, _center->y - size), color, thickness);
        cv::circle(*_frame, *_center, *_radius, cv::Scalar(255, 0, 255), 3);
        

        timesNb++;
        radiusMean += *_radius;   
        centerXMean += _center->x;
        centerYMean += _center->y;

        if (timesNb == 50) {
            *_radius = radiusMean / 50;
            _center->x = centerXMean / 50;
            _center->y = centerYMean / 50;
        }
    }
    
    return timesNb;
}