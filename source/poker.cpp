#include "../include/poker.h"
#include "../include/endless.h"
//Matutino
template void game_shuffle<Cards>(std::vector<Cards>& deck, Game_data::random_gen& rng);
bool Cards::operator<(const Cards &A)const{
    if(col==A.col) return num<A.num;
    return Game_data::suit_order[col]<Game_data::suit_order[A.col];
}
bool Cards::operator == (const Cards &A)const{
    return col==A.col && num==A.num;
}

int calc_cards_sum(const std::vector<Cards> &vec){
    int res=0;
    for (Cards it:vec){
        if(it.num>=11 && it.num<=13) res+=5+(it.num-10)*5; // J:10 Q:15 K:20
        else if(it.num!=14 && it.num!=15) res+=it.num;
    }
    if(Game_data::game_mode==1){
        res+=Endless::all_res_add;
        for (Cards it:vec){
            res+=Endless::res_add[it.num];
            for(int i=1;i<=4;++i) 
                if(Endless::love.find(i)==Endless::love.find(it.col)) res+=Endless::suit_res_add[i];
        }
    }
    return res;
}

int Deck::sum(){
    int res=0;
    for (Cards it:vc){
        if(it.num>=11 && it.num<=13) res+=5+(it.num-10)*5; // J:10 Q:15 K:20
        else if(it.num!=14 && it.num!=15) res+=it.num;
    }
    return res;
}
bool Deck::has_suit(int c){
    if(Game_data::game_mode==0){
        for (Cards it:vc) if(it.col==c) return 1;
        return 0;  
    }else if(Game_data::game_mode==1){
        for (Cards it:vc) if(Endless::love.find(it.col)==Endless::love.find(c)) return 1;
        return 0;  
    }
    return 0;
}
bool Deck::has_num(int c){
    for (Cards it:vc) if(it.num==c) return 1;
    return 0;
}
int Deck::count_suit(int c){
    int res=0;
    if(Game_data::game_mode==0){
        for (Cards it:vc) if(it.col==c) ++res;
    }else if(Game_data::game_mode==1){
        for (Cards it:vc) if(Endless::love.find(it.col)==Endless::love.find(c)) ++res;
    }
    return res;
}
int Deck::count_num(int c){
    int res=0;
    for (Cards it:vc) if(it.num==c) ++res;
    return res;
}


