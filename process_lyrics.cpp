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

void LyricsExtracter(std::vector<lyricline> & database){
    FILE* pipe = popen("kakasi -i utf8 -Ha -Ka -Ja < ~/waybar_lyrics/lyrics/bibbidiba.lrc ","r");
    std::string line;
    char buffer[256];

    while(fgets(buffer,sizeof(buffer),pipe)){

        line = buffer;
        if(!line.empty() && line.back() == '\n'){
            line.pop_back();
        }
        lyricline l;
        long long time = 0;
        time = time + (line[8] - '0')*10 + (line[7] - '0')*100 + (line[5] - '0')*1000 + (line[4] - '0')*10000 + (line[2] - '0')*60000 + (line[1] - '0')*600000;
        l.time = time;
        l.line = line.substr(10);
        database.push_back(l);
    } 
}
void dbusListener(){

}
void LyricsPrinter(std::vector<lyricline> & database){

    int current_time = 0;
    int previous_time = 0;
    int time_delay = abs(current_time - previous_time);
    for(auto& current : database)
    {   
        current_time = current.time;
        time_delay = abs(current_time - previous_time);
        std::this_thread::sleep_for(std::chrono::milliseconds(time_delay));
        std::cout << "{\"text\": \"" << current.line << "\"}" << std::endl;
        previous_time = current_time;

        
    }
}


int main()
{
    
    // std::fstream lyrics("lyrics/hikarunara.lrc", std::ios::in);
    std::vector<lyricline> database;
    
    LyricsExtracter(database);
    std::thread printer(LyricsPrinter,std::ref(database));
    std::thread listener(dbusListener);
    

    printer.join();
    listener.join();
    return 0;
}
