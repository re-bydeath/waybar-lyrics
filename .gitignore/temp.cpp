#include<iostream>
#include<cstdlib>
#include<fstream>
#include<thread>
#include<chrono>

int counter = 0;

void func(){
    std::cout << "begin" << std::endl;
    for(int i = 0; i < 500; i++){
        counter++;
    }
}


int main(){
    std::cout << "main start" << std::endl;
    std::thread T1(func);
    std::thread T2(func);
    T1.join();
    T2.join();
    std::cout << "main end and count : "<< counter << std::endl;
    return 0;
}