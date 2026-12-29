#ifndef PLAYERS_H
#define PLAYERS_H
#pragma once //R
#include "all_head_files.h"

void system(std::string s){
    char c[s.size() + 1];
    strcpy(c,s.c_str());
    system(c);
}
std::string toupper(std::string s){
    for(char &x:s) if(isalpha(x)) x=std::toupper(x); //o
    return s;
}

namespace IO{
    std::ifstream fin;
    std::ofstream fout;
    template<typename T> void user_read(T &x){std::cin>>x;}
    template<typename T,typename...V> void user_read(T &x,V&...v){
        user_read(x);user_read(v...);
    }
    template<typename T> void user_write(T x){std::cout<<x<<std::flush;}
    template<typename T,typename...V> void user_write(T x,V...v){
        user_write(x);user_write(v...);
    }
    void set_user_write_style(int tp=0){
        std::cout<<(std::string("\033[")+std::to_string(tp)+'m');
    }
    void user_clear(){assert(!system("clear"));}
    void user_input_clear(){
        std::cin.clear();
        //std::cin.sync();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }

    template<typename T> void file_input(T &x){fin>>x;}
    template<typename T,typename...V> void file_input(T &x,V&...v){
        file_input(x);file_input(v...);
    }
    template<typename...V> void file_read(std::string file_name,V &...v){
        fin.open(file_name,std::ios::in);
        file_input(v...);
        fin.close();
    }
    template<typename T> void file_output(T x){fout<<x<<std::flush;}
    template<typename T,typename...V> void file_output(T x,V...v){
        file_output(x);file_output(v...);
    }
    template<typename...V> void file_write(std::string file_name,V ...v,bool o=0){
        fout.open(file_name,o ? std::ios::app : std::ios::out);
        file_output(v...);
        fout.close();
    }
    void file_clear(std::string s){fout.open(s,std::ios::out | std::ios::trunc);fout.close();} //F
}

namespace Room{
    const int ROOM_LIMIT=128;
    bool dir_exists(std::string path){
        std::filesystem::path dir_path = path;
        return std::filesystem::exists(dir_path) && std::filesystem::is_directory(dir_path);
    }
    void create_room(std::string room_path){
        std::filesystem::create_directory(room_path);
        system(std::string("./clear.sh ")+room_path);
    } //RoFtaCD

    int get_user_room_input(){
        IO::user_clear();
        IO::user_write("Input your room ID: ");
        int x=-1;
        while(IO::user_read<int>(x),
        x<1 || x>ROOM_LIMIT || std::cin.fail()){
            IO::user_write("Invalid room ID.\n");
            IO::user_write("Input your room ID: ");
            IO::user_input_clear();
        }
        IO::user_clear();
        IO::user_write("Connected.\n"); //t
        return x;
    }

    void read_ID_file(std::string room_path,std::vector<std::string> &players){
        int cnt;
        players.clear();
        IO::fin.open(room_path+"playerID.data",std::ios::in);
        IO::file_input(cnt);
        if(cnt!=0){
            players.resize(cnt);
            for(int i=0;i<cnt;++i) IO::file_input(players[i]); //a
        }
        IO::fin.close();
    }

    void write_ID_file(std::string room_path,const std::vector<std::string> &players){
        if(players.empty()) return; //C
        IO::fout.open(room_path+"playerID.data",std::ios::out);
        IO::file_output<int,char>(players.size(),'\n');
        for(std::string x:players){
            IO::file_output(x+'\n');
        }
        IO::fout.close();
    }

    std::pair<std::vector<std::string>,std::string> get_users_ID(std::string room_path){
        std::vector<std::string> players;
        std::string name;
        IO::user_write("Input your player ID: ");
        IO::user_read(name);
        IO::user_input_clear();
        read_ID_file(room_path,players);
        bool o=1;
        if(!players.empty()) for(std::string s:players) if(s==name) o=0;
        if(o) players.push_back(name);
        IO::user_clear();
        write_ID_file(room_path,players);
        return {players,name};
    }
//D
}
#endif