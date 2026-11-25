// compile code:
// g++ serverMarker_c.cpp circleDetection.cpp getLocalIpAddresses.cpp setupUdpSocket.cpp -o serverMarker `pkg-config --cflags --libs opencv4`
// run code:
// ./serverMarker 1

#include <iostream>
#include <sstream>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>
#include <iomanip>
#include <bitset>
#include <cmath>

// OpenCV
#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>

// 自作ヘッダーのインクルード
#include "circleDetection.hpp" 
#include "getLocalIpAddresses.hpp"
#include "setupUdpSocket.hpp"

// プロトタイプ宣言
bool calibrateDohyo(cv::VideoCapture& cap, short int* radius, cv::Point* center);
void displayDebugVisuals(cv::Mat& frame, const cv::Point& center, short int radius);
void displayPathAndRobots(const cv::Mat& frame, const std::vector<short int>& certainList, 
                          const std::vector<std::vector<cv::Point2f>>& markerCorners,
                          const std::vector<int>& markerIds);

void displayRobots(const cv::Mat& frame, const std::vector<std::vector<cv::Point2f>>& markerCorners,
                          const std::vector<int>& markerIds);                          


typedef struct {
    short int dataIdentifier;      // 送信データ識別子
    short int edgeDetection;       // エッジ検出 (0 or 1)
    short int dohyoCenterX;        // 土俵中心 X
    short int dohyoCenterY;        // 土俵中心 Y
    short int dohyoRadius;         // 土俵半径
    short int id;                  // ロボットID
    short int fx, fy;              // フロント座標
    short int cx, cy;              // 中心座標
    short int rx, ry;              // リア座標
} robotIdCoodinates;

int main(int argc, char* argv[]) {
    
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <edgeDetection_value (0 or 1)>" << std::endl;
        return 1;
    }
    short int p_edge = static_cast<short int>(std::stoi(argv[1]));
    if (p_edge != 0 && p_edge != 1) {
          std::cerr << "Error: invalid edgeDetection value: " << p_edge << std::endl;
          std::exit(EXIT_FAILURE); 
    }
    

    std::printf("\nedge detection = %d\n",p_edge); 
	
    // IPアドレスの取得
    std::vector<std::string> ip_addresses = getLocalIpAddresses();
    std::cout << "Found IP addresses:" << std::endl;
    for (const auto &ip : ip_addresses) { std::cout << "  " << ip << std::endl; }

    // UDP ソケットの作成
    struct sockaddr_in broadcastAddr;
    int sock = setupUdpSocket(&broadcastAddr);
    if (sock < 0) { return 1; }

    // カメラのオープン
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Error: Cannot open camera." << std::endl;
        close(sock);
        return 1;
    }

    // ArUco 辞書とパラメータの設定
    //old version
    //cv::Ptr<cv::aruco::Dictionary> dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50);
    //cv::Ptr<cv::aruco::DetectorParameters> parameters = cv::aruco::DetectorParameters::create();
	// new version
    cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50);
    cv::aruco::DetectorParameters parameters;
    cv::aruco::ArucoDetector detector(dictionary, parameters);
    
    short int radius = 0;
	cv::Point center(0, 0);
	if(p_edge == 1){ 
		// 土俵のキャリブレーション
		std::cout << "Starting detection dohyo" << std::endl;

		if (!calibrateDohyo(cap, &radius, &center)) {
			std::cerr << "Calibration aborted or failed." << std::endl;
			cap.release();
			close(sock);
			return 1;
		}else{
			
		
		} 
	}

    std::cout << "Starting ArUco marker detection and UDP broadcast..." << std::endl;
    while (true) {
        cv::Mat frame;
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "Error: Empty frame." << std::endl;
            continue;
        }

        // マーカー検出
        std::vector<int> markerIds;
        std::vector<std::vector<cv::Point2f>> markerCorners, rejectedCandidates;
        // old version
        //cv::aruco::detectMarkers(frame, dictionary, markerCorners, markerIds, parameters, rejectedCandidates);
        detector.detectMarkers(frame, markerCorners, markerIds, rejectedCandidates);

        // ロボットデータの送信処理99
        if (!markerIds.empty()) {
            int numMarkers = markerIds.size();
            std::vector<robotIdCoodinates> theDetectedRobot(numMarkers);

            for (size_t i = 0; i < markerIds.size(); i++) {

                
                
                theDetectedRobot[i].dataIdentifier = (short int)markerIds[i];
                
				// computing the coordinates of the front, the centre and back of the robots
                cv::Point2f front     = (markerCorners[i][0] + markerCorners[i][1]) * 0.5f;
                cv::Point2f centerof4 = (markerCorners[i][0] + markerCorners[i][1] + markerCorners[i][2] + markerCorners[i][3]) * 0.25f;
                cv::Point2f rear      = (markerCorners[i][2] + markerCorners[i][3]) * 0.5f;

                

                short int p_edge = static_cast<short int>(std::stoi(argv[1]));
                if (p_edge != 0 && p_edge != 1) {
                    std::cerr << "Error: invalid edgeDetection value: " << p_edge << std::endl;
                    std::exit(EXIT_FAILURE); 
                }

                
                theDetectedRobot[i].edgeDetection  = p_edge;
                theDetectedRobot[i].dohyoCenterX   = static_cast<short int>(center.x);
                theDetectedRobot[i].dohyoCenterY   = static_cast<short int>(center.y);
                theDetectedRobot[i].dohyoRadius    = radius;
                theDetectedRobot[i].fx = static_cast<short int>(front.x);
                theDetectedRobot[i].fy = static_cast<short int>(front.y);
                theDetectedRobot[i].cx = static_cast<short int>(centerof4.x);
                theDetectedRobot[i].cy = static_cast<short int>(centerof4.y);
                theDetectedRobot[i].rx = static_cast<short int>(rear.x);
                theDetectedRobot[i].ry = static_cast<short int>(rear.y);

                std::printf("marker %d at (%d,%d)\n", markerIds[i],(int)theDetectedRobot[i].cx, (int)theDetectedRobot[i].cy);
            }
            

            sendto(sock, theDetectedRobot.data(), numMarkers * sizeof(robotIdCoodinates), 0,
                   (struct sockaddr *)&broadcastAddr, sizeof(broadcastAddr));
        }


        //DisplayPathAndRobots(frame, certainList, markerCorners, markerIds);
    #ifndef HEADLESS
        displayRobots(frame, markerCorners, markerIds);
        // デバッグ表示と経路表示（有効化済み）
        if (p_edge == 1) displayDebugVisuals(frame, center, radius);
        else cv::imshow("Frame", frame);;
        
    
        if ((cv::waitKey(30) & 0xFF) == 27) break;
    #endif
    }

    cap.release();
    close(sock);
    return 0;
}

