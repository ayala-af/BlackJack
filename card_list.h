#include "card.h"
#include <stddef.h>   // size_t, NULL

typedef struct {
    Card *head;
    size_t len;
    //should we add a tail pointer for efficiency?
}CardList ;

CardList create_card_list();

//Removes and returns the card at index
Card* card_list_remove_at(CardList *list,size_t index);

//Adds a new card to the back of the list
void card_list_push_back(CardList *list,Card *new_card);

void print_card_list(const CardList *const list,size_t count);

//calculates the total value of the hand
int hand_value(const CardList* const hand);

//removes all cards from deck,player_hand and dealer_hand and returns them to the main deck
//maybe should be in game_state.c? and add a function to take cards from one list to another(SRP)
void reset_card_list(CardList *deck,CardList *player_hand,CardList *dealer_hand);

void free_cards_of_list(CardList *list);