namespace Poker{
    using namespace Game_data;
    int cmp(int x,int y){ // compare two DeckID;
        if (x==y) return -1;
        if (x>12||y>12) return x<y;
        return 0;
    }
    bool operator<(const Deck &A,const Deck &B){
        if (A.id==NONE) return 1;
        int p=cmp(A.id,B.id); if (p!=-1) return p;
        return A.vc[0]<B.vc[0];
    }
    Deck to_deck(std::vector<Cards> &A){
        if (A.size()==0) return {{},NONE};
        auto chk=[&](int l,int r)->bool {
            for (int i=l;i<r;i++) if (A[i].num!=A[i+1].num) return 0;
            return 1; 
        };
        auto trans=[&](int p=0)->void {
            std::map<Cards,std::vector<Cards>> mp;
            std::vector<Cards> RoaF;
            for (auto [x,y]:A) mp[{x,0}].push_back({x,y});
            std::vector<Cards>().swap(A);
            for (auto &[x,vec]:mp) if (vec.size()>2){
                if (p) for (int i=0;i<3;i++) A.push_back(vec.back()),vec.pop_back();
                else for (auto it:vec) A.push_back(it);
            }
            for (auto [x,vec]:mp) if (vec.size()<=2) for (auto it:vec) A.push_back(it); 
        };
        trans();
        if (A.size()==1 && (A[0].num==14 || A[0].num==15)) return {A,JOKER};
        if (A.size()==1) return {A,ONE};
        if (A.size()==2){
            if (chk(0,1) && A[0].num>=2 && A[0].num*2<=rep_limit) return {A,TWO};
            if (A[0].num==1 && A[1].num!=1) return {A,ONEPA};
            if (game_mode==1){
                if (Tarot::tarot_cnt[7]>0){
                    if ((A[0].num==11||A[1].num==11) && A[0].num!=A[1].num) return {A,ONEPA};
                }
            }
        }
        if (A.size()==3 && A[0].num>=2 && A[0].num*3<=rep_limit){ if (chk(0,2)) return {A,THR};}
        if (A.size()==4 && A[0].num>=2 && A[0].num*4<=rep_limit){
            if (chk(0,3)) return {A,FOUR};
        }
        return {{},WRONG};
    }
    bool is_subset(const std::vector<Cards> &A,const std::vector<Cards> &B){
        if(game_mode==0){
            std::multiset<Cards> st;
            for(Cards it:B) st.insert(it);
            for(Cards it:A) 
                if(st.find(it)==st.end()) return 0;
                else st.erase(st.find(it));
            return 1;
        }else if(game_mode==1){
            int color_cnt[5]={0,0,0,0,0};   
            for(Cards x:B) color_cnt[x.col]++;
            std::multiset<Cards> st;
            for(Cards it:B) st.insert(it);
            for(Cards it:A){
                if(st.find(it)==st.end()){
                    if (Tarot::tarot_cnt[5]>0 && color_cnt[it.col]==0){
                        bool flag=0; 
                        for(int i=1;i<=4;i++)if(st.find({it.num,i})!=st.end()){
                            st.erase(st.find({it.num,i})),flag=1; break;
                        }
                        if (!flag) return 0;
                    }else return 0;
                }else st.erase(st.find(it));
            }
            return 1;
        }
        return 0;
    }
    std::vector<Cards> card_split(std::vector<Cards> &A,int cnt){ // remove the first cnt Cards from A and move them into B(return)
        std::vector<Cards> B;
        if(cnt>=A.size()) B=A,A.clear();
        else{
            for(int i=1;i<=cnt;++i){
                B.push_back(*A.begin());
                A.erase(A.begin());
            }
        }
        return B;
    }
    void remove_cards(std::vector<Cards> &all,const std::vector<Cards> &rm){ 
        std::multiset<Cards> st;
        std::vector<Cards> tmp;
        if (game_mode==0){
            for(Cards x:all) st.insert(x);
            for(Cards x:rm) st.erase(st.find(x));
            for(Cards x:st) tmp.push_back(x);
            all=tmp;
        }else if (game_mode==1){
            int color_cnt[5]={0,0,0,0,0};
            for(Cards x:all) color_cnt[x.col]++;
            for(Cards x:all) st.insert(x);
            for(Cards x:rm){
                if (Tarot::tarot_cnt[5]>0 && color_cnt[x.col]==0){
                    if (st.find(x)==st.end()){
                        for(int i=1;i<=4;i++)if(st.find({x.num,i})!=st.end()){
                            st.erase(st.find({x.num,i})); break;
                        }
                    }else st.erase(st.find(x));
                }else{
                    st.erase(st.find(x));
                }
            }
            for(Cards x:st) tmp.push_back(x);
            all=tmp;    
        }
    }
    
    void shuffle_machine(std::vector<Cards> &res,int has_number,int has_head,int joker_cnt){
        res.clear();
        if (has_number) for (int i=1;i<=10;i++) for (int j=1;j<=4;j++) res.push_back({i,j});
        if (has_head) for (int i=11;i<=13;i++) for (int j=1;j<=4;j++) res.push_back({i,j});
        if (joker_cnt>0) res.push_back({14,0});
        if (joker_cnt>1) res.push_back({15,0});
        game_shuffle(res,rnd);   
    }
}

