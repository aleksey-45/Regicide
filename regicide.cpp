#include "include/all_head_files.h"
#include "include/game_data.h"
#include "include/game.h"
#include "include/endless.h"
#include "include/poker.h"
#include "include/standing.h"
using std::string;
// player: 1 2 3 4
// hand:   8 7 6 5
// joker   0 0 1 2
using namespace Game_data;
using namespace Poker;
using namespace PokerIO;

int now_account_mode;

void start();

namespace Ending{
    int is_end=-1;
    std::vector<game_result> all_res;
    std::vector<string> motto_win={"Yeeeeeeeeeee!","Subcribe RoFtaCD meow, subcribe RoFtaCD thanks meow~","Exchange bits, and celebrate together!"};
    std::vector<string> motto_lose={"Who is your daddy?","Man! what can I say?","1111111. Is that really true, bro?"};
    void result_file_write(){
        auto &x=player_res;
        IO::fout.open(room_path+player_files[type]);
        IO::file_output<int,char,int,char,int,char,int,char>(
            x.atk,' ',x.def,' ',x.draw,' ',x.recyc,' ');
        for(int i=0;i<3;++i) IO::file_output<int,char>(x.kill[i],' ');
        for(int i=0;i<3;++i) IO::file_output<int,char>(x.cap[i],' ');
        for(int i=0;i<3;++i) IO::file_output<int,char>(x.dis[i],' ');
        IO::fout.close();
    }
    void result_file_read(){
        all_res.resize(player_cnt);
        for(int i=0;i<player_cnt;++i){
            auto &x=all_res[i];
            IO::fin.open(room_path+player_files[i]);
            IO::file_input<int,int,int,int>(x.atk,x.def,x.draw,x.recyc);
            for(int i=0;i<3;++i) IO::file_input(x.kill[i]);
            for(int i=0;i<3;++i) IO::file_input(x.cap[i]);
            for(int i=0;i<3;++i) IO::file_input(x.dis[i]);
            IO::fin.close();
        }
    }   
    
    std::pair<int,int> calc_rating(){
        int all_cap=0,kill[3]={0};
        double P=-10000,all_score=0;
        for(int i=0;i<player_cnt;++i){
            for(int j=0;j<3;j++){
                kill[j]+=all_res[i].kill[j]+all_res[i].cap[j];
                all_cap+=all_res[i].cap[j]*(j==0?1000:j==1?1500:2000);
            }
        }
        double rate[]={0.3,0.5,0.8,1,1.5,2};
        P+=2000*kill[0]+1000*kill[1]+2000*kill[2]+1000*((kill[0]==4)+(kill[1]==4)+(kill[2]==4));
        P=P*player_cnt+all_cap;
        P*=rate[difficulty];
        if (is_end==1){
            if (retry_cnt==1) P*=0.75; else if (retry_cnt==2) P*=0.5;
            P*=54.0/(game_round-18);
        }
        for(int i=0;i<player_cnt;++i){
            all_score+=(P>0)?(double)all_res[i].calc_score():10000.0/all_res[i].calc_score();
        }
        return {P,all_score};
    }

