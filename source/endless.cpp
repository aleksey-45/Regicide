#include "../include/endless.h"
#include "../include/account.h"
namespace Endless{
    using namespace Game_data;
    joint_set love(5);
    int all_HP_add,all_ATK_add,all_hand_add,all_res_add;
    int suit_ATK_add[5],suit_HP_add[5],suit_res_add[5];
    int ATK_add[3],HP_add[3],res_add[14],tarot_choose_size=3;
    int is_judge=1;

    void write_endless_data(){
        IO::fout.open(room_path+endless_file);
        IO::file_output<int,char>(all_HP_add,'\n');
        IO::file_output<int,char>(all_ATK_add,'\n');
        IO::file_output<int,char>(all_hand_add,'\n');
        IO::file_output<int,char>(all_res_add,'\n');
        IO::file_output('\n');
        for(int i=0;i<3;i++) IO::file_output<int,char>(HP_add[i],' ');
        IO::file_output('\n');
        for(int i=0;i<3;i++) IO::file_output<int,char>(ATK_add[i],' ');
        IO::file_output('\n');
        for(int i=1;i<=4;i++) IO::file_output<int,char>(suit_HP_add[i],' ');
        IO::file_output('\n');
        for(int i=1;i<=4;i++) IO::file_output<int,char>(suit_ATK_add[i],' ');
        IO::file_output('\n');
        for(int i=1;i<=4;i++) IO::file_output<int,char>(suit_res_add[i],' ');
        IO::file_output('\n');
        for(int i=1;i<=13;i++) IO::file_output<int,char>(res_add[i],' ');
        IO::file_output('\n');
        for(int i=1;i<=4;i++) IO::file_output<int,char>(suit_color[i],' ');
        IO::file_output('\n');
        for(int i=1;i<=4;i++) IO::file_output<int,char>(suit_order[i],' ');
        IO::file_output('\n');
        for(int i=1;i<=4;i++) IO::file_output<int,char>(love.find(i),' ');
        IO::file_output('\n');
        IO::file_output(rep_limit);
        IO::file_output('\n');
        IO::file_output(tarot_choose_size);
        IO::file_output('\n');
        IO::file_output(is_judge);
        IO::file_output('\n');
        IO::fout.close();
    }
    void read_endless_data(){
        IO::fin.open(room_path+endless_file);

        IO::file_input(all_HP_add);
        IO::file_input(all_ATK_add);
        IO::file_input(all_hand_add);
        IO::file_input(all_res_add);
        
        for(int i=0;i<3;i++) IO::file_input(HP_add[i]);
        for(int i=0;i<3;i++) IO::file_input(ATK_add[i]);

        for(int i=1;i<=4;i++) IO::file_input(suit_HP_add[i]);
        for(int i=1;i<=4;i++) IO::file_input(suit_ATK_add[i]);
        for(int i=1;i<=4;i++) IO::file_input(suit_res_add[i]);
        for(int i=1;i<=13;i++) IO::file_input(res_add[i]);
        for(int i=1;i<=4;i++) IO::file_input(suit_color[i]);
        for(int i=1;i<=4;i++) IO::file_input(suit_order[i]);
        for(int i=1;i<=4;i++) IO::file_input(love.fa[i]);
        IO::file_input(rep_limit);
        IO::file_input(tarot_choose_size);
        IO::file_input(is_judge);
        IO::fin.close();
    }

}

