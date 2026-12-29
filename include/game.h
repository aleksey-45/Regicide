#ifndef GAME_H
#define GAME_H
#pragma once //R
#include "all_head_files.h"
#include "game_data.h"
void system(std::string s);
std::string toupper(std::string s);
void set_timeout(unsigned long long t,void (*fn)());
void set_interval(unsigned long long t,bool (*fn)(unsigned long long));
template<typename T> void game_shuffle(std::vector<T> &vec,Game_data::random_gen &rng){
    for(int i=0;i<vec.size();++i){
        int p=rng()%(vec.size()-i)+i;
        std::swap(vec[p],vec[i]);
    }
}
namespace IO{
    extern std::ifstream fin;
    extern std::ofstream fout;
    template<typename T> void user_read(T &x){std::cin>>x;}
    template<typename T,typename...V> void user_read(T &x,V&...v){
        user_read(x);user_read(v...);
    }
    void set_user_write_style(int tp=0);
    template<typename T> void user_write(T x){std::cout<<x<<std::flush;}
    template<typename T,typename...V> void user_write(T x,V...v){
        user_write(x);user_write(v...);
    }
    void user_clear();
    void user_input_clear();

    extern std::string pre_path;
    void set_file_IO_path(std::string s);
    template<typename T> void file_input(T &x){fin>>x;}
    template<typename T,typename...V> void file_input(T &x,V&...v){
        file_input(x);file_input(v...);
    }
    template<typename...V> void file_read(std::string file_name,V &...v){
        fin.open(pre_path+file_name,std::ios::in);
        file_input(v...);
        fin.close();
    }
    template<typename T> void file_output(T x){fout<<x<<std::flush;}
    template<typename T,typename...V> void file_output(T x,V...v){
        file_output(x);file_output(v...);
    }
    template<typename...V> void file_write(std::string file_name,V ...v,bool o=0){
        fout.open(pre_path+file_name,o ? std::ios::app : std::ios::out);
        file_output(v...);
        fout.close();
    }
    void file_clear(std::string s); //F
}

namespace Room{
    using namespace Game_data;
    const int ROOM_LIMIT=128;
    struct room_info{
        int is_start,id,play_cnt,diffi;
        std::string owner;
        room_info(){}
        room_info(int i,std::string o,int p,int d):id(i),owner(o),play_cnt(p),diffi(d){is_start=0;}
        bool operator <(const room_info &o)const{
            return id<o.id;
        }
    };
    bool dir_exists(std::string path);
    void clear_room(std::string room_path);
    void create_room(std::string room_path); //RoFtaCD
    void update_room_list(int o);
    void show_room_list();

    int get_user_room_input();

    int get_user_cnt_input();
    
    int get_user_difficulty_input();

    int get_user_game_mode_input();

    void read_ID_file(std::string room_path,std::vector<std::string> &players);

    void write_ID_file(std::string room_path,const std::vector<std::string> &players);

    void get_users_ID(std::string &name);

    std::pair<std::vector<std::string>,std::string> update_users_ID(std::string room_path,std::string name);
//D
}
#endif