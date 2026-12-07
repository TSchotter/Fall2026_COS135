#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
/*
menuChoice: Displays a menu (startPrompt), and displays a list of available
valid options (choices). Continues to ask the user to enter a choice until they
enter a valid choice. Return the index of the choice they picked.
*/

int menuChoice(char *startPrompt, char **choices, int choiceCount){
	char buffer[500];
	// Display prompt
	printf("%s\n\n",startPrompt);
	// display and label the available choices
	while(1){
	for (int i = 0; i < choiceCount; i++)
		printf("\t%d. %s\n",i+1, choices[i]);
	printf(":");
	
	fgets(buffer, sizeof(buffer), stdin);

	int userPick = atoi(buffer);
	// if they pick a valid choice
	if (userPick > 0 && userPick <= choiceCount){
		// return index of what they typed in
		return userPick-1;
	}
	// remove the newline before we tell them it's invalid
	int strLength = strlen(buffer);
	char *ptr = buffer + strLength - 1;
	while (isspace(*ptr)) ptr--;
	*(ptr+1) = '\0';
	printf(" '%s' is an invalid option.\n\n",buffer);
	}
}

int main(){
	char *directions[4];
	// static strings, they are read only 
	directions[0] = "Go North";
	directions[1] = "Go South";
	directions[2] = "Go West";
	directions[3] = "Go East";
	int p = menuChoice("Pick an option:",directions, 4);
	printf("User finally picked index %d\n",p);


}
