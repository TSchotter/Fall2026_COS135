// In class exercise goal. Make a list shuffler

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE_OF_DECK 52

void printDeck(int *deck, int size){
	for(int i = 0; i < size; i++){
		printf("[%d]",deck[i]);
	}

}

void shuffleDeck(int *deck, int size){
	for(int i=0; i < size; i++){
		int r = rand()%size;//generate a random number between 0-51
		// swap card at i with card at r
		int temp = deck[i];
		deck[i] = deck[r];
		deck[r] = temp;
	}
}

int main(){
	int deck[SIZE_OF_DECK];
	srand(time(NULL));
	for(int i=0; i < SIZE_OF_DECK; i++){
		deck[i] = i+1;
	}
	printDeck(deck, SIZE_OF_DECK);
	shuffleDeck(deck, SIZE_OF_DECK);
	// for every element, swap with another random element
	printf("\n---------------\n");
	printDeck(deck, SIZE_OF_DECK);


}
