#ifndef POKER_H
#define POKER_H
#pragma once
#include "all_head_files.h"
#include "game_data.h"
#include "game.h"
//           0    1   2   3    4    5     6     7
enum DeckID{NONE,ONE,TWO,THR,FOUR,ONEPA,JOKER,WRONG};
struct Cards{
    int num,col;
    bool operator<(const Cards &A)const;
    bool operator == (const Cards &A)const;
};//Matutino
int calc_cards_sum(const std::vector<Cards> &vec);
struct Deck{ // players play this set of cards in a round
    std::vector<Cards> vc;
    DeckID id;
    int sum();
    bool has_suit(int c);
    bool has_num(int c);
    int count_suit(int c);
    int count_num(int c);
};
namespace Poker{
    int cmp(int x,int y);
    bool operator<(const Deck &A,const Deck &B);
    Deck to_deck(std::vector<Cards> &A);
    bool is_subset(const std::vector<Cards> &A,const std::vector<Cards> &B);
    std::vector<Cards> card_split(std::vector<Cards> &A,int cnt);
    void remove_cards(std::vector<Cards> &all,const std::vector<Cards> &rm);

    void shuffle_machine(std::vector<Cards> &res,int has_number=1,int has_head=1,int joker_cnt=2);
}

namespace PokerIO{
    using namespace Game_data;
    using namespace Poker;
    using std::string;
    void poker_file_read(string path,std::vector<Cards> &vec);
    void poker_file_write(string path,const std::vector<Cards> &vec);
    void poker_file_increase(string path,const Cards &x,bool o);
    int get_poker_size(string path);
    const std::vector<string> card_table = {"","A","2","3","4","5","6","7","8","9","10","J","Q","K","joker","JOKER"};
    const string number_name[] = {"","Ace","2","3","4","5","6","7","8","9","10","Jack","Queen","King","joker","JOKER"};
    void poker_user_write(const std::vector<Cards> &vec);

    void retry();

    int check_suit(char c);
    int check_input(string s,std::vector<Cards> &res);
    void poker_user_read(std::vector<Cards> &vec);
}
#endif