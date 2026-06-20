#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>
#include <opencv2/dnn.hpp>
#include <filesystem>

using namespace std;
using namespace cv;

namespace fs = filesystem;

int main() {

    dnn::Net net = cv::dnn::readNetFromONNX(R"(..\best.onnx)");

    string path = R"(..\testVideos\2026-02-23 20-22-09 - Trim.mp4)";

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
    
    // before the while loop, after reading first frame or just using known video dims
    int origW = (int)cap.get(CAP_PROP_FRAME_WIDTH);
    int origH = (int)cap.get(CAP_PROP_FRAME_HEIGHT);
    float r = min(640.0f / origW, 640.0f / origH);
    int newW = (int)(origW * r);
    int newH = (int)(origH * r);
    int padW = (640 - newW) / 2;
    int padH = (640 - newH) / 2;

    // keeping track of jumps
    bool inJump = false;
    int jumpCount = 0;
    int groundY = -1;

    // going frame by frame
    while (true) {
        Mat frame;
        bool ret = cap.read(frame);
        if (!ret) {
            cout << "End of video or error occured" << endl;
            break;
        }

        Mat resized;
        resize(frame, resized, Size(newW, newH));
        Mat letterboxed(640, 640, CV_8UC3, Scalar(114, 114, 114));
        resized.copyTo(letterboxed(Rect(padW, padH, newW, newH)));

        Mat blob;
        dnn::blobFromImage(letterboxed, blob, 1.0/255.0, Size(640, 640), Scalar(), true, false);

        net.setInput(blob);
        Mat output = net.forward();

        Mat raw(output.size[1], output.size[2], CV_32F, output.ptr<float>());
        Mat detections;
        transpose(raw, detections);

        float confThreshold = 0.9f;
        vector<Rect> boxes;
        vector<float> confidences;

        for (int i = 0; i < detections.rows; i++) {
            float conf = detections.at<float>(i, 4);
            if (conf < confThreshold) continue;

            float cx = detections.at<float>(i, 0);
            float cy = detections.at<float>(i, 1);
            float w  = detections.at<float>(i, 2);
            float h  = detections.at<float>(i, 3);

            cx = (cx - padW) / r;
            cy = (cy - padH) / r;
            w  = w / r;
            h  = h / r;

            int x = (int)(cx - w / 2);
            int y = (int)(cy - h / 2);

            boxes.push_back(Rect(x, y, (int)w, (int)h));
            confidences.push_back(conf);
        }

        vector<int> indices;
        dnn::NMSBoxes(boxes, confidences, 0.5f, 0.4f, indices);

        for (int idx : indices) {
            rectangle(frame, boxes[idx], Scalar(0, 255, 0), 2);
            putText(frame, "baiken " + to_string(confidences[idx]).substr(0, 4),
                    Point(boxes[idx].x, boxes[idx].y - 5),
                    FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 255, 0), 1);
        }

        Rect bestBox;
        bool hasDetection = false;
        if (!indices.empty()) {
            bestBox = boxes[indices[0]];
            hasDetection = true;
            int currentY = bestBox.y;
            if (groundY == -1) {
                groundY = currentY;
            }

            int threshold = 30; //subject to change

            if (!inJump && (groundY - currentY) > threshold) {
                inJump = true;
                jumpCount++;
                cout << "JUMP DETECTED! TOTAL: " << jumpCount
                    << " | Confidence: " << confidences[indices[0]] << endl;
            }

            if (inJump && currentY >= groundY - 5) {
                inJump = false;
            }

        }

        putText(frame, "Jumps: " + to_string(jumpCount), Point(20, 40),
                FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0,255,255), 2);
            
        if (inJump && hasDetection) {
            putText(frame, "JUMP", Point(bestBox.x, bestBox.y - 20),
                    FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0,0,255), 2);
        }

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
