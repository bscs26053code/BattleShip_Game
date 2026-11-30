#include<iostream>
#include<iomanip>
#include<string>
#include<cstdlib>
#include<ctime>
#include<fstream>
using namespace std;

const int SIZE = 10;
const int num_ships = 5;
struct Ship {
	string name;
	char letter;
	int length;
	int rows[5];
	int cols[5];
	int hits;
};
// extra functions
char makeCapital(char ch);
//PHASE 1
//point 1 
void displayGrids(char mainGrid[SIZE][SIZE], char fireGrid[SIZE][SIZE]);
//point 2 
void createFleet(Ship fleet[num_ships]);
void displayFleet(Ship fleet[num_ships]);

int main()
{
	char mainGrid[SIZE][SIZE];
	char fireGrid[SIZE][SIZE];

	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++)
		{
			mainGrid[i][j] = '~';
			fireGrid[i][j] = '~';
		}
	}
	createFleet(fleet);
	displayGrids(mainGrid, fireGrid);
	displayFleet(fleet);
	return 0;
}


char makeCapital(char ch)
{
	if (ch >= 'a' && ch <= 'z')
		ch = ch - 'a' + 'A';
	return ch;
}

// Function 1: Displaying Grids 
void displayGrids(char mainGrid[SIZE][SIZE], char fireGrid[SIZE][SIZE])
{
	cout << "\n      Your fleet                                    Shots fired\n";

	//column

	cout << "   ";
	for (int i = 1; i <= SIZE; i++)
	{
		cout << setw(4) << i;
	}

	cout << "      ";

	for (int i = 1; i <= SIZE; i++)
	{
		cout << setw(4) << i;
	}
	cout << endl;

	//Top borders
	cout << "   ";
	for (int i = 0; i < SIZE; i++)
	{
		cout << " ---";
	}
	cout << "    ";

	cout << "   ";
	for (int i = 0; i < SIZE; i++)
	{
		cout << " ---";
	}
	cout << endl;

	//rows
	for (int i = 0; i < SIZE; i++)
	{

		cout << " " << char('A' + i) << " ";

		for (int j = 0; j < SIZE; j++)
		{
			cout << "| " << mainGrid[i][j] << " ";
		}
		cout << "|";

		//gap
		cout << "   ";
		cout << " " << char('A' + i) << " ";

		for (int j = 0; j < SIZE; j++)
		{
			cout << "| " << fireGrid[i][j] << " ";
		}
		cout << "|";
		cout << endl;

		// Lines b/w rows
		if (i < SIZE - 1)
		{
			cout << "   ";
			for (int j = 0; j < SIZE; j++)
			{
				cout << "|---";
			}
			cout << "|";
			cout << "   ";
			cout << "   ";

			for (int j = 0; j < SIZE; j++)
			{
				cout << "|---";
			}
			cout << "|" << endl;
		}
	}

	//Bottom
	cout << "   ";
	for (int i = 0; i < SIZE;i++)
	{
		cout << " ---";
	}
	cout << "       ";
	for (int i = 0; i < SIZE; i++)

		cout << " ---";

	cout << endl;
}
// Function 2 : Fleet definition
void createFleet(Ship fleet[num_ships]) {
	string names[num_ships] = { "Carrier","Battleship","Rocket","Submarine","Destroyer" };
	char letter[num_ships] = { 'C','B','R','S','D' };
	int length[num_ships] = { 5,4,3,3,2 };

	for (int i = 0;i < num_ships;i++) {
		fleet[i].name = names[i];
		fleet[i].letter = letter[i];
		fleet[i].length = length[i];
		fleet[i].hits = 0;

		//no place yet of ships
		for (int j = 0;j < 5;j++) {
			fleet[i].rows[j] = -1;
			fleet[i].cols[j] = -1;
		}
	}
}
void displayFleet(Ship fleet[num_ships]) {
	cout << "\n    Your Ships\n ";
	cout << "   " << left << setw(12) << "Name" << setw(8) << "Letter" << setw(8) << "Length" << "Hits";
	cout << "\n   ----------------------------------\n";
	for (int i = 0;i < num_ships;i++) {
		cout << "    " << left << setw(12) << fleet[i].name << setw(8) << fleet[i].letter << setw(8) << fleet[i].length << fleet[i].hits << endl;
	}
	cout << right;
}
