#include "card_list.h"


//Game phases
typedef enum{
    BET_PHASE,
    INITIAL_DEAL_PHASE,
    BLACK_JACK_CHECK_PHASE,
    HIT_OR_STAND_PHASE,
    DEALER_DRAW_PHASE,
    RESET_CARD_PHASE,
    END_PHASE
}GamePhases;


typedef struct {
    CardList deck;
    CardList dealer_hand;
    CardList player_hand;
    int cash;
    int pot;
    GamePhases next_phase;
}GameState;

//Initializes the game state, including deck, hands, cash, pot, and starting phase
void game_init_phase(GameState *game_state);

//Handles the betting phase
void betting_phase(GameState *game_state);

//Deals initial cards to player and dealer
void initial_deal_phase(GameState *game_state);

//Checks for Black Jack in player's initial hand
void black_jack_check_phase(GameState *game_state);

//Handles player's decision to hit or stand
void hit_or_stand_phase(GameState *game_state);

//Dealer's turn and compares hands to determine winner
void dealer_draw_phase(GameState *game_state);

//returns all cards to the deck and determines the outcome of the round
void reset_card_phase(GameState *game_state);

//frees all allocated memory and ends the game
void end_phase(GameState *game_state);