    void end_game(){
        result_file_read();
        IO::user_clear();
        IO::set_user_write_style(1);
        if(is_end==1) IO::user_write("Victory!\n");
        else IO::user_write("Game Over.\n");
        IO::set_user_write_style();
        for(int i=0;i<player_cnt;++i){
            IO::user_write(ID[i]+(i==player_cnt-1?" ":i==player_cnt-2?" and ":", "));
        }
        if (is_end==1) IO::user_write("killed all the bosses!\n\n");
        else{
            if (player_cnt==1) IO::user_write("was "); else IO::user_write("were ");
            IO::user_write("killed by ");
            bool is_disbaled;
            Cards boss;
            IO::file_read<int,int,bool>(desktop_file,boss.num,boss.col,is_disbaled);
            if(!is_disbaled) IO::set_user_write_style(suit_color[boss.col]);
            IO::set_user_write_style(1);
            IO::user_write(toupper(suit_name[boss.col])+" "+toupper(number_name[boss.num])+"\n");
            IO::set_user_write_style();
            IO::user_write("\n\n");
        }
        IO::set_user_write_style(1);
        IO::set_user_write_style(36);
        IO::user_write("ROUND: "+std::to_string(game_round)+". DIFFICULTY: "+difficulty_name[difficulty]+"\n\n");
        IO::set_user_write_style(0);
        int MVP_player=0;
        auto [P,all_score]=calc_rating();
        for(int i=0;i<player_cnt;++i){
            IO::user_write(ID[i]+": ");
            IO::set_user_write_style(32);
            IO::user_write("Attack: "+std::to_string(all_res[i].atk)+", ");
            IO::set_user_write_style(34);
            IO::user_write("Defence: "+std::to_string(all_res[i].def)+", ");
            IO::set_user_write_style(33);
            IO::user_write("Draw: "+std::to_string(all_res[i].draw)+", ");
            IO::set_user_write_style(31);
            IO::user_write("Recycle: "+std::to_string(all_res[i].recyc)+", ");
            IO::set_user_write_style(36);
            IO::user_write("Kill: "+std::to_string(all_res[i].kill[0])+"/"+
                                    std::to_string(all_res[i].kill[1])+"/"+
                                    std::to_string(all_res[i].kill[2])+", ");
            IO::user_write("Capture: "+std::to_string(all_res[i].cap[0])+"/"+
                                    std::to_string(all_res[i].cap[1])+"/"+
                                    std::to_string(all_res[i].cap[2])+", ");
            IO::user_write("Disable: "+std::to_string(all_res[i].dis[0])+"/"+
                                    std::to_string(all_res[i].dis[1])+"/"+
                                    std::to_string(all_res[i].dis[2])+", ");
            IO::set_user_write_style();
            IO::set_user_write_style(1);
            IO::user_write("Score: "+std::to_string(all_res[i].calc_score())+", ");
            int d=P*(P>0?(double)all_res[i].calc_score():10000.0/all_res[i].calc_score())/all_score;
            IO::user_write("Rating change: "+std::to_string(d)+". ");
            IO::user_write("\n");
            IO::set_user_write_style();
            if (all_res[i].calc_score()>all_res[MVP_player].calc_score()) MVP_player=i;
        }
        int d=P*(P>0?(double)all_res[type].calc_score():10000.0/all_res[type].calc_score())/all_score;
        usleep(buffer_time*5*type);
        if (now_account_mode!=2) Standing::update_account_rating(ID[type],d);
        IO::user_write("\n");
        if (player_cnt>1){
            IO::user_write("MVP: "+ID[MVP_player]+".");
            IO::user_write("\n\n");
        }
        if (is_end==1) IO::user_write(motto_win[rnd()%motto_win.size()]+"\n");
        else IO::user_write(motto_lose[rnd()%motto_lose.size()]+"\n");   
        usleep(buffer_time*25);
        Standing::output_standing();
        if (game_mode==1){
            std::vector<Cards> vec;  
            poker_file_read(show_file,vec);
            Standing::update_endless_record(ID[type],vec.size());
        }
        int is_return;
        IO::user_write("\n");
        IO::user_write("Input \033[1m1 \033[0mto return: ");
        while(IO::user_read<int>(is_return), is_return!=1 || std::cin.fail()){
            IO::user_write("Invalid input.\n");
            IO::user_write("Try again: ");
            IO::user_input_clear();
        }
        if (is_return==1) start();
    }
}

namespace Regicide{
    int boss_HP,boss_ATK;
    bool is_disbaled;
    Cards boss;

    void recycle_cards(int x){
        std::vector<Cards> vec,res;
        poker_file_read(discard_file,vec);
        std::shuffle(vec.begin(),vec.end(),rnd);
        res=card_split(vec,x);
        poker_file_write(discard_file,vec);
        player_res.recyc+=res.size();
        poker_file_read(card_file,vec);
        vec.insert(vec.end(),res.begin(),res.end());
        poker_file_write(card_file,vec);
    }

    void draw_cards(int x){
        int now_hand_cnt;
        if(game_mode==0) now_hand_cnt=hand_cnt;
        else if(game_mode==1) now_hand_cnt=hand_cnt+Endless::all_hand_add;
        std::vector<Cards> vec;
        poker_file_read(card_file,vec);
        bool fl;int i=0; 
        x=std::min(x,get_poker_size(card_file));
        while(i<x){
            fl=0;
            for(int j=0;j<player_cnt;++j){
                int cnt=get_poker_size(player_files[(j+type)%player_cnt]);
                if(cnt<now_hand_cnt){
                    poker_file_increase(player_files[(j+type)%player_cnt],vec[i],1);
                    fl=1;++i;
                    if(i>=x) break;
                }
            }
            if(!fl) break;
        }
        player_res.draw+=i;
        card_split(vec,i);
        poker_file_write(card_file,vec);
    }

