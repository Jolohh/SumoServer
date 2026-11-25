import numpy as np
import cv2, PIL, os
from cv2 import aruco
import matplotlib.pyplot as plt
import matplotlib as mpl

aruco_dict = aruco.getPredefinedDictionary(aruco.DICT_4X4_50)
arucoParams = aruco.DetectorParameters()

QueryImg = cv2.imread('myMarkers1.jpg',cv2.IMREAD_ANYCOLOR)
#if not QueryImg == None:
# grayscale image
gray = cv2.cvtColor(QueryImg,cv2.COLOR_RGB2GRAY)

# Detect Aruco markers
#corners, ids, rejectedImgPoints = aruco.detectMarkers(gray, parameters=cv2.ARUCO_PARAMETERS)
corners, ids, rejectedImgPoints = aruco.detectMarkers(gray,aruco_dict,parameters=arucoParams)
# Make sure all 5 markers were detected before printing them out
if ids is not None and len(ids) > 5:
    # Print corners and ids to the console
    for i, corner in zip(ids, corners):
        print('ID: {}; Corners: {}'.format(i, corner))

    # Outline all of the markers detected in our image
    QueryImg = aruco.drawDetectedMarkers(QueryImg, corners, borderColor=(0, 0, 255))



# Display our image
cv2.imshow('QueryImage', QueryImg)


# Exit at the end of the video on the 'q' keypress
cv2.waitKey(0)
