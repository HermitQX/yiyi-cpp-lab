#include <iostream>
#include <utility>
#include <memory>
#ifdef _WIN32
#include <windows.h>
#endif
class MiniImage{
  private:
    int width_;
    int height_;
    std::unique_ptr<unsigned char[]> data_;
  public:
    MiniImage(int w,int h){
      width_=w;
      height_=h;
      data_=std::make_unique<unsigned char[]>(static_cast<std::size_t>(w)*h);
    }
    ~MiniImage(){
        if(!data_){
          std::cout<<"[析构] 空壳对象(所有权已移交), 无需释放"<<"\n";
        }else{
          std::cout << "[析构] 自动释放内存, addr = "<< static_cast<const void*>(data_.get()) << "\n";
        }
        
    }
    MiniImage(MiniImage&&) noexcept = default;//方向移动构造

    //获取地址罢了
    const void* addr() const{
      return static_cast<const void*>(data_.get());
    }
};
int main(){
  #ifdef _WIN32
  SetConsoleOutputCP(65001); // 强制控制台按 UTF-8 输出
  #endif
  MiniImage img1(1000,1000);
  std::cout<< "移动前: img1 addr = "<<img1.addr()<<"\n";

  MiniImage img2=std::move(img1);
  std::cout << "移动后: img1 addr = " << img1.addr() << "\n";
  std::cout << "移动后: img2 addr = " << img2.addr() << "\n";
  return 0;
}
