#include<iostream>
#include<cstdlib>
#include<fstream>
#include<thread>
#include<chrono>


bool condition = false; 
void thread1(){
    
}
int main(){

    while(true){
        std::cout << "main threaad" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    return 0;
}