    void new_boss_heap(){ // Endless
        std::vector<Cards> heap;
        shuffle_machine(heap,0,1,0);
        if(game_mode==0){
            std::stable_sort(heap.begin(),heap.end(),[&](Cards x,Cards y){return x.num<y.num;});
        }
        if(game_mode==1 && Tarot::tarot_cnt[0]==0){
            std::stable_sort(heap.begin(),heap.end(),[&](Cards x,Cards y){return x.num<y.num;});
        }
        poker_file_write(boss_file,heap);
        int loop_cnt=get_poker_size(show_file)/12;
        Endless::all_ATK_add+=5+2*(loop_cnt-1);
        Endless::all_HP_add+=10+4*(loop_cnt-1);
        Endless::all_hand_add+=1;
        Endless::write_endless_data();
    }

    void new_boss(bool o=1){
        if(boss_HP>0) return;
        if(o){
            if(boss_HP==0){
                player_res.cap[boss.num-11]+=1;
                poker_file_increase(card_file,boss,0);
                if (game_mode==1){
                    if (Tarot::tarot_cnt[11]>0) poker_file_increase(discard_file,boss,1);
                }
            }else{
                player_res.kill[boss.num-11]+=1;
                if(difficulty!=5) poker_file_increase(discard_file,boss,1);
            }
            poker_file_increase(show_file,boss,1);
        }
        if(game_mode==1){
            if (Tarot::tarot_cnt[20]>0){
                if(Endless::is_judge){
                    recycle_cards(get_poker_size(discard_file));
                    draw_cards(Tarot::tarot_cnt[20]+1);
                    IO::user_write("\033[35m\033[1mJudgement!\033[0m\n");
                    usleep(buffer_time*30);
                }else Endless::is_judge=1;
                Endless::write_endless_data();
            }
            int kill_cnt=get_poker_size(show_file);
            if(kill_cnt!=0 && kill_cnt%3==0){
                if(kill_cnt/3!=Tarot::all_tarot_cnt){
                    Tarot::choose_tarot();
                }
            }
            Tarot::read_tarot_file();
            Tarot::read_endless_data();
        }
        std::vector<Cards> vec;
        poker_file_read(boss_file,vec);
        if(vec.empty()){
            if(game_mode==0){
                Ending::is_end=1;
                return;
            }else if(game_mode==1){
                new_boss_heap();
                poker_file_read(boss_file,vec);
            }
        }
        boss=vec[0];
        is_disbaled=0;
        if(boss.num==11) boss_HP=jack_hp,boss_ATK=jack_atk;
        else if(boss.num==12) boss_HP=queen_hp,boss_ATK=queen_atk;
        else if(boss.num==13) boss_HP=king_hp,boss_ATK=king_atk;

        if(difficulty==0) boss_HP-=4,boss_ATK-=3;
        if(difficulty==1) boss_HP-=2,boss_ATK-=2;
        if(difficulty==4) boss_HP+=4,boss_ATK+=1;
        if(difficulty==5) boss_HP+=4,boss_ATK+=2;

        std::mt19937 rnd(time(0));
        if(game_mode==1){
            boss_ATK+=Endless::all_ATK_add+Endless::ATK_add[boss.num-11]+Endless::suit_ATK_add[boss.col];
            boss_HP+=Endless::all_HP_add+Endless::HP_add[boss.num-11]+Endless::suit_HP_add[boss.col];
            if(Tarot::tarot_cnt[1]>0){
                if(rnd()%4==0){
                    boss_ATK+=2+Tarot::tarot_cnt[1],boss_HP+=10+Tarot::tarot_cnt[1]*2;
                    IO::user_write("Your \033[35m\033[1mMagic\033[0m is out of control.\n");
                    usleep(buffer_time*30);
                }
            }
        }
        boss_ATK=std::max(0,boss_ATK);
        boss_HP=std::max(0,boss_HP);

        vec.erase(vec.begin());
        poker_file_write(boss_file,vec);
        IO::file_write<int,char,int,char,int,char>(desktop_file,
        boss.num,' ',boss.col,' ',(int)is_disbaled,'\n');
        IO::file_write<int,char,int,char>(desktop_file,boss_HP,' ',boss_ATK,'\n',1);
    }

