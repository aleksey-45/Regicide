#ifndef MAIN_H
#define MAIN_H
#pragma once
#include "all_head_files.h"
#include "game_data.h"
#include "game.h"
#include "endless.h"
#include "poker.h"
#include "account.h"
using std::string;
// player: 1 2 3 4
// hand:   8 7 6 5
// joker   0 0 1 2

namespace Ending{
    extern int is_end;
    extern std::vector<Game_data::game_result> all_res;
    const std::vector<string> motto_win={"Yeeeeeeeeeee!","Subcribe RoFtaCD meow, subcribe RoFtaCD thanks meow~","Exchange bits, and celebrate together!"};
    const std::vector<string> motto_lose={"Who is your daddy?","Man! what can I say?","1111111. Is that really true, bro?"};
    void result_file_write();
    void result_file_read();
    
    std::pair<int,int> calc_rating();
    void end_game();
}

namespace Regicide{
    extern int boss_HP,boss_ATK;
    extern bool is_disbaled;
    extern Cards boss;

    void recycle_cards(int x);
    void draw_cards(int x);

    void new_boss_heap();
    void new_boss(bool o=1);

    void boss_info_read();
    void show_ability(int HP,int ATK);
    void show_boss();
    // poker suit: spade heart dianmond club

    void player_offensive(Deck x);
    void boss_offensive(std::vector<Cards> &all);
}

namespace User_version{
    void show_players();
    void show_audiences();

    void show_heap_info();
    
    void show_power_info();

    void show_suit_info();

    void show_hand(int o);


    void show_game_status();
}

void show_info(int is_player=1);

void prepare();

bool update(unsigned long long timer);

bool watching(unsigned long long timer);

void play_game();

void show_rule();

#endif
