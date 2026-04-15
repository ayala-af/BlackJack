#include <stdio.h>//printf,scanf
//#include <stdlib.h>//does it need to be included?
//#include "card.h"
//#include "card_list.h"
#include "game_state.h"
#include <stdbool.h>


int main(void) {
    //puts("\033[2J\033[H"); //clear screen
    GameState game_state;
    //Game Initialization Phase
    game_init_phase(&game_state);
    bool game_over=false;
    while (!game_over)
    {
        switch (game_state.next_phase)
        {
        case BET_PHASE:
            //Betting Phase
            betting_phase(&game_state);
            break;
        case INITIAL_DEAL_PHASE:
            //Initial Deal Phase
            initial_deal_phase(&game_state);
            break;
        case BLACK_JACK_CHECK_PHASE:
            //Black Jack Check Phase
            black_jack_check_phase(&game_state);
            break;
        case HIT_OR_STAND_PHASE:
            //hit or stand phase
            hit_or_stand_phase(&game_state);    
            break;
        case DEALER_DRAW_PHASE:
            //Dealer Drow Phase
            dealer_draw_phase(&game_state);
            break;
        case RESET_CARD_PHASE:
            //reset card phase
            reset_card_phase(&game_state);
            break;
        case END_PHASE:
            end_phase(&game_state);
            game_over=true;
            break;
        default:
            break;
        }
       
    }
    getchar();//collect the newline character left in the input buffer
    getchar(); // wait for another input to prevent the console from closing immediately
    return 0;
}