    void boss_info_read(){
        IO::file_read<int,int,bool,int,int>(desktop_file,boss.num,boss.col,is_disbaled
        ,boss_HP,boss_ATK);
    }

    void show_ability(int HP,int ATK){
        IO::set_user_write_style(36);
        IO::user_write<string,int>("HP: ",HP);
        IO::set_user_write_style(1);
        IO::user_write("[");
        for(int i=1;i<=HP;++i) IO::user_write("#");
        IO::user_write("]");
        IO::set_user_write_style();

        IO::set_user_write_style(36);
        IO::user_write<string>("  ");
        IO::user_write<string,int>("Attack: ",ATK);
        IO::set_user_write_style(1);
        IO::user_write("[");
        for(int i=1;i<=ATK;++i) IO::user_write("$");
        IO::user_write("]\n");
        IO::set_user_write_style();
        
    }
    void show_boss(){
        show_ability(boss_HP,boss_ATK);
        IO::user_write("BOSS: ");
        if(!is_disbaled) IO::set_user_write_style(suit_color[boss.col]);
        IO::set_user_write_style(1);
        IO::user_write(toupper(suit_name[boss.col])+" "+toupper(number_name[boss.num])+"\n");
        IO::set_user_write_style();
        IO::user_write("\n");
    }
    // poker suit: spade heart dianmond club

    void player_offensive(Deck x){
        for(Cards it:x.vc) poker_file_increase(discard_file,it,1); // discard cards
        int sum=x.sum();
        if(game_mode==1){
            sum+=Endless::all_res_add;
            for(int i=0;i<=4;++i) sum+=Endless::suit_res_add[i]*x.count_suit(i);
            for(int i=1;i<=13;++i) sum+=Endless::res_add[i]*x.count_num(i);
        }
        sum=std::max(0,sum);
        player_res.atk+=std::min(sum,std::max(boss_HP,0));
        boss_HP-=sum;
        if(boss_HP<=0) is_disbaled=1;
        if(game_mode==1){
            if(Tarot::tarot_cnt[20]>0){
                if(!x.has_suit(boss.col) && x.vc.size()!=0){
                    Endless::is_judge=0;
                    Endless::write_endless_data();
                }
            }
        }
        if(x.id==JOKER){ // JOKER!!! Balatro!!!
            player_res.dis[boss.num-11]+=1;
            is_disbaled=1,use_joker=1;
            if(player_cnt>2){
                IO::user_write("\nInput (the place of the next player) your dicided: ");
                int x=-1;
                while(IO::user_read<int>(x),
                x<1 || x>player_cnt || ID[x-1]==playerID || std::cin.fail()){
                    IO::user_write("Invalid number.\n");
                    IO::user_write("Try again: ");
                    IO::user_input_clear();
                }
                int tmp=game_round;
                while((tmp+skip_round)%player_cnt!=x-1) ++skip_round;
                --skip_round;
            }
        }

        if(x.has_suit(1) && (boss.col!=1 || is_disbaled)){ // Spade: Reduce attack
            if(game_mode==0){
                player_res.def+=std::min(sum,boss_ATK);
                boss_ATK-=sum;
                boss_ATK=std::max(0,boss_ATK);
            }else if(game_mode==1) if(Endless::love.find(1)!=Endless::love.find(boss.col)){
                player_res.def+=std::min(sum,boss_ATK);
                boss_ATK-=sum;
                boss_ATK=std::max(0,boss_ATK);
            }
        }
        if(x.has_suit(2) && (boss.col!=2 || is_disbaled)){ // Heart: Recycle cards
            if(game_mode==0) recycle_cards(sum);
            else if(game_mode==1) if(Endless::love.find(2)!=Endless::love.find(boss.col)) recycle_cards(sum);
        }
        if(x.has_suit(3) && (boss.col!=3 || is_disbaled)){ // Dianmond: Draw cards
            if(game_mode==0) draw_cards(sum);
            else if(game_mode==1) if(Endless::love.find(3)!=Endless::love.find(boss.col)) draw_cards(sum);
        }
        if(x.has_suit(4) && (boss.col!=4 || is_disbaled)){ // Club: Double damage
            if(game_mode==0){
                player_res.atk+=std::min(sum,std::max(boss_HP,0));
                boss_HP-=sum;
            }else if(game_mode==1) if(Endless::love.find(4)!=Endless::love.find(boss.col)){
                player_res.atk+=std::min(sum,std::max(boss_HP,0));
                boss_HP-=sum;
            }
        }

        IO::file_write<int,char,int,char,int,char>(desktop_file,
        boss.num,' ',boss.col,' ',(int)is_disbaled,'\n');
        IO::file_write<int,char,int,char>(desktop_file,boss_HP,' ',boss_ATK,'\n',1);
    }

