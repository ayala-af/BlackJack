#include <stdio.h>   // printf, scanf
#include <stdlib.h>  // rand, srand, malloc, free, exit
#include <time.h>    // srand(time(NULL))-/time for srand (game_init_fase)
#include "game_state.h"

//Game result enumeration
typedef enum{
    BLACK_JACK,
    WIN,
    LOSE,
    TIE
}GameResult;


void game_init_phase(GameState *game_state){
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    srand(time(NULL));
    char suits[] = {'H', 'C', 'D', 'S'};
    game_state->dealer_hand=create_card_list();
    game_state->player_hand=create_card_list();
    game_state->deck = create_card_list();
    game_state->cash=1000;
    game_state->pot=0;
    game_state->next_phase=BET_PHASE;

    for(int i=1;i<=13;i++){
        for(int j=0;j<4;j++){
            Card *card=create_card(i,suits[j]);
            card_list_push_back(&(game_state->deck),card);
        }
    }
    //print_card_list(&(game_state->deck),game_state->deck.len);
    //print_card_list(&(game_state->dealer_hand),game_state->dealer_hand.len);
    //print_card_list(&(game_state->player_hand),game_state->player_hand.len);
}

void betting_phase(GameState *game_state){
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    printf("You have $%d cash.\n Current pot is $%d.\n",game_state->cash,game_state->pot);
    printf("Enter your bet amount (minimum $10 must be in multiples of 10): ");
    int bet_input=0;//does it need to be initialized?
    scanf("%d",&bet_input);
    while(bet_input%10!=0||
        bet_input>game_state->cash||
        (bet_input==0&&0==(game_state->pot))
        || bet_input<0){
        printf("Invalid bet amount. Please enter a valid bet amount: ");
        scanf("%d",&bet_input);
    }
    game_state->cash-=bet_input;
    game_state->pot+=bet_input;
    printf("You bet $%d. Remaining cash: $%d. Current pot: $%d.\n",bet_input,game_state->cash,game_state->pot);
    game_state->next_phase=INITIAL_DEAL_PHASE;
    

}

void win_lose_bet (GameState *game_state,GameResult result){
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    if(TIE!=result){  
      if(result==WIN){//win
        game_state->cash+=2*(game_state->pot);
      }
      if(result==BLACK_JACK)//black jack
      {
        game_state->cash+=2.5*(game_state->pot);
      }
      game_state->pot=0;
    }
    game_state->next_phase=RESET_CARD_PHASE;
}

void initial_deal_phase(GameState *game_state){
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    //dealer_hand
    card_list_push_back(&(game_state->dealer_hand),card_list_remove_at(&(game_state->deck),rand()%(game_state->deck.len)));
    card_list_push_back(&(game_state->dealer_hand),card_list_remove_at(&(game_state->deck),rand()%(game_state->deck.len)));
    //player_hand
    card_list_push_back(&(game_state->player_hand),card_list_remove_at(&(game_state->deck),rand()%(game_state->deck.len)));
    card_list_push_back(&(game_state->player_hand),card_list_remove_at(&(game_state->deck),rand()%(game_state->deck.len)));

    printf("dealer:\n");
    print_card_list(&(game_state->dealer_hand),1);
    printf("????????\n\n");

    printf("player:\n");
    print_card_list(&(game_state->player_hand),game_state->player_hand.len);
    game_state->next_phase=BLACK_JACK_CHECK_PHASE;
    
}

void black_jack_check_phase(GameState *game_state){
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    int player_hand_value=hand_value(&(game_state->player_hand));
    if (21==player_hand_value){
        printf("Black Jack!\n");
        win_lose_bet(game_state,BLACK_JACK);
    }else{
        printf("No Black Jack. Player hand value: %d\n",player_hand_value);
        game_state->next_phase=HIT_OR_STAND_PHASE;
    }
}

