#include <iostream>
#include <vector>
#include <chrono>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <windows.h>
#include <future>
#include <thread>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#endif

long long processTile(const cv::Mat& tile) {
  cv::Mat blurred;
  cv::GaussianBlur(tile, blurred, cv::Size(61, 61), 0);
  long long darkCount = 0;
  for (int r = 0; r < blurred.rows; ++r) {
    const uchar* rowPtr = blurred.ptr<uchar>(r);
    for (int c = 0; c < blurred.cols; ++c) {
      if (rowPtr[c] < 128) ++darkCount;
    }
  }
  return darkCount;
}
int main(){
  #ifdef _WIN32
  SetConsoleOutputCP(65001);
  #endif
  cv::setNumThreads(1);// 关掉 OpenCV 内部多线程，测纯单线程基准

  cv::Mat src(4000,4000,CV_8UC1);
  cv::randu(src,0,255);

  const int numTiles=16;
  int tileH=src.rows/numTiles;
  
  auto t0=std::chrono::steady_clock::now();
  long long totalDark = 0;
  for(int i=0;i<numTiles;i++){
    cv::Rect roi(0,i*tileH,src.cols,tileH);
    cv::Mat tile = src(roi);
    totalDark+=processTile(tile);
  }

  auto t1=std::chrono::steady_clock::now();
  auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(t1-t0).count();
  std::cout << "[单线程] 耗时: " << ms << " ms | 暗像素总数: " << totalDark << "\n";
  
  //双线程
  cv::Mat tophalf=src(cv::Rect(0,0,src.cols,src.rows/2));
  cv::Mat bottomhalf=src(cv::Rect(0,src.rows/2,src.cols,src.rows/2));
  auto t2=std::chrono::steady_clock::now();

  //异步去执行程序 这个helper相当于是一个凭证
  auto helper=std::async(std::launch::async,processTile,bottomhalf);

  //主线程执行上半张图片
  long long topDark = processTile(tophalf);

  //副线程取执行下半张图片
  long long bottomDark=helper.get();

  auto t3=std::chrono::steady_clock::now();

  auto msMT=std::chrono::duration_cast<std::chrono::milliseconds>(t3-t2).count();
  std::cout << "[双线程] 耗时: " << msMT << " ms | 暗像素总数: " << (topDark + bottomDark) << "\n";

  //多线程
  auto t4=std::chrono::steady_clock::now();
  std::vector<std::future<long long>> helpers;
  for(int i=0;i<numTiles;i++){
    cv::Rect roi(0, i * tileH, src.cols, tileH);
    cv::Mat tile = src(roi); // 和单线程一模一样的 16 块切法！
    helpers.push_back(std::async(std::launch::async,processTile,tile));
  }

  long long totalDark16=0;
  for(auto&h:helpers){
    totalDark16+=h.get();
  }
  auto t5=std::chrono::steady_clock::now();
  auto ms16 = std::chrono::duration_cast<std::chrono::milliseconds>(t5 - t4).count();
  std::cout << "[16路并发] 耗时: " << ms16 << " ms | 暗像素总数: " << totalDark16
          << " | 加速比: " << (static_cast<double>(ms) / ms16) << "x\n";
  return 0;
}