bool calibrateDohyo(cv::VideoCapture& cap, short int* radius, cv::Point* center) {
    int nb = 0;
    while (true) {
        cv::Mat frame;
        if (!cap.read(frame) || frame.empty()) return false;
        if (nb < 50) {
            nb = circleDetection(&frame, radius, center);
        } else {
            break;
        }
        cv::imshow("detect circle", frame);
        if ((cv::waitKey(30) & 0xFF) == 27) return false;
    }
    cv::destroyWindow("detect circle");
    return true;
}

void displayDebugVisuals(cv::Mat& frame, const cv::Point& center, short int radius) {
    int size = 10;
    cv::Scalar color(0, 0, 255);
    cv::line(frame, cv::Point(center.x - size, center.y - size), cv::Point(center.x + size, center.y + size), color, 2);
    cv::line(frame, cv::Point(center.x - size, center.y + size), cv::Point(center.x + size, center.y - size), color, 2);
    cv::circle(frame, center, radius, cv::Scalar(255, 0, 255), 3);
    cv::imshow("Frame", frame);
}

void displayPathAndRobots(const cv::Mat& frame, const std::vector<short int>& certainList, 
                          const std::vector<std::vector<cv::Point2f>>& markerCorners,
                          const std::vector<int>& markerIds) {


    // 経路の描画
    if (certainList.size() >= 4) {
        for (size_t i = 0; i < certainList.size() - 2; i += 2) {
            cv::Point p1(certainList[i], certainList[i+1]);
            cv::Point p2(certainList[i+2], certainList[i+3]);
            cv::circle(frame, p1, 5, cv::Scalar(0, 255, 0), -1);
            cv::line(frame, p1, p2, cv::Scalar(255, 255, 0), 2);
        }
        cv::Point lastPoint(certainList[certainList.size()-2], certainList[certainList.size()-1]);
        cv::circle(frame, lastPoint, 8, cv::Scalar(0, 0, 255), -1);
    }

    // ロボットの描画
    for (size_t i = 0; i < markerIds.size(); i++) {
        cv::Point2f center = (markerCorners[i][0] + markerCorners[i][1] + markerCorners[i][2] + markerCorners[i][3]) * 0.25f;
        cv::Point2f front = (markerCorners[i][0] + markerCorners[i][1]) * 0.5f;

        cv::putText(frame, "ID:" + std::to_string(markerIds[i]), 
                    cv::Point(center.x + 10, center.y - 10), 
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 0, 0), 2);

        cv::arrowedLine(frame, cv::Point(center.x, center.y), cv::Point(front.x, front.y), 
                        cv::Scalar(0, 0, 255), 3, 8, 0, 0.3);
        cv::circle(frame, center, 10, cv::Scalar(255, 0, 0), 2);
    }

    
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// the function  displayRobots spots on the frame each robot ,displaying their id and marking the location
// imput parameters: 	Mat& frame 
//						an array containing the coordinates and the id of each robot
//						an array containing the id of each robot
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////// 
void displayRobots(const cv::Mat& frame, const std::vector<std::vector<cv::Point2f>>& markerCorners,
                          const std::vector<int>& markerIds) {




    // ロボットの描画
    for (size_t i = 0; i < markerIds.size(); i++) {
        cv::Point2f center = (markerCorners[i][0] + markerCorners[i][1] + markerCorners[i][2] + markerCorners[i][3]) * 0.25f;
        cv::Point2f front = (markerCorners[i][0] + markerCorners[i][1]) * 0.5f;

        cv::putText(frame, "ID:" + std::to_string(markerIds[i]), 
                    cv::Point(center.x + 10, center.y - 10), 
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 0, 0), 2);

        cv::arrowedLine(frame, cv::Point(center.x, center.y), cv::Point(front.x, front.y), 
                        cv::Scalar(0, 0, 255), 3, 8, 0, 0.3);
        cv::circle(frame, center, 10, cv::Scalar(255, 0, 0), 2);
    }

   
}
