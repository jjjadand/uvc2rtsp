// #include "opencv2/core/core.hpp"    
// #include "opencv2/imgproc/imgproc.hpp"    
// #include "opencv2/calib3d/calib3d.hpp"    
// #include "opencv2/highgui/highgui.hpp"    
// #include <opencv2/imgproc/types_c.h>
// #include <iostream>    
// #include <fstream>    
// #include <string>
// #include <time.h>
// #include "AvH264.h"


// int main(int argc, char* argv[])
// {
//     cv::VideoCapture cap(2);

//     // 使用FFmpeg进行推流
//     //FILE *file = popen("ffmpeg -f rawvideo -pix_fmt bgr24 -s 1920x1080 -i - -c:v libx264 -pix_fmt yuv420p -tune zerolatency -sc_threshold 499 -profile:a high -preset ultrafast -rtsp_transport udp -f rtsp rtsp://192.168.31.151:8554/test", "w"); //推流地址
//     FILE *file = popen(
//     "ffmpeg "
//     "-f rawvideo -pix_fmt yuv420p -s 1920x1080 -r 10 -i -"  // 输入格式与摄像头一致
//     "-c:v libx264 "                                  // 视频编码器
//     "-pix_fmt yuv420p "                              // 输出像素格式
//     "-profile:v high "                               // 修正为v
//     "-preset ultrafast "                             // 编码速度
//     "-tune zerolatency "                             // 低延迟模式
//     "-g 50 "                                         // 关键帧间隔
//     "-rtsp_transport tcp "                           // 使用 TCP 传输（提高兼容性）
//     "-f rtsp "                                       // 输出格式
//     "rtsp://192.168.12.111:1554/test",               // RTSP 地址
//     "w"
//     );
//     if (!cap.isOpened()) 
//     {
//         std::cerr << "ERROR!!Unable to open camera\n";
//         return -1;
//     }
//     cv::Mat img;
//     AvH264 h264;
//     AvH264EncConfig conf;
//     conf.bit_rate = 320000;
//     conf.width = 1920;
//     conf.height = 1080;
//     conf.gop_size = 250;
//     conf.max_b_frames = 0;
//     conf.frame_rate = 10;
//     h264.open(conf);

//     while (true)
//     {
//         bool ret = cap.read(img);  // 读取视频帧
//         cv::namedWindow("demo", 1);
        
//         if (!ret) 
//         {
//              std::cerr << "Failed to capture image from camera." << std::endl;
//             // 将视频的指针重新设置到视频的开头
//             cap.set(cv::CAP_PROP_POS_FRAMES, 0);
//             continue;
//         }
        
//         // 编码为264
//         AVPacket *pkt = h264.encode(img);
        
//         cv::Mat img_bgr;
//         if (img.channels() == 2) {
//             cv::cvtColor(img, img_bgr, cv::COLOR_YUV2BGR_YUY2);  // 转换 YUY2 为 BGR
//         } else {
//             img_bgr = img;  // 如果已经是 BGR 格式，直接使用
//         }

//                 // 将 BGR 转换为 YUV420P（FFmpeg 支持的格式）
//         cv::Mat yuv_img;
//         cv::cvtColor(img, yuv_img, cv::COLOR_BGR2YUV_I420);
//         //cv::imshow("demo", img);
//         cv::waitKey(1);
//         // 将视频帧写入FFmpeg管道
//         size_t written = fwrite((char*)yuv_img.data, sizeof(unsigned char), yuv_img.total() * sizeof(unsigned char), file);
// //        if (written != img.rows * img.cols * 3) {
// //            std::cerr << "---------------------" << std::endl;
// //            break;
// //        }
        
//     }
//     cap.release(); //释放相机捕获对象
//     cv::destroyAllWindows(); //关闭所有窗口
//     return 0;
// }






#include <opencv2/opencv.hpp>
#include <iostream>

int main(int argc, char* argv[]) {
    cv::VideoCapture cap(2);
    if (!cap.isOpened()) {
        std::cerr << "无法打开摄像头！\n";
        return -1;
    }

    // 设置摄像头分辨率
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1920);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 1080);

    // FFmpeg 推流命令
    FILE *file = popen(
        "ffmpeg -f rawvideo -pix_fmt yuv420p -s 1920x1080 -r 10 -i - "
        "-c:v libx264 -pix_fmt yuv420p -profile:v high -preset ultrafast "
        "-tune zerolatency -g 50 -rtsp_transport tcp -f rtsp rtsp://127.0.0.1:8554/test",
        "w"
    );
    if (!file) {
        std::cerr << "启动 FFmpeg 失败！\n";
        return -1;
    }

    cv::Mat img;
    while (true) {
        if (!cap.read(img)) {
            std::cerr << "捕获帧失败！\n";
            continue;
        }

        // 转换为 BGR 格式
        cv::Mat img_bgr;
        if (img.channels() == 2) {
            cv::cvtColor(img, img_bgr, cv::COLOR_YUV2BGR_YUY2);
        } else {
            img_bgr = img;
        }

        // 转换为 YUV420P
        cv::Mat yuv_img;
        cv::cvtColor(img_bgr, yuv_img, cv::COLOR_BGR2YUV_I420);

        // 写入 FFmpeg 管道
        size_t data_size = yuv_img.total() * yuv_img.elemSize();
        if (fwrite(yuv_img.data, 1, data_size, file) != data_size) {
            std::cerr << "写入 FFmpeg 管道失败！\n";
            break;
        }

        // 显示预览
        cv::imshow("Demo", img_bgr);
        if (cv::waitKey(1) == 27) break; // ESC 退出
    }

    cap.release();
    cv::destroyAllWindows();
    pclose(file);
    return 0;
}










