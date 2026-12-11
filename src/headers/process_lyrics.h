#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include<vector>
#include<thread>
#include<chrono>
#include<cstdlib>
#include<sdbus-c++/sdbus-c++.h>

struct lyricline{
    long long time;
    std::string line;
};

void LyricsExtracter(std::vector<lyricline> & database);
void LyricsPrinter(std::vector<lyricline> & database);