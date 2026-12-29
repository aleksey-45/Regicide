#ifndef STANDING_H
#define STANDING_H
#pragma once
std::string account_path="account/";
namespace Standing{
    std::map<std::string,bool> account_list;
    int now_user_mode; //0 Register 1 Login 2 Guest
    std::string account_list_file=account_path+"account_list.data";
    struct user_info{
        int rating,history_max;
        int Endless_record;
    };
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
        IO::file_input<int,int,int>(info.rating,info.history_max,info.Endless_record);
        IO::fin.close(); 
        return info;
    }
    void write_user_info(std::string name,user_info info){
        IO::fout.open(account_path+name+".data");
        IO::file_output<int,char,int,char,int>(info.rating,' ',info.history_max,' ',info.Endless_record);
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
            IO::user_write("Input your mode(Register/Login/Guest): ");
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
        IO::user_write("User Name: "+name+"\n");
        IO::user_write("Rating: "+std::to_string(info.rating)+"\n");
        IO::user_write("History Highest Rating: "+std::to_string(info.history_max)+"\n");
        IO::user_write("Endless Record: Killed "+std::to_string(info.Endless_record)+" Bosses\n");
    }
    void main(){
        IO::user_clear();
        output_standing();
        IO::user_write("\n");
        IO::user_write("Input user's name to show more information\n");
        IO::user_write("Input the name: ");
        std::string name;
        while(IO::user_read<std::string>(name), !account_list.count(name) || std::cin.fail()){
            IO::user_write("Invalid name.\n");
            IO::user_write("Try again: ");
            IO::user_input_clear();
        }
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
        main();
    }
}
#endif