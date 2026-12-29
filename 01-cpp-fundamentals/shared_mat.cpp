#include <iostream>
#include <memory>
#include <vector>
#include <cstddef>
#ifdef _WIN32
#include <windows.h>
#endif
class SharedImage{
  private:
    int width_;
    int height_;
    std::shared_ptr<std::vector<unsigned char>> data_;
  public:
    SharedImage(int w,int h){
      width_=w;
      height_=h;
      data_=std::make_shared<std::vector<unsigned char>>(static_cast<std::size_t>(w)*h,0);
    }
    ~SharedImage(){
      
    }

    //返回连接数目
    long refCount() const{
      return data_.use_count();
    }

    //返回首地址
    const void* addr() const{
      return static_cast<const void*>(data_->data());
    }

    //修改第idx个元素
    void setPixel(int idx,unsigned char val){
      (*data_)[idx]=val;
    }

    //读取第idx个元素
    int getPixel(int idx){
      return (*data_)[idx];
    }

    //深拷贝
    SharedImage clone() const{
      SharedImage copy(width_,height_);
      *copy.data_=*data_;
      return copy;
    }

};
int main(){
  #ifdef _WIN32
  SetConsoleOutputCP(65001); // 强制控制台按 UTF-8 输出
  #endif
  // 1. 原图 m1（引用计数应为 1）
  SharedImage m1(100, 100);
  std::cout << "[初始] m1 ref=" << m1.refCount() << ", addr=" << m1.addr() << "\n";

  // 2. 浅拷贝（类似 cv::Mat b = a; 计数变 2、地址相同、改 m2 会联动改掉 m1！）
  SharedImage m2 = m1;
  m2.setPixel(0, 255);
  std::cout << "[浅拷贝] m1 ref=" << m1.refCount() << ", m1 addr=" << m1.addr()
            << ", m2 addr=" << m2.addr() << ", m1[0]=" << m1.getPixel(0) << "\n";

  // 3. 深拷贝 clone()（计数独立为 1、地址全新、改 m3 绝不干扰 m1！）
  SharedImage m3 = m1.clone();
  m3.setPixel(0, 66);
  std::cout << "[深拷贝] m3 ref=" << m3.refCount() << ", m3 addr=" << m3.addr()
            << ", m3[0]=" << m3.getPixel(0) << ", m1[0]=" << m1.getPixel(0) << "\n";
  return 0;
}
