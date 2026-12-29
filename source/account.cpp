#include "../include/account.h"
#include "../include/game.h"
#include "../include/poker.h"
namespace Achievement{
    using namespace Account;
    void output_Tarot_achievement(int i,int j){
        IO::user_write("\033[36m\033[1m["+Tarot_achievement_describe[i][j]+"]\033[0m");
        IO::user_write((std::string)": Choosing"+" \033[35m"+Tarot::tarot_name[i]+"\033[0m "+
            std::to_string(Tarot_achievement_limit[i][j])+" times.");
        IO::user_write("\n");
    }
    void output_continue_achievement(int x){
        IO::user_write("\033[36m\033[1m["+continue_name[x]+"]\033[0m");
        IO::user_write(": ");
        IO::set_user_write_style(Game_data::suit_color[x]);
        IO::set_user_write_style(1);
        IO::user_write(Game_data::suit_name[x]+" Bosses ");
        IO::set_user_write_style();
        IO::user_write("appear at least 4 times continuely.");
        IO::user_write("\n");
    }
    bool update_achievement(std::string now){
        std::vector<std::pair<int,int>> new_Tarot_achievement;
        std::vector<int> new_continue_achievement;
        read_account_list();
        if (!account_list.count(now)) return 0; // 0 means the account doest not exit.
        user_info info=read_user_info(now);
        for(int i=0;i<Tarot::tarot_size;i++){
            for(int j=0;j<3;j++)if (info.Tarot_choose[i]>=Tarot_achievement_limit[i][j]){
                if(info.achievement.Tarot_achievement[i][j]==0){
                    info.achievement.Tarot_achievement[i][j]=1;
                    new_Tarot_achievement.push_back({i,j});
                } 
            }
        }
        std::vector<Cards> vec;  
        PokerIO::poker_file_read(Game_data::show_file,vec);
        for(int i=1;i<=4;i++)if (!info.achievement.continue_achievement[i]){
            for(int j=0;j+3<vec.size();j++){
                if (vec[j].col==i && vec[j+1].col==i && vec[j+2].col==i && vec[j+3].col==i){
                    info.achievement.continue_achievement[i]=1;
                    new_continue_achievement.push_back(i); break;
                }
            }
        }
        write_user_info(now,info);
        if(!new_Tarot_achievement.empty()||!new_continue_achievement.empty()){
            IO::user_write("\nNew Achievement!\n");
            for(auto [i,j]:new_Tarot_achievement) output_Tarot_achievement(i,j);
            for(int x:new_continue_achievement) output_continue_achievement(x);
        }
        return 1;
    }
    void show_achievement(user_info info){
        IO::user_write("\033[1mAchievement:\033[0m \n");
        for(int i=0;i<Tarot::tarot_size;i++){
            for(int j=0;j<3;j++) if (info.achievement.Tarot_achievement[i][j])
                output_Tarot_achievement(i,j);
        }
        for(int i=1;i<=4;i++)if (info.achievement.continue_achievement[i]) output_continue_achievement(i);
    }
}
namespace Account{
    std::map<std::string,bool> account_list;
    int now_user_mode; //0 Register 1 Login 2 Guest
    std::string account_list_file=account_path+"account_list.data";
    void read_account_list(){
        IO::fin.open(account_list_file);
        account_list.clear(); 
        int CNT; IO::file_input(CNT);
        for(int i=0;i<CNT;i++){
            std::string account_name;
            IO::file_input(account_name);
            account_list[account_name]=1;    
        }
        IO::fin.close();
    }
    void write_account_list(){
        IO::fout.open(account_list_file);
        IO::file_output<int,char>((int)account_list.size(),'\n');
        for(auto [account_name,is]:account_list) IO::file_output<std::string>(account_name+"\n");
        IO::fout.close();
    }
    user_info read_user_info(std::string name){
        user_info info;
        IO::fin.open(account_path+name+".data");
        IO::file_input<int,int,int>(info.rating,info.history_max,info.Endless_record,info.Endless_score);
        for(int i=0;i<Tarot::tarot_size;i++)IO::file_input(info.Tarot_choose[i]);  
        for(int i=0;i<Tarot::tarot_size;i++){
            for(int j=0;j<3;j++) IO::file_input(info.achievement.Tarot_achievement[i][j]);  
        }
        for(int i=1;i<=4;i++) IO::file_input(info.achievement.continue_achievement[i]);
        IO::fin.close();
        return info;
    }
    void write_user_info(std::string name,user_info info){
        IO::fout.open(account_path+name+".data");
        IO::file_output<int,char,int,char,int,char,int,char>(info.rating,' ',info.history_max,' ',info.Endless_record,' ',info.Endless_score,'\n');
        for(int i=0;i<Tarot::tarot_size;i++)IO::file_output<int,char>(info.Tarot_choose[i],' ');    
        IO::file_output('\n');
        for(int i=0;i<Tarot::tarot_size;i++){
            for(int j=0;j<3;j++) IO::file_output<int,char>(info.achievement.Tarot_achievement[i][j],' ');    
            IO::file_output('\n');
        }
        for(int i=1;i<=4;i++) IO::file_output<int,char>(info.achievement.continue_achievement[i],' ');
        IO::fout.close();
    }
    void output_standing(){
        IO::user_write("\n----------------Standing----------------\n");
        IO::user_write("rank           user name          rating\n");
        std::vector<std::pair<int,std::string>> vec;
        read_account_list();
        for(auto [name,is]:account_list){
            int rating=-114514;
            user_info info=read_user_info(name);
            vec.push_back({info.rating,name});
        }
        std::sort(vec.begin(),vec.end(),std::greater<std::pair<int,std::string>>()); 
        int now_rank=0;
        for (auto [rating,name]:vec){
            now_rank++;
            auto number_size=[&](int x)->int {
                int res=0; while (x) res++,x/=10;
                return res;  
            };
            IO::user_write(now_rank);
            for(int _=4-number_size(now_rank);_--;) IO::user_write(" ");
            int L=(30-name.size())/2,R=30-name.size()-L;
            while (L--) IO::user_write(" ");
            IO::user_write(name);
            while (R--) IO::user_write(" ");
            IO::user_write<int,char>(rating,'\n');
        }
    }
    int get_user_mode(){
        std::string mode;
        auto chk=[&]()->int {
            if (toupper(mode)=="REGISTER" || toupper(mode)=="R") return 0;
            if (toupper(mode)=="LOGIN" || toupper(mode)=="L") return 1;
            if (toupper(mode)=="GUEST" || toupper(mode)=="G") return 2;
            return -1;
        };
        IO::user_write("Input your mode Register(R)/Login(L)/Guest(G): ");
        while(IO::user_read<std::string>(mode), (now_user_mode=chk())==-1 || std::cin.fail()){
            IO::user_write("Invalid input.\n");
            IO::user_write("Input your mode Register(R)/Login(L)/Guest(G): ");
            IO::user_input_clear();
        }
        return now_user_mode;
    }
    bool update_account_rating(std::string now,int d_rating){
        read_account_list();
        if (!account_list.count(now)) return 0; // 0 means the account doest not exit.
        user_info info=read_user_info(now);
        info.rating+=d_rating;
        info.history_max=std::max(info.history_max,info.rating);
        write_user_info(now,info);
        return 1;
    }
    bool update_endless_record(std::string now,int kill_cnt){
        read_account_list();
        if (!account_list.count(now)) return 0; // 0 means the account doest not exit.
        user_info info=read_user_info(now);
        info.Endless_record=std::max(info.Endless_record,kill_cnt);
        write_user_info(now,info);
        return 1;
    }
    bool update_endless_score(std::string now,int score){
        read_account_list();
        if (!account_list.count(now)) return 0; // 0 means the account doest not exit.
        user_info info=read_user_info(now);
        info.Endless_score=std::max(info.Endless_score,score);
        write_user_info(now,info);
        return 1;
    }
    bool update_Tarot_choose(std::string now,int index){
        read_account_list();
        if (!account_list.count(now)) return 0; // 0 means the account doest not exit.
        user_info info=read_user_info(now);
        info.Tarot_choose[index]++;
        write_user_info(now,info);
        return 1;
    }
    bool register_account(std::string now){
        read_account_list();
        if (account_list.count(now)) return 0; // 0 means the account exits.
        account_list[now]=1;
        user_info info={0,0,0};
        write_user_info(now,info);
        return write_account_list(),1;
    } 
    bool login_account(std::string now){
        read_account_list();
        if (!account_list.count(now)) return 0; // 0 means the account doest not exit.
        return 1;
    }
    void show_info(std::string name){
        user_info info=read_user_info(name);
        IO::set_user_write_style(1);
        IO::user_write("User Name: "+name+"\n");
        IO::set_user_write_style();
        IO::user_write("Rating: "+std::to_string(info.rating)+"\n");
        IO::user_write("History Highest Rating: "+std::to_string(info.history_max)+"\n");
        IO::user_write("Endless Record: Killed "+std::to_string(info.Endless_record)+" Bosses\n");
        IO::user_write("Endless Highest score: "+std::to_string(info.Endless_score)+"\n\n");
        
        IO::set_user_write_style(35);
        IO::set_user_write_style(1);
        IO::user_write("Tarot choose information:\n");
        IO::set_user_write_style(0);
        for(int i=0;i<Tarot::tarot_size;i++){
            IO::set_user_write_style(35);
            IO::set_user_write_style(1);
            IO::user_write(Tarot::Roman_number[i]+". "+Tarot::tarot_name[i]+": ");
            IO::set_user_write_style(36);
            IO::user_write(std::to_string(info.Tarot_choose[i])+".\n");
            IO::set_user_write_style(0);
        }
        IO::user_write("\n");
        Achievement::show_achievement(info);
    }
    void main(){
        IO::user_clear();
        output_standing();
        IO::user_write("\n");
        IO::user_write("Input user's name to show more information or Input \033[1mback\033[0m to return\n");
        IO::user_write("Input the name: ");
        std::string name;
        while(IO::user_read<std::string>(name), !account_list.count(name) && name!="back" || std::cin.fail()){
            IO::user_write("Invalid name.\n");
            IO::user_write("Try again: ");
            IO::user_input_clear();
        }
        if (name=="back") return start();
        IO::user_clear();
        show_info(name);
        int is_return;
        IO::user_write("\n");
        IO::user_write("Input \033[1m1 \033[0mto return: ");
        while(IO::user_read<int>(is_return), is_return!=1 || std::cin.fail()){
            IO::user_write("Invalid input.\n");
            IO::user_write("Try again: ");
            IO::user_input_clear();
        }
        if (is_return==1) main();
    }
}
