import cv2, PIL, os
from cv2 import aruco


aruco_dict = aruco.getPredefinedDictionary(aruco.DICT_4X4_50)
arucoParams = aruco.DetectorParameters()
detector = cv2.aruco.ArucoDetector(aruco_dict, arucoParams)

camera_id = 1
delay = 100
window_name = 'OpenCV QR Code'


cap = cv2.VideoCapture(camera_id,cv2.CAP_DSHOW)

while True:
    ret, QueryImg = cap.read()

    if ret:
        
        #if not QueryImg == None:
        # grayscale image
        gray = cv2.cvtColor(QueryImg,cv2.COLOR_RGB2GRAY)

        # Detect Aruco markers
        corners, ids, rejectedImgPoints = detector.detectMarkers(gray)
    
        # Make sure more than 0 markers were detected before printing them out
        if ids is not None and len(ids) > 0:
            # Print corners and ids to the console
            for i, corner in zip(ids, corners):
                print('ID: {}; Corners: {}'.format(i, corner))
                if i == 9: 
                    centreX = int(corner[0][3][0])
                    centreY = int(corner[0][3][1]) 
                    cv2.circle(QueryImg,(centreX,centreY),10,(255,0,0),2)
                    print("corner 0 = ", centreX,centreY)

            # Outline all of the markers detected in our image
            QueryImg = aruco.drawDetectedMarkers(QueryImg, corners, borderColor=(0, 0, 255))
        # Display our image
        cv2.imshow('QueryImage', QueryImg)
        if cv2.waitKey(delay) & 0xFF == ord('q'):
                break

cv2.destroyAllWindows()