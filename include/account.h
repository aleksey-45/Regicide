#ifndef ACCOUNT_H
#define ACCOUNT_H
#pragma once
#include "all_head_files.h"
#include "game_data.h"
#include "endless.h"
const std::string account_path="account/";
struct Achievement_info{
    int Tarot_achievement[Tarot::tarot_size][3];
    int continue_achievement[5];
};
struct user_info{
    int rating,history_max;
    int Endless_record,Endless_score;
    int Tarot_choose[Tarot::tarot_size];
    Achievement_info achievement; 
};
namespace Achievement{
    const int Tarot_achievement_limit[22][3]={
        {10,20,50}, 
        {10,20,50},
        {10,20,50},
        {10,20,50},
        {10,20,50},

        {5,10,20},
        {5,10,20},
        {10,20,50},
        {10,20,50},
        {10,20,50},
        
        {10,20,50},
        {10,20,50},
        {10,20,50},
        {10,20,50},
        {10,20,50},
        
        {5,10,20},
        {10,20,50},
        {10,20,50},
        {10,20,50},
        {10,20,50},

        {10,20,50},
        {10,20,50}
    };
    const std::string Tarot_achievement_describe[22][3]={
        {{"唐！"},{"唐氏"},{"奶龙"}}, //0
        {{"654俱乐部"},{"德州扑克"},{"同花顺"}}, //1
        {{"阿尔忒弥斯"},{"雅典娜"},{"赫拉"}}, //2
        {{"玛丽"},{"伊丽莎白"},{"维多利亚"}}, //3
        {{"正统"},{"正德"},{"永乐"}}, //4
        {{"天王"},{"Luce"},{"洪二哥"}}, //5
        {{"丘比特"},{"阿佛洛狄忒"},{"厄洛斯"}}, //6
        {{"仵沉蛋"},{"祖传方案"},{"灵车漂移"}}, //7
        {{"菠菜盒子"},{"原子弹！"},{"我的原子弹回来了！"}}, //8
        {{"草履虫"},{"完熟芒果"},{"吉他英雄"}}, //9
        {{"HE"},{"WAW"},{"ALEPH"}}, //10
        {{"斗转星移"},{"泥牛入海"},{"独脚大盗"}}, //11
        {{"圣安德烈"},{"圣彼得"},{"天兄"}}, //12
        {{"阿努比斯"},{"哈迪斯"},{"地藏"}}, //13
        {{"怡情"},{"伤身"},{"灰飞烟灭"}}, //14
        {{"何蒙库鲁兹"},{"海伦"},{"梅菲斯特"}},  //15
        {{"铁甲战士"},{"静默猎手"},{"故障机器人"}}, //16
        {{"Celestial (Ayiah)"},{"We're astral (Ayiou)"},{"I'm reborn (Le rheaiah)"}}, //17
        {{"海底捞月"},{"风花雪月"},{"花天月地"}}, //18
        {{"金日成"},{"金正日"},{"金正恩"}}, //19
        {{"阿拉伯人杀手"},{"太阳枪手"},{"局外人"}}, //20
        {{"Wryyyyyyyyyy"},{"High!"},{"木大"}} //21
    };
    const std::string continue_name[5]={"","Citywalk","多快好省","大吃饱","泛滥成灾"};
    bool update_achievement(std::string now);
    void show_achievement(user_info info);
}
namespace Account{
    extern std::map<std::string,bool> account_list;
    extern int now_user_mode; //0 Register 1 Login 2 Guest
    extern std::string account_list_file;;
    void read_account_list();
    void write_account_list();
    user_info read_user_info(std::string name);
    void write_user_info(std::string name,user_info info);
    void output_standing();
    int get_user_mode();
    bool update_account_rating(std::string now,int d_rating);
    bool update_endless_record(std::string now,int kill_cnt);
    bool update_endless_score(std::string now,int score);
    bool update_Tarot_choose(std::string now,int index);
    bool register_account(std::string now);
    bool login_account(std::string now);
    void show_info(std::string name);
    void main();
}
#endif