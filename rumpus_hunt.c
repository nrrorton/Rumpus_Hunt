#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {

	int rumpus_room = (rand() % 9) + 2;
	int pit_room = (rand() % 9) + 2;
	if (rumpus_room == pit_room) {
		pit_room++;
		if (pit_room > 10) {
			pit_room = pit_room - 2;
		}
	}

	int current_room = 1;
	int net = 0;

	char play_again[40] = "yes";

	typedef struct {
		char room_description[70];
		int north_door, south_door, east_door, west_door;
	} room;

	room rooms[11];

	for (int i = 1; i < 11; i++) {
		strcpy_s(rooms[i].room_description, 40, "You have entered room %d.\n", i);
	}

	printf("Welcome to the Rumpus Hunt!\n");
	printf("You'll start in room 1 and move rooms by selecting directions of n, s, e, w\n");
	printf("The goal is to move through each room in search of the rumpus.\n");
	printf("When the rumpus is in the next room, you'll throw the net to catch the beast with "
		   "tn, sn, en, wn, depending on where you believe it to be.\n");
	printf("If the rumpus is in an adjacent room, you'll smell a foul odor in the air.\n");
	printf("If a deadly pit is in an adjacent room, you'll feel a burning heat from the nearby "
		   "fiery depths below.\n");
	printf("If you throw your net without catching the beast, you'll lose it and the game entirely.\n");

	while (play_again[0] == 'y') {
		
		printf("%s\n", rooms[1].room_description);

		if (current_room == rumpus_room) {
			if (net == rumpus_room) {
				printf("You've caught the rumpus monstrosity!\n");
				printf("Would you like to play again? (y or n)\n");
				scanf_s("%s", play_again, 40);
			}
			else {
				printf("The rumpus swallowed you whole and you're reading this from inside it's bowels!\n");
				printf("Would you like to play again? (y or n)\n");
				scanf_s("%s", play_again, 40);
			}
			current_room = 1;
			net = 0;
			continue;
		} 
		

		if (current_room == pit_room) {
			printf("You've fallen in the pit from which there is no return.\n");
			printf("Would you like to play again? (y or n)\n");
			scanf_s("%s", play_again, 40);

			current_room = 1;
			net = 0;
			continue;
		}
		char move[40];

		printf("You can move north, south, east, or west depending on where you are "
			   "by typing the first letter of the direction you wish to move. If you "
			   "wish to throw your net in that direction, type tn, ts, te, tw.\n");
		if (rumpus_room == 2 || rumpus_room == 6) {
			printf("YOU SMELL A ROTTEN MONSTROSITY\n");
		}
		if (pit_room == 2 || pit_room == 6) {
			printf("YOUR SKIN BEGINS TO BURN\n");
		}
		printf("You can move or throw your net south or east: \n");
		scanf_s("%s", move, 40);

		if (move[0] == 't') {
			scanf_s("%s", move, 40);
		}

		scanf_s("%d", current_room);
	}

	printf("Thank you for playing. Have the most fantastic day!\n");

}