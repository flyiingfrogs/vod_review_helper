#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>
#include <filesystem>

using namespace std;
using namespace cv;

namespace fs = filesystem;

int main() {

    string path = R"(..\testVideos\2026-02-23 20-22-09.mp4)";
    
    if (!fs::exists(path)) {
        cout << "ERROR: FILE DOES NOT EXIST: " << path << endl;
        return -1;
    } else {
        cout<< "path found" << endl;
    }

    VideoCapture cap(path);

    if (!cap.isOpened()) {
        cout << "ERROR: COULD NOT OPEN FILE" << endl;
        return -1;
    } else {
        cout << "VIDEO OPENED SUCCESSFULLY" << endl;
    }

    // get video properties
    int frame_count = static_cast<int>(cap.get(CAP_PROP_FRAME_COUNT)); //get total frames
    double fps = cap.get(CAP_PROP_FPS); // get fps
    cout << "TOTAL FRAMES: " << frame_count << ", FPS: " <<fps<< endl;

    auto orb = ORB::create();
    Mat templateImg = imread(R"(..\templates\baiken\baiken_2_neutral.png)");
    resize(templateImg, templateImg, Size(), 0.45, 0.45);

    Mat mask;

    cvtColor(templateImg, mask, COLOR_BGR2GRAY);
    threshold(mask, mask, 10, 255, THRESH_BINARY);
    //cvtColor(templateImg, templateImg, COLOR_BGR2GRAY);
    // going frame by frame
    while (true) {
        Mat frame;
        bool ret = cap.read(frame);
        if (!ret) {
            cout << "End of video or error occured" << endl;
            break;
        }

        Mat result;
        matchTemplate(frame, templateImg, result, TM_CCOEFF_NORMED, mask);
        
        double minVal, maxVal;
        Point minLoc, maxLoc;
        minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);

        cout << "BEST MATCH CONFIDENCE: " << maxVal << endl;

        rectangle(frame, maxLoc,
                Point(maxLoc.x + templateImg.cols, maxLoc.y + templateImg.rows),
                Scalar(0,255,0), 2);

        imshow("mask", mask);



        imshow("video frame", frame);
        char key = waitKey(1);
        if(key == 'q') {
            break;
        }
    }

    cap.release();
    destroyAllWindows();
    return 0;
}
