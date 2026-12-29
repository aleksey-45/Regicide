#include "../include/game_data.h"
#include "../include/game.h"
namespace Game_data{
    std::vector<std::string> ID;
    std::string room_path,playerID;
    int now_account_mode;
    int room_ID,game_round,difficulty,game_mode;
    int player_cnt,hand_cnt,joker_cnt;
    int is_surrender;
    int use_joker=0,skip_round=0,kill_cnt=0;
    int retry_cnt=0,is_retry=0;
    int type; // 0~k: player0->playerk-1, >k: audience

    int jack_hp=20,jack_atk=10;
    int queen_hp=30,queen_atk=15;
    int king_hp=40,king_atk=20;

    int rep_limit=10;
    int demonic_pact=0;
    int suit_color[5] = {1,34,31,33,32};// poker suit: spade heart dianmond club
    int suit_order[5] = {0,1,2,3,4};
    game_result player_res;
    int game_result::calc_score(){
        int res1=atk*2+def*4+draw*3+recyc*2;
        int res2=(kill[0]+cap[0])*10+(kill[1]+cap[1])*15+(kill[2]+cap[2])*20;
        int res4=dis[0]*100+dis[1]*100+dis[2]*100;
        return res1+res2+res4+1;
    }

    unsigned int game_seed;
    // 构造函数实现
    random_gen::random_gen(unsigned int seed): rng(seed), call_cnt(0) {}
    // operator() 实现
    unsigned int random_gen::operator()() {
        int tmp;
        IO::file_read(random_file,tmp);
        if(call_cnt<tmp) rng.discard(tmp-call_cnt),call_cnt=tmp;
        ++call_cnt;
        IO::file_write<size_t>(random_file,call_cnt);
        return rng();
    }
    // get_call_cnt() 实现
    size_t random_gen::get_call_cnt() const {
        return call_cnt;
    }
    void random_gen::set_call_cnt(size_t x){
        call_cnt=x;
    }
    void random_gen::set_seed(unsigned int x) {
        rng.seed(x);
    }
    void random_gen::set_random_file_path(std::string path) {
        random_file=path;
    }
    random_gen rnd(0);

    void game_data_init(){
        switch(player_cnt){
            case 1: joker_cnt=0,hand_cnt=8;break;
            case 2: joker_cnt=0,hand_cnt=7;break;
            case 3: joker_cnt=1,hand_cnt=6;break;
            case 4: joker_cnt=2,hand_cnt=5;break;
        }
        if(difficulty<3) hand_cnt+=1;
        if(type>=player_cnt) type=player_cnt;
        if(game_mode==1) hand_cnt+=1;
    }
}
