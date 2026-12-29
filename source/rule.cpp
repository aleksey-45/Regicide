#include "../include/all_head_files.h"
#include "../include/game_data.h"
#include "../include/game.h"
void show_rule(){
    IO::user_clear();
    IO::user_write("Regicide\n");
    IO::user_write("\n");
    IO::user_write("Basic Information: \n");
    IO::user_write("Regicide is a kind of card game. It supports 1~4 player(s) to play.\n");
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