namespace Tarot{
    using namespace Endless;
    using namespace Game_data;
#ifdef __linux__
    std::string tarot_description(int x,int lv){
        const int buffer_size=1e3;
        char c[buffer_size];
        switch(x){
            case 0: 
            snprintf(c,sizeof c,"所有玩家手牌槽位+%d，后续每一轮回内的BOSS不按JQK排序",lv+1);
            break;
            case 1: 
            snprintf(c,sizeof c,"可以打出点数小于%d的连招，后续每个BOSS攻击力+%d，有1/4概率血量+%d",12+lv*4,lv+2,10+lv*2);
            break;
            case 2: 
            snprintf(c,sizeof c,"所有玩家弃牌时每张弃牌对BOSS造成%d点伤害，弃牌后手牌数量少于%d时直接失败",lv+1,lv+1);
            break;
            case 3: 
            snprintf(c,sizeof c,"Q作为手牌时点数+%d，后续所有Queen攻击力+%d",lv+3,lv+3);
            break;
            case 4: 
            snprintf(c,sizeof c,"K作为手牌时点数+%d，后续所有King攻击力+%d,生命值+%d",lv+6,lv+4,lv*2+8);
            break;
            case 5: 
            snprintf(c,sizeof c,"当手中没有某种颜色的手牌时，可以将任意牌当成这种颜色打出，随机两种花色BOSS血量+%d,攻击力+%d",lv*2+8,lv+4);
            break;
            case 6: 
            snprintf(c,sizeof c,"随机两种花色将获得对方的能力与增益，对应BOSS免疫两种花色技能");
            break;
            case 7: 
            snprintf(c,sizeof c,"J可以作为侍从牌打出，点数+%d，后续所有Jack生命值+%d",lv+2,10+lv*2);
            break;
            case 8: 
            snprintf(c,sizeof c,"所有牌点数+%d，后续BOSS血量+%d，攻击力+%d",lv,lv*4,lv*2);
            break;
            case 9: 
            snprintf(c,sizeof c,"所有玩家新获得1张joker，每次有 1/4 概率后续所有BOSS血量+16");
            break;
            case 10: 
            snprintf(c,sizeof c,"塔罗牌选择+%d，结算点数+%d，随机花色点数+1，每次选择塔罗牌后打乱花色能力",lv*2+1,lv);
            break;
            case 11: 
            snprintf(c,sizeof c,"降伏BOSS后额外创造%d张BOSS到弃牌堆，BOSS攻击力+%d",lv+1,lv+1);
            break;
            case 12: 
            snprintf(c,sizeof c,"所有BOSS攻击力减少 %d，所有玩家手牌槽位减 %d",lv*12,lv*2);
            break;
            case 13: 
            snprintf(c,sizeof c,"有 %.2f%c 的概率跳过BOSS攻击。后续BOSS攻击力+%d",std::min(50.0,25.0+(lv-1)*6.25),'%',lv+5);
            break;
            case 14: 
            snprintf(c,sizeof c,"每回合开始时回洗%d张牌并抽取%d张牌，出牌结算点数-%d",lv,lv,lv*2);
            break;
            case 15: 
            snprintf(c,sizeof c,"所有玩家手牌槽位-%d，结算点数-%d，选择该牌的玩家每回合可以出牌2次",lv,lv*2);
            break;
            case 16: 
            snprintf(c,sizeof c,"BOSS血量-%d。所有人结算点数-%d",10+6*lv,lv);
            break;
            case 17: 
            snprintf(c,sizeof c,"所有方片点数+%d，所有方片BOSS血量+%d，攻击力+%d",lv*3,lv*6,lv*3);
            break;
            case 18: 
            snprintf(c,sizeof c,"所有梅花点数+%d，所有梅花BOSS血量+%d",lv*3,lv*12);
            break;
            case 19: 
            snprintf(c,sizeof c,"所有红心点数+%d，所有红心BOSS攻击力+%d",lv*3,lv*6);
            break;
            case 20: 
            snprintf(c,sizeof c,"当每次出牌都有对应BOSS花色，击败BOSS时，回洗所有弃牌，抽%d张牌",lv+1);
            break;
            case 21: 
            snprintf(c,sizeof c,"所有黑桃点数+%d，所有黑桃BOSS血量+%d，攻击力+%d",lv*3,lv*8,lv*2);
            break;
        }
        return std::string(c);
    }
#else
    std::string tarot_description(int x, int lv) {
        const int buffer_size = 1e3;
        char c[buffer_size];
        switch (x) {
            case 0:
                snprintf(c, sizeof c, "All players' hand card slots +%d. Subsequent bosses in each round will not be sorted by JQK.", lv + 1);
                break;
            case 1:
                snprintf(c, sizeof c, "Can play combo attacks with points less than %d. Subsequent bosses' attack +%d, with a 1/4 chance of health +%d.", 12 + lv * 4, lv + 2, 10 + lv * 2);
                break;
            case 2:
                snprintf(c, sizeof c, "When all players discard a card, each discarded card deals %d points of damage to the boss. If the number of cards in hand is less than %d after discarding, the player loses immediately.", lv + 1, lv + 1);
                break;
            case 3:
                snprintf(c, sizeof c, "When Q is a hand card, its points +%d. Subsequent Queens' attack +%d.", lv + 3, lv + 3);
                break;
            case 4:
                snprintf(c, sizeof c, "When K is a hand card, its points +%d. Subsequent Kings' attack +%d, health +%d.", lv + 6, lv + 4, lv * 2 + 8);
                break;
            case 5:
                snprintf(c, sizeof c, "When a player has no hand cards of a certain suit, they can treat any card as that suit. Two random suit bosses' health +%d, attack +%d.", lv * 2 + 8, lv + 4);
                break;
            case 6:
                snprintf(c, sizeof c, "Two random suits will gain the abilities and bonuses of the opponent, and the corresponding bosses are immune to skills of those two suits.");
                break;
            case 7:
                snprintf(c, sizeof c, "J can be played as a servant card with points +%d. Subsequent Jacks' health +%d.", lv + 2, 10 + lv * 2);
                break;
            case 8:
                snprintf(c, sizeof c, "All cards' points +%d. Subsequent bosses' health +%d, attack +%d.", lv, lv * 4, lv * 2);
                break;
            case 9:
                snprintf(c, sizeof c, "All players gain 1 new joker. There is a 1/4 chance that subsequent bosses' health +16 each time.");
                break;
            case 10:
                snprintf(c, sizeof c, "Tarot card choices +%d, settlement points +%d, random suit points +1. Shuffle suit abilities after each tarot card selection.", lv * 2 + 1, lv);
                break;
            case 11:
                snprintf(c, sizeof c, "After defeating a boss, create %d additional bosses into the discard pile. Bosses' attack +%d.", lv + 1, lv + 1);
                break;
            case 12:
                snprintf(c, sizeof c, "All bosses' attack -%d. All players' hand card slots -%d.", lv * 12, lv * 2);
                break;
            case 13:
                snprintf(c, sizeof c, "Has a %.2f%c chance to skip boss attack. Subsequent bosses' attack +%d.", std::min(50.0, 25.0 + (lv - 1) * 6.25), '%', lv + 5);
                break;
            case 14:
                snprintf(c, sizeof c, "At the beginning of each round, reshuffle %d cards and draw %d cards. Settlement points -%d.", lv, lv, lv * 2);
                break;
            case 15:
                snprintf(c, sizeof c, "All players' hand card slots -%d, settlement points -%d. The player who chose this card can play 2 times per round.", lv, lv * 2);
                break;
            case 16:
                snprintf(c, sizeof c, "Bosses' health -%d. All players' settlement points -%d.", 10 + 6 * lv, lv);
                break;
            case 17:
                snprintf(c, sizeof c, "All diamonds' points +%d. All diamond suit bosses' health +%d, attack +%d.", lv * 3, lv * 6, lv * 3);
                break;
            case 18:
                snprintf(c, sizeof c, "All clubs' points +%d. All club suit bosses' health +%d.", lv * 3, lv * 12);
                break;
            case 19:
                snprintf(c, sizeof c, "All hearts' points +%d. All heart suit bosses' attack +%d.", lv * 3, lv * 6);
                break;
            case 20:
                snprintf(c, sizeof c, "When each card played matches the boss's suit, upon defeating the boss, reshuffle all discards and draw %d cards.", lv + 1);
                break;
            case 21:
                snprintf(c, sizeof c, "All spades' points +%d. All spade suit bosses' health +%d, attack +%d.", lv * 3, lv * 8, lv * 2);
                break;
        }
        return std::string(c);
    }
#endif
    int tarot_cnt[tarot_size],all_tarot_cnt;
    
