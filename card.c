
#include <stdint.h>//uint8_t
#include <stdlib.h>
#include <stdio.h>//printf
#include <ctype.h>//toupper
#include <stdbool.h>//bool
#include "card.h"

//suit values as bits
typedef enum {
    H=1,
    C=2,
    D=4,
    S=8
}SuitValues;

//rank names[*char,*char,...]
//the use of "" for string literals creates an array of characters which is null-terminated at the end
static const char *rank_names[] = {
    "",     // index 0 unused
    "ACE",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "Jack",
    "Queen",
    "King"
};

//helper function returns suit as bits
uint8_t suit_to_bits(char suit){
    switch (toupper((unsigned char)suit)){
        case 'H':
            return (uint8_t)H;
        case 'C':
            return (uint8_t)C;
        case 'D':
            return (uint8_t)D;
        case 'S':
            return (uint8_t)S;
        default:
            return (uint8_t)0;//invalid suit
    }
}

//returns 'H','C','D','S' or '?' for invalid suit
char data_to_suit(uint8_t data){
    uint8_t suit_value=data & 0x0F;//masking the last 4 bits
    switch (suit_value){
        case H:
            return 'H';
        case C:
            return 'C';
        case D:
            return 'D';
        case S:
            return 'S';
        default:
            return '?';//invalid suit
    }
}

//return rank as const string
const char* data_to_char_rank(uint8_t data){
    uint8_t rank = data >> 4;
    return (rank >= 1 && rank <= 13) ? rank_names[rank] : "?";
}

/*
//todo- to integrate
uint8_t data_to_char_rank1(uint8_t data){
    uint8_t rank = data >> 4;
    return (rank >= 1 && rank <= 13) ? rank_names[rank] : "?";
}
*/

//creates a new card with given rank and suit
Card* create_card(int rank,char suit){
    Card *new_card=/*(Card*)*/malloc(sizeof(Card));
    uint8_t suit_value=suit_to_bits(suit);
    my_assert(NULL!=new_card,"Memory allocation failed");
    my_assert(rank>=1 && rank<=13,"Invalid rank");
    my_assert(suit_value!=0,"Invalid suit");
    new_card->data=(uint8_t)(rank<<4);
    new_card->data|=(uint8_t)suit_value;//Todo to make shorter
    
    new_card->next=NULL;
    return new_card;
}

//returns the score of the card,J,K,Q as 10, Ace as 1
int get_card_score(const Card *const card){
    uint8_t rank=card->data>>4;
    if(rank>10){
        return 10;
    }
    else{
        return (int)rank;   
    }
}


void print_card(const Card * const card){
    const char* rank=data_to_char_rank(card->data);
    char suit=data_to_suit(card->data);
    printf("%s of %c\n",rank,suit);
}

void my_assert(bool condition, const char * const err_msg) {
    if (!condition) {
        if (err_msg)
            printf("Assertion failed: %s\n", err_msg);
        else
            printf("Assertion failed: <null message>\n");
        exit(EXIT_FAILURE);
    }
}

//frees memory allocated for the card linked list
void free_card(Card *card){
    //tail recursion sometimes will be optimized by the compiler as iteration
    /*
    if(NULL==card){
        return;
    }
    Card *temp=card->next;
    free(card);
    card=NULL;
    free_card(temp);
    */
    while (card) { Card *n = card->next; free(card); card = n; }

}