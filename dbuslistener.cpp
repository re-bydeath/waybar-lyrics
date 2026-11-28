#include<iostream>
#include<thread>
#include<sdbus-c++/sdbus-c++.h>
#include<chrono>
#include<unistd.h>


void printer(const std::string & str, const std::map<std::string,sdbus::Variant>& mp, const std::vector<std::string> &invalid ){
    std::cout << "signal received " << std::endl;
    std::cout << "from -> " << str << std::endl;

    for(auto it = mp.begin(); it != mp.end(); it++){
        std::cout << it->first << " : " << it->second.dumpToString() << std::endl;
    }

    if(invalid.empty()){
        for(auto it : invalid){
            std::cout << it << " ";
        }
    }

}

int main(){

    
    auto connection = sdbus::createSessionBusConnection();
    sdbus::ServiceName Destination("org.mpris.MediaPlayer2.ytm_player");   

    sdbus::ObjectPath obj_path("/org/mpris/MediaPlayer2");

    auto Proxy = sdbus::createProxy(*connection, std::move(Destination) , std::move(obj_path));

    sdbus::InterfaceName Interface("org.freedesktop.DBus.Properties");
    sdbus::SignalName signal("PropertiesChanged");

    Proxy -> uponSignal(signal).onInterface(Interface).call([](
            const std::string & str,
            const std::map<std::string,sdbus::Variant>&mp,
            const std::vector<std::string> &invalid
        )
        {
            printer(str,mp,invalid);
        }
    );
    

    connection->enterEventLoop();

    return 0;
}