    void show_all_tarot_info(){
        IO::set_user_write_style(36);
        IO::set_user_write_style(1);
        IO::user_write("ALL TAROT: \n");
        IO::set_user_write_style(0);
        bool fl=0;
        for(int i=0;i<tarot_size;++i){
            if(tarot_cnt[i]==0) continue;
            fl=1;
            IO::set_user_write_style(1);
            IO::set_user_write_style(36);
            IO::user_write((std::string)"LEVEL "+std::to_string(tarot_cnt[i])+"  ");
            IO::set_user_write_style(35);
            IO::user_write(Roman_number[i]+", "+tarot_name[i]+" ("+std::to_string(i)+"): "+tarot_description(i,tarot_cnt[i])+"\n");
            IO::set_user_write_style();
        }
        if(!fl){
            IO::set_user_write_style(1);
            IO::user_write("None.\n");
            IO::set_user_write_style();
        }
    }
    
    void apply_tarot(int x){
        int p,cnt,r1,r2;
        std::vector<std::pair<int,int>> vec;
        switch(x){
            case 0: // The Fool
            all_hand_add+=(tarot_cnt[x]==1)+1;
            break;
            case 1: // The Magician
            all_ATK_add+=(tarot_cnt[x]==1)*2+1;
            rep_limit+=(tarot_cnt[x]==1)*2+4;
            break;
            case 2: // The High Priestess
            break;
            case 3: // The Empress
            res_add[12]+=(tarot_cnt[x]==1)*3+1;
            ATK_add[1]+=(tarot_cnt[x]==1)*3+1;
            break;
            case 4: // The Emperor
            res_add[13]+=(tarot_cnt[x]==1)*6+1;
            HP_add[2]+=(tarot_cnt[x]==1)*8+2;
            ATK_add[2]+=(tarot_cnt[x]==1)*4+1;
            break;
            case 5: // The Hierophant
            p=rnd()%4+1,suit_ATK_add[p]+=(tarot_cnt[x]==1)*4+1,suit_HP_add[p]+=(tarot_cnt[x]==1)*8+2;
            p=rnd()%4+1,suit_ATK_add[p]+=(tarot_cnt[x]==1)*4+1,suit_HP_add[p]+=(tarot_cnt[x]==1)*8+2;
            break;
            case 6: // The Lovers 
            r1=rnd()%4+1;
            do r2=rnd()%4+1; while(r2==r1);
            if(r1>r2) std::swap(r1,r2); 
            love.merge(r1,r2);
            IO::set_user_write_style(suit_color[r1]);
            IO::user_write(suit_name[r1]);
            IO::set_user_write_style();
            IO::user_write(" and ");
            IO::set_user_write_style(suit_color[r2]);
            IO::user_write(suit_name[r2]);
            IO::set_user_write_style();
            IO::user_write(" are \033[35m\033[1mThe Lovers\033[0m.\n");
            usleep(buffer_time*30);
            break;
            case 7: // The Chariot
            res_add[11]+=2;
            HP_add[0]+=(tarot_cnt[x]==1)*10+2;
            break;
            case 8: // Strength
            for(int i=1;i<=13;++i) res_add[i]+=1;
            all_HP_add+=4;
            all_ATK_add+=2;
            break;
            case 9: // The Hermit
            for(int i=0;i<player_cnt;++i){
                IO::fin.open(room_path+player_files[i]);
                IO::file_input(cnt);
                vec.resize(cnt);
                for(int i=0;i<cnt;++i) IO::file_input<int,int>(vec[i].first,vec[i].second);
                IO::fin.close();
                vec.push_back({14+rnd()%2,0});
                IO::fout.open(room_path+player_files[i]);
                IO::file_output<int,char>((int)vec.size(),'\n');
                for(int i=0;i<=cnt;++i) IO::file_output<int,char,int,char>(vec[i].first,' ',vec[i].second,'\n');
                IO::fout.close();
            }
            if(rnd()%4==0){
                all_HP_add+=16;
                IO::user_write("You will regret to be \033[35m\033[1mThe Hermit\033[0m.\n");
                usleep(buffer_time*30);
            }
            break;
            case 10: // The Wheel of Fortune
            tarot_choose_size+=(tarot_cnt[x]==1)+2;
            all_res_add+=1;
            suit_res_add[rnd()%4+1]+=1;
            break;
            case 11: // Justice
            all_ATK_add+=(tarot_cnt[x]==1)+1;
            break;
            case 12: // The Hanged Man
            all_hand_add-=2;
            all_ATK_add-=12;
            break;
            case 13: // Death
            all_ATK_add+=(tarot_cnt[x]==1)*5+1;
            break;
            case 14: // Temperance
            all_res_add-=2;
            break;
            case 15: // The Devil
            all_hand_add-=1;
            all_res_add-=2;
            demonic_pact=1;
            break;
            case 16: // The Tower
            all_HP_add-=(tarot_cnt[x]==1)*10+6;
            all_res_add-=1;
            break;
            case 17: // The Star
            suit_res_add[3]+=3;
            suit_ATK_add[3]+=3;
            suit_HP_add[3]+=6;
            break;
            case 18: // The Moon
            suit_res_add[4]+=3;
            suit_HP_add[4]+=12;
            break;
            case 19: // The Sun
            suit_res_add[2]+=3;
            suit_ATK_add[2]+=6;
            break;
            case 20: // Judgement
            break;
            case 21: // The World
            suit_res_add[1]+=3;
            suit_ATK_add[1]+=2;
            suit_HP_add[1]+=8;
            break;
        }
        write_endless_data();
    }

