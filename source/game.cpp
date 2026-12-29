#include "../include/game.h"//R
void system(std::string s){
    char c[s.size() + 1];
    strcpy(c,s.c_str());
    auto x=system(c);
}
std::string toupper(std::string s){
    for(char &x:s) if(isalpha(x)) x=std::toupper(x); //o
    return s;
}

void set_timeout(unsigned long long t,void (*fn)()){
    usleep(t);fn();
}

void set_interval(unsigned long long t,bool (*fn)(unsigned long long)){
    unsigned long long timer=0;
    while(1){
        if(!fn(timer)) break;
        ++timer;
        usleep(t);
    }
}

namespace IO{
    std::ifstream fin;
    std::ofstream fout;
    void set_user_write_style(int tp){
        std::cout<<(std::string("\033[")+std::to_string(tp)+'m');
    }
    
    void user_clear(){
#ifdef __linux__
        auto x=system("clear");
#else
        auto x=system("cls");
#endif
    }
    void user_input_clear(){
        std::cin.clear();//std::cin.sync();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }

    std::string pre_path;
    void set_file_IO_path(std::string s){pre_path=s;}
    void file_clear(std::string s){fout.open(s,std::ios::out | std::ios::trunc);fout.close();} //F
}

namespace Room{
    using namespace Game_data;

    bool dir_exists(std::string path){
        std::filesystem::path dir_path = path;
        return std::filesystem::exists(dir_path) && std::filesystem::is_directory(dir_path);
    }
    void clear_room(std::string room_path){
#ifdef __linux__
        system(std::string("./clear.sh ")+room_path);
#else
        system(std::string("clear.bat ")+room_path);
#endif
    }
    void create_room(std::string room_path){
        std::filesystem::create_directory(room_path);
        clear_room(room_path);
    } //RoFtaCD

    void update_room_list(int o){ // 1 for add, 0 for delete, 2 for active
        int cnt;
        std::vector<room_info> all;
        IO::fin.open(room_list_file);
        IO::file_input(cnt);
        all.resize(cnt);
        for(int i=0;i<cnt;++i) IO::file_input<int,int,std::string,int,int>(
            all[i].is_start,all[i].id,all[i].owner,all[i].play_cnt,all[i].diffi);
        IO::fin.close();
        if(o==1){ // add
            bool fl=0;
            for(auto &it:all) if(it.id==room_ID){it=room_info(room_ID,ID[0],player_cnt,difficulty),fl=1;break;}
            if(!fl){
                all.push_back(room_info(room_ID,ID[0],player_cnt,difficulty));
                sort(all.begin(),all.end());
            }
        }else if(o==0){ // delete
            for(auto it=all.begin();it!=all.end();++it){
                if((*it).id==room_ID){all.erase(it);break;}
            }
        }else if(o==2){ // active
            for(auto &it:all) if(it.id==room_ID){it.is_start=1;break;}
        }
        IO::fout.open(room_list_file);
        IO::file_output<int,char>(all.size(),'\n');
        for(auto it:all){
            IO::file_output<int,char,int,char,std::string,int,char,int>(it.is_start,' ',it.id,' ',it.owner+" ",it.play_cnt,' ',it.diffi);
            IO::file_output('\n');
        }
        IO::fout.close();
    }

    void show_room_list(){
        int cnt;
        std::vector<room_info> all;
        IO::fin.open(room_list_file);
        IO::file_input(cnt);
        all.resize(cnt);
        for(int i=0;i<cnt;++i) IO::file_input<int,int,std::string,int,int>(
            all[i].is_start,all[i].id,all[i].owner,all[i].play_cnt,all[i].diffi);
        IO::fin.close();
        for(auto it:all){
            IO::set_user_write_style(1);
            IO::set_user_write_style(it.is_start ? 31 : 36);
            IO::user_write<std::string,int>("ROOM",it.id);
            IO::set_user_write_style();
            IO::set_user_write_style(it.is_start ? 31 : 36);
            IO::user_write('(');
            IO::user_write<std::string,int,std::string>(it.owner+",",it.play_cnt,
            std::string(",")+Game_data::difficulty_name[it.diffi]+")  ");
            IO::set_user_write_style();
        }
        IO::user_write('\n');
    }

