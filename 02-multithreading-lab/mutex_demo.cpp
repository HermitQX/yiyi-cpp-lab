#include <iostream>
#include <vector>
#include <mutex>
#include <thread>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

int main(){
  #ifdef _WIN32
  SetConsoleOutputCP(65001);
  #endif
  volatile int unsafeCount = 0; // 禁止编译器偷懒折叠循环，强制老老实实每次读写内存！
  
  //不加锁
  std::vector<std::thread> t1;
  for(int i=0;i<4;i++){
    t1.emplace_back([&](){//
      for(int k=0;k<1000000;k++){
        ++unsafeCount;
      }
    });
  }
  for(auto& t:t1){
    t.join();//join等他忙完后收回权限
  }
  std::cout << "[不加锁] 预期 400000, 实际 = " << unsafeCount << "\n";

  //加锁
  int safeCount=0;
  std::mutex mutex;
  std::vector<std::thread> t2;
  for(int j=0;j<4;j++){
    t2.emplace_back([&](){
      int local=0;
      for(int i=0;i<1000000;i++)++local;
      std::lock_guard<std::mutex> lock(mutex);
      safeCount+=local;
    });
  }
  for(auto& t:t2)t.join();
  std::cout << "[加锁后] 预期 4000000, 实际 = " << safeCount << "\n";
}