    void read_tarot_file(){
        IO::fin.open(room_path+tarot_file);
        IO::file_input(all_tarot_cnt);
        for(int i=0;i<tarot_size;i++) IO::file_input(tarot_cnt[i]);
        IO::fin.close();
    }
    void write_tarot_file(){
        IO::fout.open(room_path+tarot_file);
        IO::file_output<int,char>(all_tarot_cnt,'\n');
        for(int i=0;i<tarot_size;i++) IO::file_output<int,char>(tarot_cnt[i],' ');
        IO::fout.close();
    }
    
    void choose_tarot(int sz){ // sz is for tarot_choose_size
        IO::user_clear();
        IO::set_user_write_style(36);
        IO::set_user_write_style(1);
        IO::user_write("FATE: \n\n");
        IO::set_user_write_style(0);
        std::vector<int> rnd_seq;
        for(int i=0;i<tarot_size;++i) rnd_seq.push_back(i);
        game_shuffle(rnd_seq,rnd);
        for(int i=0;i<sz;++i){
            int x=rnd_seq[i];
            IO::set_user_write_style(1);
            IO::set_user_write_style(36);
            IO::user_write((std::string)"LEVEL "+std::to_string(tarot_cnt[x]+1)+"  ");
            IO::set_user_write_style(35);
            IO::user_write(Roman_number[x]+", "+tarot_name[x]+" ("+std::to_string(x)+"): "+tarot_description(x,tarot_cnt[x]+1)+"\n\n");
            IO::set_user_write_style();
        }
        std::string s;
        int tmp;
        auto chk=[&]()->int {
            for(int i=0;i<tarot_size;++i){
                if(s==std::to_string(i) || toupper(s)==toupper(tarot_name[i]) || toupper(s)==Roman_number[i]){
                    if(!TEST_ANY_TAROT){
                        for(int j=0;j<sz;++j) if(rnd_seq[j]==i) return i; 
                    }else{
                        return i;
                    }
                }
            }
            return -1;
        };
        IO::user_write("Choose the TAROT: ");
        while(IO::user_read<std::string>(s), (tmp=chk())==-1 || std::cin.fail()){
            IO::user_write("Invalid input.\n");
            IO::user_write("Choose the TAROT: ");
            IO::user_input_clear();
        }
        IO::user_input_clear();

        tarot_cnt[tmp]+=1;
        if (now_account_mode!=2){
            Account::update_Tarot_choose(ID[type],tmp);
        }

        if(tarot_cnt[10]>0){
            std::mt19937 rng(time(0));
            std::shuffle(suit_color+1,suit_color+1+4,rng);
            std::shuffle(suit_order+1,suit_order+1+4,rng);
        }
        apply_tarot(tmp);
        all_tarot_cnt+=1;
        write_tarot_file();
    }
}
