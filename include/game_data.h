#ifndef GAME_DATA_H
#define GAME_DATA_H
#pragma once
#include "all_head_files.h"
namespace Game_data{
    const int buffer_time = 5e4; // mu'sec
    const std::string room_list_file = "room_list.data";
    const std::string player_files[4] = {"regicide_0.data","regicide_1.data","regicide_2.data","regicide_3.data"};
    const std::string show_file = "regicide_show.data";
    const std::string desktop_file = "desktop.data";
    const std::string boss_file = "boss_heap.data";
    const std::string card_file = "card_heap.data";
    const std::string discard_file = "discard_heap.data";
    const std::string player_ID_file = "playerID.data";
    const std::string game_status_file = "game_status.data";
    const std::string endless_file = "endless.data";
    const std::string tarot_file = "tarot.data";
    const std::string difficulty_name[] = {"BEAR","KID","TEEN","MAN","GUYS","SKY"};
    extern std::vector<std::string> ID;
    extern std::string room_path,playerID;
    extern int now_account_mode;
    extern int room_ID,game_round,difficulty,game_mode;
    extern int player_cnt,hand_cnt,joker_cnt;
    extern int is_surrender;
    extern int use_joker,skip_round,kill_cnt;
    extern int retry_cnt,is_retry;
    extern int type; // 0~k: player0->playerk-1, >k: audience

    extern int jack_hp,jack_atk;
    extern int queen_hp,queen_atk;
    extern int king_hp,king_atk;

    extern int rep_limit;
    extern int demonic_pact;
    extern int suit_color[5];// poker suit: spade heart dianmond club
    extern int suit_order[5];
    const std::string suit_name[5] = {"","Spade","Heart","Diamond","Club"};

    struct game_result{
        int atk,def,draw,recyc,kill[3],cap[3],dis[3];
        int calc_score();
    };
    extern game_result player_res;
    
    void game_data_init();

    class random_gen{
    public:
        explicit random_gen(unsigned int seed);
        // 生成随机数并记录调用次数
        unsigned int operator()();
        // 获取调用次数的函数
        size_t get_call_cnt() const;
        void set_call_cnt(size_t x);
        void set_seed(unsigned int);
        void set_random_file_path(std::string path);
    private:
        std::mt19937 rng; // 内部使用的随机数生成器
        size_t call_cnt; // 记录调用次数的成员变量
        std::string random_file;
    };
    extern unsigned int game_seed;
    extern random_gen rnd;

// #define TEST_GAME
#ifndef TEST_GAME
    const bool TEST_ANY_TAROT = false;
    const bool TEST_NEVER_DEATH = false;
    const bool TEST_ONE_HP = false;
    const bool TEST_ALL_CAP = false;
#else
    const bool TEST_ANY_TAROT = true;
    const bool TEST_NEVER_DEATH = true;
    const bool TEST_ONE_HP = true;
    const bool TEST_ALL_CAP = true;
#endif
}

void start();
#endif