    void boss_offensive(std::vector<Cards> &all){
        std::vector<Cards> cur,rub;
        IO::user_write<string,int,string>("You have suffered ",boss_ATK," damage from the BOSS!\n");
        if(use_joker){use_joker=0;return;}
        if(is_retry){is_retry=0;return;}
        if(is_surrender) return;
        if(boss_ATK==0 || boss_HP<=0) return;
        if (game_mode==1){
            if (Tarot::tarot_cnt[13]>0){
                int p=rnd()%16,K=std::min(7,3+Tarot::tarot_cnt[13]);
                if (p<=K){
                    IO::user_write("You're lucky enough to escape from \033[35m\033[1mDeath\033[0m.\n");
                    usleep(buffer_time*30);
                    return;
                }
            }
        }
        
        if(boss_ATK>calc_cards_sum(all)){
            Ending::is_end=0;
            return;
        }
        IO::user_write("Discard your cards.\n");
        poker_file_read(player_files[type],all);
        while(1){
            poker_user_read(cur);
            if(is_surrender==1){Ending::is_end=0;break;}
            if(is_subset(cur,all) && calc_cards_sum(cur)>=boss_ATK) break;
            IO::user_write("your deck is not allowed:\n");
            if(!is_subset(cur,all)) IO::user_write("    You don't have some cards.\n");
            if(calc_cards_sum(cur)<boss_ATK) IO::user_write("    The value is too small.\n");
            cur.clear();
        }
        remove_cards(all,cur);
        poker_file_read(discard_file,rub);
        rub.insert(rub.end(),cur.begin(),cur.end());
        poker_file_write(discard_file,rub);

        poker_file_write(player_files[type],all);
        if(game_mode==1){
            if(Tarot::tarot_cnt[2]!=0){
                if(all.size()<=2) Ending::is_end=0;
                boss_HP-=Tarot::tarot_cnt[2]+1;
                IO::file_write<int,char,int,char,int,char>(desktop_file,
                boss.num,' ',boss.col,' ',(int)is_disbaled,'\n');
                IO::file_write<int,char,int,char>(desktop_file,boss_HP,' ',boss_ATK,'\n',1);
            }
        }
    }
}
using namespace Regicide;

namespace User_version{
    void show_players(){
        IO::user_write("Players:");
        for(int i=0;i<std::min(player_cnt,(int)ID.size());++i){
            IO::set_user_write_style(1);
            IO::user_write(string(" ")+ID[i]+"["+std::to_string(get_poker_size(player_files[i]))+"]");
        }
        IO::set_user_write_style();
        IO::user_write("\n");
    }
    void show_audiences(){
        IO::user_write("Audiences: ");
        IO::set_user_write_style(1);
        for(int i=player_cnt;i<ID.size();++i) IO::user_write(ID[i]+' ');
        IO::set_user_write_style();
        IO::user_write("\n");
    }

    void show_heap_info(){
        std::vector<Cards> vec;  
        poker_file_read(show_file,vec);
        IO::user_write("Killed: ");
        if(!vec.empty()) poker_user_write(vec);
        else IO::user_write("None");
        IO::user_write("\n");

        IO::user_write("Card heap: \033[1m[\033[33m");
        IO::user_write(get_poker_size(card_file));
        IO::set_user_write_style();
        IO::user_write("\033[1m/\033[31m");
        IO::user_write(get_poker_size(discard_file));
        IO::set_user_write_style();
        IO::user_write("\033[1m]\033[0m\n\n");
    }

    void show_suit_info(){
        // suit 34,31,33,32
        IO::user_write("\n( ");
        for(int i=1;i<=4;++i){
            IO::set_user_write_style(suit_color[suit_order[i]]);
            if(game_mode==0){
                IO::user_write(suit_name[suit_order[i]]+" ");
            }else if(game_mode==1){
                if(Tarot::tarot_cnt[10]>0){
                    IO::user_write("GUYS! ");
                }else{
                    IO::user_write(suit_name[suit_order[i]]+" ");
                }
            }
            IO::set_user_write_style();
        }
        IO::user_write(")\n");
    }

