#include "card_list.h"

#include <stdio.h>  //printf
#include <stdbool.h>   //bool

CardList create_card_list(){
    CardList list;
    list.head=NULL;
    list.len=0;
    return list;  
}

void card_list_push_back(CardList *list,Card *new_card){
    my_assert(NULL!=list,"List pointer is NULL");
    my_assert(NULL!=new_card,"New card pointer is NULL");
    size_t index=list->len;
  
    if(index==0){
        list->head=new_card;
        
    }else{
        Card* current=list->head;
        for(size_t i=0;i<index-1;i++){
            current=current->next;
        }
        current->next=new_card;
    }
    new_card->next=NULL;
    list->len++;
}

void card_list_push_front(CardList *list,Card *new_card){
    my_assert(NULL!=list,"List pointer is NULL");
    my_assert(NULL!=new_card,"New card pointer is NULL");
    new_card->next=list->head;
    list->head=new_card;
    list->len++;
}

Card* card_list_remove_at(CardList *list,size_t index){
    my_assert(NULL!=list,"List pointer is NULL");
    my_assert(index<list->len,"Index out of bounds");
    Card *removed_card=NULL;
    if(index==0){
        removed_card=list->head;
        list->head=list->head->next;
    }
    else{
        Card *current =list->head;
        for(size_t i=0;i<index-1;i++){
            current=current->next;
        }
        removed_card=current->next;//current is the node before the one to remove
        current->next=removed_card->next;
        removed_card->next=NULL;    
    }
    list->len--;
    return removed_card;
}

void print_card_list(const CardList * const list,size_t count){
    my_assert(NULL!=list,"List pointer is NULL");
    my_assert(count<=list->len,"Length exceeds list length");
    Card *current=list->head;
    while(count>0 && current != NULL){
        print_card(current);
        current=current->next;
        count--;
    }
}

int hand_value(const CardList* const hand){
    my_assert(NULL!=hand,"hand pointer is NULL");
    if (NULL==hand->head){
        return 0;
    }
    int val=0,card_val;
    Card * current=hand->head;
    bool is_ace=false;
    for(size_t i=0;i<hand->len;i++){
        card_val=get_card_score(current);
        if(card_val==1){
            is_ace=true;
        }
        val+=card_val;
        current=current->next;
    } 
    if(true==is_ace&&(val+10<=21)){
        return val+10;
    }
    return val;

}

void reset_card_list(CardList *deck,CardList *player_hand,CardList *dealer_hand){

    my_assert(NULL!=deck,"deck pointer is NULL");
    my_assert(NULL!=player_hand,"player_hand pointer is NULL");
    my_assert(NULL!=dealer_hand,"dealer_hand pointer is NULL");
    Card * current=NULL;
    while(player_hand->len>0){
        current=card_list_remove_at(player_hand,0);
        card_list_push_front(deck,current);
    }
    while(dealer_hand->len>0){
        current=card_list_remove_at(dealer_hand,0);
        card_list_push_front(deck,current);
    }
   
}

void free_cards_of_list(CardList *list){
    my_assert(NULL!=list,"List pointer is NULL");
    list->len=0;
    free_card(list->head);
    list->head=NULL;
}