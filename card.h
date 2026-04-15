#ifndef CARD_H// is it needed?
#define CARD_H
#include <stdint.h>
#include <stdbool.h>

typedef struct Card Card;

struct Card{
    uint8_t data;//4 bits for rank and 4 bits for suit
    Card *next;
};


void print_card(const Card * const card);
Card* create_card(int rank,char suit);//mallocs memory for a new card and initializes it
int get_card_score(const Card *const card);//returns the score of the card
void my_assert(bool condition,const char * const err_msg);//is it the right place to define?
void free_card(Card *card);//frees memory allocated for the card linked list

#endif //CARD_H