    void show_hand(int o){
        std::vector<Cards> vec;
        poker_file_read(player_files[o],vec);
        std::sort(vec.begin(),vec.end());
        IO::set_user_write_style(1);
        IO::user_write(ID[o]);
        string hand_cnt=std::to_string(get_poker_size(player_files[o]));
        string hand_hp=std::to_string(calc_cards_sum(vec));
        IO::user_write(string("[")+hand_cnt+","+hand_hp+"]");
        IO::set_user_write_style();
        IO::user_write(": ");
        poker_user_write(vec);
        IO::user_write("\n");
    }

    void show_game_status(){
        IO::set_user_write_style(1);
        IO::user_write<string,int,string,int,string>("ROOM ",room_ID,"  ROUND ",game_round+1,"  ");
        IO::set_user_write_style(36);
        IO::user_write(Room::difficulty_name[difficulty]);
        IO::set_user_write_style();
        if(game_mode==0) IO::user_write("  \033[36m\033[1mClassic\033[0m");
        else if(game_mode==1) IO::user_write("  \033[35m\033[1mEndless\033[0m\n");
        IO::user_write('\n');
    }
}

void show_info(int is_player=1){
    Room::read_ID_file(room_path,ID);
    IO::user_clear();
    User_version::show_game_status();
    User_version::show_players();
    User_version::show_audiences();
    User_version::show_heap_info();
    show_boss();
    User_version::show_suit_info();
    // your hand
    if(is_player) User_version::show_hand(type);
    else for(int i=0;i<player_cnt;++i) User_version::show_hand(i);
};

void prepare(){
    room_path=string("room")+std::to_string(room_ID=Room::get_user_room_input())+"/";
    IO::set_file_IO_path(room_path);
    if(!Room::dir_exists(room_path)) Room::create_room(room_path);
    
    now_account_mode = Standing::get_user_mode();
    string s;
    Room::get_users_ID(s);
    while (now_account_mode==0 ? !Standing::register_account(s) : now_account_mode==1 && !Standing::login_account(s)){
        IO::user_clear();
        if (now_account_mode==0) IO::user_write("The account has already existed.\n");   
        else IO::user_write("The account has not existed yet.\nPlease register the account first.\n");
        now_account_mode = Standing::get_user_mode();
        Room::get_users_ID(s);
    } 
    auto x = Room::update_users_ID(room_path,s);
    ID=x.first,playerID=x.second;
    IO::file_read<int>(game_status_file,player_cnt);
    
    if(player_cnt==0 && ID.size()==1){
        system(string("./clear.sh ")+room_path);
        IO::file_write<string>(player_ID_file,string("1\n")+playerID);
        type=ID.size()-1;
        IO::file_write<string>(game_status_file,"-1 -1 -1\n");
        player_cnt=Room::get_user_cnt_input();
        IO::user_write('\n');
        game_mode=Room::get_user_game_mode_input();
        difficulty=Room::get_user_difficulty_input();
        IO::user_clear();
        IO::file_write<int,string,int,char,int>(game_status_file,player_cnt," -1 -1\n",difficulty,' ',game_mode);
        Room::update_room_list(1);
    }else{
        type=ID.size()-1;
        int timer=0,_;
        IO::user_write(string("Waiting for room open").append(1,'.')+'\n');
        const int refresh_rate=20;
        IO::file_read<int,int,int,int,int>(game_status_file,player_cnt,_,_,difficulty,game_mode);
        while(player_cnt<=0){
            if(timer%refresh_rate==0){
                IO::user_clear();
                IO::file_read<int,int,int,int,int>(game_status_file,player_cnt,_,_,difficulty,game_mode);
                IO::user_write(string("Waiting for room open").append(timer/refresh_rate%6,'.')+'\n');
            }
            usleep(buffer_time);
            ++timer;
        }
    }
    game_data_init();

    if(type==0){
        std::vector<Cards> heap;
        shuffle_machine(heap,1,0,joker_cnt);
        poker_file_write(card_file,heap);
        shuffle_machine(heap,0,1,0);
        std::stable_sort(heap.begin(),heap.end(),[&](Cards x,Cards y){return x.num<y.num;});
        poker_file_write(boss_file,heap);
        if(game_mode==1) Endless::read_endless_data();
        new_boss(0);
    }
    if(type<player_cnt){
        std::vector<Cards> heap,res;
        poker_file_read(card_file,heap);
        res=card_split(heap,hand_cnt);
        poker_file_write(player_files[type],res);
        poker_file_write(card_file,heap);
        boss_info_read();
    }
}

