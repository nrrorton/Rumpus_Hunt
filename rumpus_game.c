#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void rumpus_caught_print();
void rumpus_swallowed_user_print();
void pit_swallowed_user_print();
void incorrect_net_toss_print();

int main() {

	srand(time(NULL));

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

	// I'm initializing to -1 so there's no connection at first.
	for (int i = 1; i <= 10; i++) {
		rooms[i].north_door = -1;
		rooms[i].south_door = -1;
		rooms[i].east_door = -1;
		rooms[i].west_door = -1;
	}

	// Top Row
	rooms[1].east_door = 2;
	rooms[1].south_door = 6;
	rooms[2].west_door = 1;
	rooms[2].east_door = 3;
	rooms[2].south_door = 7;

	rooms[3].west_door = 2;
	rooms[3].east_door = 4;
	rooms[3].south_door = 8;

	rooms[4].west_door = 3;
	rooms[4].east_door = 5;
	rooms[4].south_door = 9;

	rooms[5].west_door = 4;
	rooms[5].south_door = 10;

	// Bottom Row
	rooms[6].north_door = 1;
	rooms[6].east_door = 7;

	rooms[7].north_door = 2;
	rooms[7].west_door = 6;
	rooms[7].east_door = 8;

	rooms[8].north_door = 3;
	rooms[8].west_door = 7;
	rooms[8].east_door = 9;

	rooms[9].north_door = 4;
	rooms[9].west_door = 8;
	rooms[9].east_door = 10;

	rooms[10].north_door = 5;
	rooms[10].west_door = 9;

	for (int i = 1; i < 11; i++) {
		sprintf_s(rooms[i].room_description, 70, "You have entered room %d.\n", i);
	}

	printf("Welcome to the Rumpus Hunt!\n");
	printf("You'll start in room 1 and move rooms by selecting directions of n, s, e, w\n");
	printf("The goal is to move through each room in search of the rumpus.\n");
	printf("When the rumpus is in the next room, you'll throw the net to catch the beast with "
		   "tn, sn, en, wn, depending on where you believe it to be.\n");
	printf("If the rumpus is in an adjacent room, you'll smell a foul odor in the air.\n");
	printf("If a deadly pit is in an adjacent room, you'll feel a burning heat from the nearby "
		   "fiery depths below.\n");
	printf("If you throw your net without catching the beast, you'll lose it and the game entirely. "
		   "You can't live without your beloved net.\n");

	while (play_again[0] == 'y') {

		printf("%s\n", rooms[current_room].room_description);

		if (current_room == rumpus_room) {
			if (net == rumpus_room) {
				rumpus_caught_print();
				scanf_s("%s", play_again, 40);
			}
			else {
				rumpus_swallowed_user_print();
				scanf_s("%s", play_again, 40);
			}
			current_room = 1;
			net = 0;
			continue;
		}

		if (current_room == pit_room) {
			pit_swallowed_user_print();
			scanf_s("%s", play_again, 40);

			current_room = 1;
			net = 0;
			continue;
		}

		char move[40];

		if (rumpus_room == rooms[current_room].north_door || 
			rumpus_room == rooms[current_room].south_door ||
			rumpus_room == rooms[current_room].east_door ||
			rumpus_room == rooms[current_room].west_door) {
			printf("YOU SMELL A ROTTEN MONSTROSITY...\n");
		}
		if (pit_room == rooms[current_room].north_door ||
			pit_room == rooms[current_room].south_door ||
			pit_room == rooms[current_room].east_door ||
			pit_room == rooms[current_room].west_door) {
			printf("YOUR SKIN BEGINS TO BURN...\n");
		}
		printf("Available directions to move: ");
		if (rooms[current_room].north_door != -1) {
			printf("n ");
		}
		if (rooms[current_room].south_door != -1) {
			printf("s ");
		}
		if (rooms[current_room].east_door != -1) {
			printf("e ");
		}
		if (rooms[current_room].west_door != -1) {
			printf("w ");
		}
		printf("\n");
		printf("Enter move: ");
		scanf_s("%s", move, 40);

		int next_room = -1;

		if (move[0] == 'n') {
			next_room = rooms[current_room].north_door;
		}
		else if (move[0] == 's') {
			next_room = rooms[current_room].south_door;
		}
		else if (move[0] == 'e') {
			next_room = rooms[current_room].east_door;
		}
		else if (move[0] == 'w') {
			next_room = rooms[current_room].west_door;
		}
		else if (move[0] == 't') {
			char net_dir = move[1];
			if (net_dir == 'n') {
				net = rooms[current_room].north_door;
			}
			else if (net_dir == 's') {
				net = rooms[current_room].south_door;
			}
			else if (net_dir == 'e') {
				net = rooms[current_room].east_door;
			}
			else if (net_dir == 'w') {
				net = rooms[current_room].west_door;
			}
			if (net == rumpus_room) {
				rumpus_caught_print();
				scanf_s("%s", play_again, 40);

				current_room = 1;
				net = 0;
				continue;
			}

			if (net == -1) {
				printf("There's no room that way to throw your net.\n");
				net = 0;
			}
			else if (net != rumpus_room) {
				incorrect_net_toss_print();
				scanf_s("%s", play_again, 40);

				current_room = 1;
				net = 0;
				continue;
			}
		}

		if (next_room == -1) {
			printf("You can't go that way.\n");
		}
		else {
			current_room = next_room;
		}
	}
	printf("Thank you for playing. Have the most fantastic day!\n");
}

void rumpus_caught_print() {
	printf("You've caught the rumpus monstrosity.\n");
	printf("Would you like to play again? (y or n)\n");
}

void rumpus_swallowed_user_print() {
	printf("The rumpus swallowed you whole and you're reading this from inside its bowels.\n");
	printf("Would you like to play again? (y or n)\n");
}

void pit_swallowed_user_print() {
	printf("You've fallen in the pit from which there is no return.\n");
	printf("Would you like to play again? (y or n)\n");
}

void incorrect_net_toss_print() {
	printf("You threw your net but missed. You've lost your net and the game.\n");
	printf("Would you like to play again? (y or n)\n");
}