namespace PokerIO{
    using namespace Game_data;
    using namespace Poker;
    using std::string;
    void poker_file_read(string path,std::vector<Cards> &vec){
        vec.clear();int cnt;
        IO::fin.open(IO::pre_path+path,std::ios::in);
        IO::file_input(cnt);
        vec.resize(cnt);
        for(int i=0;i<cnt;++i) IO::file_input<int,int>(vec[i].num,vec[i].col);
        IO::fin.close();
    }
    void poker_file_write(string path,const std::vector<Cards> &vec){
        IO::fout.open(IO::pre_path+path,std::ios::out);
        IO::file_output<int,char>(vec.size(),'\n');
        for(auto [num,col]:vec) IO::file_output<int,char,int,char>(num,' ',col,'\n');
        IO::fout.close();
    }
    void poker_file_increase(string path,const Cards &x,bool o){ // 1 for back && 0 for front
        std::vector<Cards> vec;
        poker_file_read(path,vec);
        if(o) vec.push_back(x);
        else vec.insert(vec.begin(),x);
        poker_file_write(path,vec);
    }
    int get_poker_size(string path){
        int x;
        IO::file_read<int>(path,x);
        return x;
    }
    void poker_user_write(const std::vector<Cards> &vec){
        IO::user_write("(  ");
        for(auto [num,col]:vec){
            IO::set_user_write_style(suit_color[col]);
            IO::user_write<string>(card_table[num]+"  ");
            IO::set_user_write_style();
        }
        IO::user_write(")\n");
    }

    void retry(){
        int now_hand_cnt;
        std::vector<Cards> vec;
        poker_file_read(player_files[0],vec);
        for(Cards x:vec) poker_file_increase(discard_file,x,1);
        IO::file_write<string>(player_files[0],"0\n");
        vec.clear();

        poker_file_read(card_file,vec);
        bool fl;int i=0; 
        if(game_mode==0) now_hand_cnt=hand_cnt;
        else if(game_mode==1) now_hand_cnt=hand_cnt+Endless::all_hand_add;
        now_hand_cnt=std::min(now_hand_cnt,get_poker_size(card_file));
        while(i<now_hand_cnt){ //draw
            fl=0;
            int cnt=get_poker_size(player_files[0]);
            if(cnt<now_hand_cnt){
                poker_file_increase(player_files[0],vec[i],1);
                fl=1;++i;
                if(i>=now_hand_cnt) break;
            }
            if(!fl) break;
        }
        card_split(vec,i);
        poker_file_write(card_file,vec);
    }

    int check_suit(char c){
        c=std::toupper(c);
        return c=='S' ? 1 : c=='H' ? 2 : c=='D' ? 3 : c=='C' ? 4 : 0;
    }
    int check_input(string s,std::vector<Cards> &res){ // return 1 for yes
        res.clear();
        std::vector<string> vec;
        string tmp;
        for(char c:s){
            if(isdigit(c)||isalpha(c)||c=='-') tmp+=c;
            else if(tmp.size()) vec.push_back(tmp),tmp.clear();
        }
        if(tmp.size()) vec.push_back(tmp);
        if(!vec.size()) return 0;
        if(vec.size()==1 && vec[0]=="0" || toupper(vec[0])=="PASS" || toupper(vec[0])=="CHECK") return 1;
        if(vec.size()==1 && toupper(vec[0])=="RETRY" && retry_cnt<2 && player_cnt==1){
            if(difficulty==5) return 0;
            ++retry_cnt;retry();
            is_retry=1;
            return 1;
        }
        if(vec.size()==1 && vec[0]=="-1" || toupper(vec[0])=="SURRENDER"){
            is_surrender=1;
            return 1;
        }
        if(game_mode==1 && vec.size()==1 && toupper(vec[0])=="TAROT"){
            Tarot::show_all_tarot_info();
            return -1;
        }
        for(string x:vec){
            bool flag=0;
            int col;
            if(x==card_table[card_table.size()-1]){
                flag=1;
                res.push_back({(int)card_table.size()-1,0});
            }else if(x==card_table[card_table.size()-2]){
                flag=1;
                res.push_back({(int)card_table.size()-2,0});
            }else for(int i=1;i<card_table.size()-2;++i){
                if(card_table[i]==x.substr(0,x.size()-1) && (col=check_suit(x[x.size()-1]))){
                    flag=1;
                    res.push_back({i,col});
                    break;
                }
            }
            if(!flag) return 0;
        }
        return 1;
    }

    void poker_user_read(std::vector<Cards> &vec){
        string s;
        int input_type;
        IO::user_write("Input your deck: ");
        while(std::getline(std::cin,s),input_type=check_input(s,vec)!=1 || std::cin.fail()){
            if(s.size() && input_type==0) IO::user_write("Illgeal input.\n");
            IO::user_write("Input your deck: ");
        }
    }
}