bool update(unsigned long long timer){
    // RoFtaCD
    if(game_mode==1){
        Tarot::read_tarot_file();
        Endless::read_endless_data();
    }
    boss_info_read();
    IO::file_read<int,int,int,int,int>(game_status_file,player_cnt,game_round,Ending::is_end,difficulty,game_mode);
    if(Ending::is_end!=-1){
        Ending::result_file_write();
        set_timeout(buffer_time*25,Ending::end_game);
        if(type==0){
            usleep(buffer_time*30);
            system(string("./clear.sh ")+room_path);
            Room::update_room_list(0);
        }
        return 0;
    }
    if((game_round+1)%player_cnt!=type || ID.size()<player_cnt){
        const int refresh_rate=20;
        if(timer%refresh_rate==0){
            show_info();
            IO::user_write(string("Waiting").append(timer/refresh_rate%6,'.')+'\n');
            IO::user_write(string("It's ")+ID[(game_round+1)%player_cnt]+"'s turn.\n");
        }
    }else{
        if(game_round==-1) Room::update_room_list(2);
        show_info();
        IO::user_write("It's your turn.\n");
        ++game_round;
        if(game_mode==1){
            if(Tarot::tarot_cnt[14]>0){
                recycle_cards(Tarot::tarot_cnt[14]);
                draw_cards(Tarot::tarot_cnt[14]);
            }
        }
        std::vector<Cards> cur,all;
        if(game_mode==0){
            Deck tmp;
            poker_file_read(player_files[type],all);
            while(1){
                poker_user_read(cur);
                if(is_surrender==1) Ending::is_end=0;
                if(is_subset(cur,all) && (tmp=to_deck(cur)).id!=WRONG) break;
                IO::user_write("your deck is not allowed.\n");
                cur.clear();
            }
            if(is_retry) poker_file_read(player_files[type],all);
            remove_cards(all,cur);

            poker_file_write(player_files[type],all);
            player_offensive(tmp);
            show_info();
            poker_file_read(player_files[type],all);
        }else if(game_mode==1){
            for(int i=0;i<1+demonic_pact;++i){
                Deck tmp;
                poker_file_read(player_files[type],all);
                while(1){
                    poker_user_read(cur);
                    if(is_surrender==1) Ending::is_end=0;
                    if(is_subset(cur,all) && (tmp=to_deck(cur)).id!=WRONG) break;
                    IO::user_write("your deck is not allowed.\n");
                    cur.clear();
                }
                if(is_retry) poker_file_read(player_files[type],all);
                remove_cards(all,cur);

                poker_file_write(player_files[type],all);
                player_offensive(tmp);
                show_info();
                poker_file_read(player_files[type],all);
            }
        }
        boss_offensive(all);
        show_info();
        new_boss();
        Endless::read_endless_data();
        IO::file_write<int,char,int,char,int,char,int,char,int>(game_status_file,player_cnt,' ',game_round+skip_round,' ',Ending::is_end,
            '\n',difficulty,' ',game_mode);
        skip_round=0;
    }
    return 1;
}

bool watching(unsigned long long timer){
    IO::file_read<int,int,int,int,int>(game_status_file,player_cnt,game_round,Ending::is_end,difficulty,game_mode);
    const int refresh_rate=20;
    if(timer%refresh_rate==0){
        boss_info_read();
        show_info(0);
        IO::user_write(string("It's ")+ID[(game_round+1)%player_cnt]+"'s turn.\n");
        if(Ending::is_end!=-1){
            set_timeout(buffer_time*30,Ending::end_game);
            return 0;
        }
    }         
    ++timer;
    usleep(buffer_time);
    return 1;
}

void play_game(){
    prepare();
    if(type!=player_cnt) set_interval(buffer_time,update);
    else set_interval(buffer_time,watching);
}

