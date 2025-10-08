//MigSee	CSC222 Prof.Schaffner

/*This program uses random number generation and interactive menus 
for the user of the program to play a game of rock paper scissors.*/

#include <iostream>			//For input output user-program interaction and comprehension
#include <random>			//For random number generation
#include <string>			//To store computer's random choice as a string to be displayed
using namespace std;

void menu();				//Display menu and take user input
void play();				//Game
int holdPlayerScore(int);	//Holds the player score in a static int to be referred to in viewscore()
int holdCompScore(int);		//Holds the computer score in a static int to be referred to in viewscore()
void viewScore();			//Prints the scores stored in the two functions above

int main() {
	menu();		//Refers to menu

	return 0;	//Default return value at end of program
}

//Interactive user menu
void menu() {
	int choice;				//Holds the user's choice from the menu
	bool quit = false;		//Loop is maintained while quit == false

	do {
		cout << "This is a game of Rock, Paper, Scissors.\n"			//Displays options for user
			<< "Enter 1 to play\nEnter 2 to view current score\n"
			<< "Enter 3 to quit\nYour choice: ";
		cin >> choice;													//User's choice is stored
		while (choice != 1 && choice != 2 && choice != 3) {				//Validates user input
			cout << "Invalid input, please enter a valid choice"
				<< " as listed above: ";
			cin >> choice;												//Repeats until a valid choice is stored
		}
		cout << endl;
		if (choice == 1)						//Begins the game
			play();
		else if (choice == 2)					//Shows the current score
			viewScore();
		else if (choice == 3) {					//Displays friendly exit message
			cout << "Thank you for playing!";
			exit(1);							//Closes program and returns 1 to indicate non-default termination
		}
	} while (quit != true);		//Confirms the validity of the quit status
}

void play() {
	int move, score = 0;				//Stores player information (chosen move and current score)
	random_device rdmNgn;							//Engine initialization
	uniform_int_distribution<int>compMind(1, 3);	//Random decision object and range (3 possible decisions)

	cout << "Enter the corresponding number for your move:\n"
		<< "1. Rock\n2.Paper\n3.Scissors\nYour move: ";
	cin >> move;

	while (move != 1 && move != 2 && move != 3) {
		cout << "Invalid input, please enter a valid choice"
			<< " as listed above: ";
		cin >> move;
	}

	int compMove = compMind(rdmNgn), compScore = 0;		//Stores computer information (chosen move and current score)
	string compOutput;					//Stores the computer's move as an understandable string for output

	if (compMove == 1)			//Stores the correlating string to the integer choice made by the computer
		compOutput = "Rock";
	else if (compMove == 2)
		compOutput = "Paper";
	else if (compMove == 3)
		compOutput = "Scissors";

	if (move == 1 && compMove == 1 || move == 2 && compMove == 2 || move == 3 && compMove == 3)				//Tie condition (no opponent gains points)
		cout << "Tie!\nThe computer chose " << compOutput << endl;
	else if (move == 1 && compMove == 3 || move == 2 && compMove == 1 || move == 3 && compMove == 2)		//Win condition (player gets a point)
	{
		cout << "Win!\nThe computer chose " << compOutput << endl;
		score += 1;																							//-----Adds a point to the player's score
	}
	else if (move == 1 && compMove == 2 || move == 2 && compMove == 3 || move == 3 && compMove == 1)		//Lose condition (computer gets a point)
	{
		cout << "Better luck next time!\nThe computer chose " << compOutput << endl;
		compScore += 1;																						//-----Adds a point to the computer's score
	}

	holdPlayerScore(score);		//Holds the player's score
	holdCompScore(compScore);	//Holds the computer's score

	cout << endl;
}


//Holds the player's score after a game is played to be displayed later
int holdPlayerScore(int score) {
	static int scoreKeep;
	scoreKeep += score;

	return scoreKeep;
}

//Holds the computer's score after a game is played to be displayed later
int holdCompScore(int score) {
	static int scoreKeep;
	scoreKeep += score;

	return scoreKeep;
}

//Displays the scores held within the score holding functions
void viewScore() {
	//the score starts at 0 for both the player and computer
	int player = holdPlayerScore(0);
	int comp = holdCompScore(0);

	cout << "Score: \n----------\n"						//outputs the current scores
		<< "Player score: " << player << "\t"
		<< "Computer score: " << comp << endl << endl;
}