void hit_or_stand_phase(GameState *game_state){
    //maybe i can make it cleaner
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    char decision=' ';//is it necessary to initialize?
    printf("Do you want to Hit (H) or Stand (S)? ");
    scanf(" %c",&decision);
    while(decision!='H'&&decision!='S'){
        printf("Invalid input. Please enter H to Hit or S to Stand: ");
        scanf(" %c",&decision);
    }
    while(decision=='H'){
        card_list_push_back(&(game_state->player_hand),card_list_remove_at(&(game_state->deck),rand()%(game_state->deck.len)));
        printf("player:\n");
        print_card_list(&(game_state->player_hand),game_state->player_hand.len);
        int player_hand_value=hand_value(&(game_state->player_hand));
        printf("Current hand value: %d\n",player_hand_value);
        if(player_hand_value>21){
            printf("Bust! You exceeded 21.\n");
            win_lose_bet(game_state,LOSE);
            return ;//bust
        } 

        
        printf("Do you want to Hit (H) or Stand (S)? ");
        scanf(" %c",&decision);
        while(decision!='H'&&decision!='S'){
            printf("Invalid input. Please enter H to Hit or S to Stand: ");
            scanf(" %c",&decision);
        
        }
        
    }
    game_state->next_phase=DEALER_DRAW_PHASE;
    //go to dealer drow phase
}

void dealer_draw_phase(GameState *game_state){
    //Dealer's Turn Phase
    printf("\nDealer's turn:\n");
    print_card_list(&(game_state->dealer_hand),game_state->dealer_hand.len);
    int dealer_hand_value=hand_value(&(game_state->dealer_hand));
    int player_hand_value=hand_value(&(game_state->player_hand));
    printf("Dealer's hand value: %d\n",dealer_hand_value);
    while((dealer_hand_value<17)&&(dealer_hand_value<=player_hand_value)){
        printf("Dealer hits.\n");
        card_list_push_back(&(game_state->dealer_hand),card_list_remove_at(&(game_state->deck),rand()%(game_state->deck.len)));
        print_card_list(&(game_state->dealer_hand),game_state->dealer_hand.len);
        dealer_hand_value=hand_value(&game_state->dealer_hand);
    }
    if(dealer_hand_value>21){//DEALER>21
        printf("Dealer busts! You win!\n");
        win_lose_bet(game_state,WIN);
        return;

    }
    //Compare Hands Phase
    if(dealer_hand_value>player_hand_value){//PLAYER<DEALER<=21
        printf("Dealer wins with %d against your %d.\n",dealer_hand_value,player_hand_value);
        win_lose_bet(game_state,LOSE);
        return;
    }

    if(dealer_hand_value<player_hand_value){//DEALER<PLAYER<=21
        printf("You win with %d against dealer's %d!\n",player_hand_value,dealer_hand_value);
        win_lose_bet(game_state,WIN);
        return;
    }

    printf("It's a tie with both at %d! Bet stays in the pot\n",player_hand_value);
    //DEALER==PLAYER<=21
    win_lose_bet(game_state,TIE);
    return;
        
    }

void reset_card_phase(GameState *game_state){
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    reset_card_list(&(game_state->deck),&(game_state->player_hand),&(game_state->dealer_hand));
    //printf("num of cards in deck after reset: %zu\n",game_state->deck.len);
    //printf("num of cards in player hand after reset: %zu\n",game_state->player_hand.len);
    //printf("num of cards in dealer hand after reset: %zu\n",game_state->dealer_hand.len);
    if(game_state->pot==0&&game_state->cash<10){
        printf("You don't have enough cash, exiting game.\n");
        game_state->next_phase=END_PHASE; 
        return;
    }

    while(true){
        printf("Do you want to bet again? (Y/N): \n");
        char decision=' ';
        scanf(" %c",&decision);
        if(decision=='N'){
            printf("Thank you for playing! Exiting game.\n");//add more details?
            game_state->next_phase=END_PHASE;
            return;
        }
        if(decision=='Y'){
            game_state->next_phase=BET_PHASE;
            return;
        }
    }
  
}

void end_phase(GameState *game_state){
    my_assert(NULL!=game_state,"Game state pointer is NULL");
    free_cards_of_list(&(game_state->deck));
    game_state->deck.head=NULL;
    printf("Game ended. Final cash amount: $%d\n",game_state->cash);
}