void show_rule(){
    IO::user_clear();
    IO::user_write("Regucide\n");
    IO::user_write("\n");
    IO::user_write("Basic Information: \n");
    IO::user_write("Regucide is a kind of card game. It supports 1~4 player(s) to play.\n");
    IO::user_write("Player should work together to fight against 12 bosses (4 Jacks,4 Queens and 4 Kings).\n");
    IO::user_write("\n");
    IO::user_write("Cards: \n");
    IO::user_write("The cards have 13 types, which are A,2,3,4,5,6,7,8,9,10,J,Q,K.\n");
    IO::user_write("When player play the cards, the boss' HP will decrease by the corresponding point (1,2,3,4,5,6,7,8,9,10,10,15,20).\n");
    IO::user_write("\n");
    IO::user_write("Discard: \n");
    IO::user_write("If the Boss's Attack is x, the player must discard cards with a total point greater than or equal to x.\n");
    IO::user_write("When boss' Attack is less than 1, player don't need to discard cards.\n");
    IO::user_write("\n");
    IO::user_write("Suits: \n");
    IO::user_write("Each card has a suit, which are Spade,Heart,Diamond and Club.\n");
    IO::user_write("Each suit of cards triggers a special effect when played.\n");
    IO::user_write("When a card with the point of x is played: \n");
    IO::user_write("Spade: boss' Attack will reduce x.\n");
    IO::user_write("Heart: choose a card in discard pile randomly and put it back to draw pile until cards pile increase x cards or the discard pile is empty.\n");
    IO::user_write("Diamond: each players get a card from draw pile in turns until a total of x cards have been drawn, nobody can get more cards or draw pile is empty.  \n");
    IO::user_write("Club: boss' HP will reduce x again.\n");
    IO::user_write("In particular, joker and JOKER will allow the player play them skip this turn without discarding cards and nullifies the boss'ability. \n");
    IO::user_write("\n");
    IO::user_write("Boss: \n");
    IO::user_write("Boss will appear at the order of Jack, Queen and King.\n");
    IO::user_write("In a group of boss, 4 suits of bosses will appear randomly.\n");
    IO::user_write("When facing a Boss of a particular suit, the abilities of cards matching that suit will be nullified.\n");
    IO::user_write("At the beginning, Jack have 20 HP and 10 Attack, Queen have 30 HP and 15 Attack, King have 40 HP and 20 Attack.\n");
    IO::user_write("\n");
    IO::user_write("Win & Lose: \n");
    IO::user_write("When boss' HP is less than 1, the boss dies and next boss will appear.\n");
    IO::user_write("When all of bosses die, players win.\n");
    IO::user_write("When one player cannot discard the required points, all the players lose.\n");
    IO::user_write("\n");
    IO::user_write("Pet cards: \n");
    IO::user_write("A is the pet card. Player can play it with another cards.\n");
    IO::user_write("The points will be added and the abilities of these two cards will take effect simultaneously.\n");
    IO::user_write("\n");
    IO::user_write("Addtional Information: \n");
    IO::user_write("cards have the same points can be played at the same time.\n");
    IO::user_write("But the sum of points should'n more than 10.\n");
    IO::user_write("The points will be added and the ability will take effect simultaneously.\n");
    IO::user_write("\n");
    IO::user_write("The limit of cards which players keep in hand should not more than 9-number of players.\n");
    IO::user_write("When 3 players play the game, card pile will have joker.\n");
    IO::user_write("When 4 players play the game, card pile will have joker and JOKER.\n");
    IO::user_write("\n");
    
    int is_return;
    IO::user_write("\n");
    IO::user_write("Input \033[1m1 \033[0mto return: ");
    while(IO::user_read<int>(is_return), is_return!=1 || std::cin.fail()){
        IO::user_write("Invalid input.\n");
        IO::user_write("Try again: ");
        IO::user_input_clear();
    }
    if (is_return==1) start();
}

void start(){
    IO::user_clear();
    IO::user_write("Welcome to play \033[1mRegicde\033[0m!\n");
    IO::user_write("You can: \n");
    IO::user_write("Input \033[1m0\033[0m to play game.\n");
    IO::user_write("Input \033[1m1\033[0m to show standing.\n");
    IO::user_write("Input \033[1m2\033[0m to show rules.\n");
    IO::user_write("Input your requirement: ");
    int x;
    while(IO::user_read<int>(x), x<0 || x>2 || std::cin.fail()){
        IO::user_write("Invalid number.\n");
        IO::user_write("Try again: ");
        IO::user_input_clear();
    }
    if (x==0) play_game();
    else if (x==1) Standing::main();
    else if (x==2) show_rule();
}

int main(){
    start();
    return 0;
}