    int get_user_room_input(){
        IO::user_clear();
        show_room_list();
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

    int get_user_cnt_input(){
        int cnt;
        IO::user_write("Inuput the number of players (1~4) : ");
        while(IO::user_read<int>(cnt),
        cnt<1 || cnt>4 || std::cin.fail()){
            IO::user_write("Please try again.\n");
            IO::user_write("Inuput the number of players (1~4) : ");
            IO::user_input_clear();
        }
        IO::user_input_clear();
        return cnt;
    }
    
    int get_user_difficulty_input(){
        std::string diffi;
        int diffi_num;
        auto chk = [&](std::string d)->int {
            d=toupper(d);
            if(d=="BEAR") return 0;
            if(d=="KID") return 1;
            if(d=="TEEN") return 2;
            if(d=="MAN") return 3;
            if(d=="GUYS") return 4;
            if(d=="SKY") return 5;
            return -1;
        };

        IO::user_write("\033[36m\033[1mBEAR\033[0m : Maximum cards in hand +1; BOSS HP -4, BOSS ATK -2\n");
        IO::user_write("\033[36m\033[1mKID\033[0m  : Maximum cards in hand +1; BOSS HP -2, BOSS ATK -1\n");
        IO::user_write("\033[36m\033[1mTEEN\033[0m : Maximum cards in hand +1\n");
        IO::user_write("\033[36m\033[1mMAN\033[0m  : Nothing Special, what can I say!\n");
        IO::user_write("\033[36m\033[1mGUYS\033[0m : BOSS HP +4, BOSS ATK +1\n");
        IO::user_write("\033[36m\033[1mSKY\033[0m  : BOSS HP +4, BOSS ATK +2; cannot use RETRY; BOSS will be removed if they do not surrender\n");
        IO::user_write('\n');
        IO::user_write("Inuput the \033[36m\033[1mdifficulty\033[0m of the game: ");
        while(IO::user_read(diffi),
        (diffi_num=chk(diffi))==-1 || std::cin.fail()){
            IO::user_write("Please try again.\n");
            IO::user_write("Inuput the \033[36m\033[1mdifficulty\033[0m of the game: ");
            IO::user_input_clear();
        }
        IO::user_input_clear();
        return diffi_num;
    }

    int get_user_game_mode_input(){
        int mode;
        IO::user_write("\033[36m\033[1m0 for Classic mode\033[0m and \033[35m\033[1m1 for Endless mode\033[0m\n");
        IO::user_write("Inuput the game mode: ");
        while(IO::user_read<int>(mode),
        mode<0 || mode>1 || std::cin.fail()){
            IO::user_write("Please try again.\n");
            IO::user_write("Inuput the game mode: ");
            IO::user_input_clear();
        }
        IO::user_input_clear();
        return mode;
    }

    void read_ID_file(std::string room_path,std::vector<std::string> &players){
        int cnt;
        players.clear();
        IO::fin.open(IO::pre_path+player_ID_file,std::ios::in);
        IO::file_input(cnt);
        if(cnt!=0){
            players.resize(cnt);
            for(int i=0;i<cnt;++i) IO::file_input(players[i]); //a
        }
        IO::fin.close();
    }

    void write_ID_file(std::string room_path,const std::vector<std::string> &players){
        if(players.empty()) return; //C
        IO::fout.open(IO::pre_path+player_ID_file,std::ios::out);
        IO::file_output<int,char>(players.size(),'\n');
        for(std::string x:players){
            IO::file_output(x+'\n');
        }
        IO::fout.close();
    }

    void get_users_ID(std::string &name){
        IO::user_write("Input your player ID: ");
        IO::user_read(name);
        IO::user_input_clear();
    }

    std::pair<std::vector<std::string>,std::string> update_users_ID(std::string room_path,std::string name){
        std::vector<std::string> players;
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