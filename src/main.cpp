#include<src/headers/dbuslistener.h>
#include<src/headers/process_lyrics.h>

int main(){
    connection();
    std::vector<lyricline> database;
    LyricsExtracter(database);
    LyricsPrinter(database);
}