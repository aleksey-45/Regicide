#ifndef ENDLESS_H
#define ENDLESS_H
#pragma once
#include "all_head_files.h"
#include "game_data.h"
#include "game.h"
struct joint_set{
    std::vector<int> fa;
    joint_set(){}
    joint_set(int x){fa.resize(x);for(int i=0;i<x;++i) fa[i]=i;}
    void reset(int x=0){
        fa.resize(x);for(int i=0;i<x;++i) fa[i]=i;
    }
    int find(int x){return fa[x]==x ? x : fa[x]=find(fa[x]);}
    void merge(int x,int y){
        fa[find(y)]=find(x);
    }
};

namespace Endless{
    extern joint_set love;
    extern int all_HP_add,all_ATK_add,all_hand_add,all_res_add;
    extern int suit_ATK_add[5],suit_HP_add[5],suit_res_add[5];
    extern int ATK_add[3],HP_add[3],res_add[14],tarot_choose_size;
    extern int is_judge;
    void write_endless_data();
    void read_endless_data();
}

namespace Tarot{
    using namespace Endless;
    const int tarot_size = 22;
    const std::string tarot_name[] = {"The Fool","The Magician","The High Priestess","The Empress","The Emperor","The Hierophant",
    "The Lovers","The Chariot","Strength","The Hermit","The Wheel of Fortune","Justice","The Hanged Man","Death","Temperance",
    "The Devil","The Tower","The Star","The Moon","The Sun","Judgement","The World"};
    const std::string Roman_number[] = {"0","I","II","III","IV","V","VI","VII","VIII","IX","X","XI","XII","XIII","XIV","XV","XVI","XVII","XVIII","XIX","XX","XXI"};

    std::string tarot_description(int x,int lv);
    extern int tarot_cnt[tarot_size],all_tarot_cnt;
    void show_all_tarot_info();
    
    void apply_tarot(int x);

    void read_tarot_file();
    void write_tarot_file();
    void choose_tarot(int sz);
}
#endif