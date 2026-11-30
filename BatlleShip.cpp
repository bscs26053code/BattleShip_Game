#include<iostream>
#include<iomanip>
using namespace std;

const int SIZE = 10;

void displayGrids(char mainGrid[SIZE][SIZE], char fireGrid[SIZE][SIZE]);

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
	displayGrids(mainGrid, fireGrid);
	return 0;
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

