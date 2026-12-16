#include<iostream>
#include<iomanip>
#include<string>
#include<cstdlib>
#include<ctime>
#include<fstream>
#include<cctype>

using namespace std;

const int BOARD_SIZE = 10;
const int num_ships = 5;

struct Ship {
	string name;
	char letter;
	int length;
	int rows[5];
	int cols[5];
	int hits;
};

// struct of computer (e.g fahad)
struct Computer
{
	bool target;
	int first_row;
	int last_row;
	int first_col;
	int last_col;
	int direction;
	int direction_row;
	int direction_col;
	bool reversed;
	int adjTarget;
};

const bool TURN_HIT = true;
const string SaveFile = "savegame.txt";

//color
string colorCell(char ch);

//ships counter 
int shipsLeft(Ship fleet[]);

enum ShotResult{ INVALID = -2, REPEATED = -1, MISS = 0, HIT = 1, SUNK = 2};
// extra functions
char makeCapital(char ch);
bool readCell(string text, int& row, int& col);
string readLine(string prompt);
bool textToNumber(string text, int& number);
bool askForSave(string prompt);

// Shows the question and reads the whole line the player types
string readLine(string prompt);

//PHASE 1
//point 1 
void displayGrids(char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE]);
//point 2 
void createFleet(Ship fleet[num_ships]);
void displayFleet(Ship fleet[num_ships]);
//point 3 (	A part)
bool canPlace(char mainGrids[BOARD_SIZE][BOARD_SIZE], int rows, int col, int length, char dir);
void placeShip(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship& ship, int rows, int col, char dir);
void placeFleetmanually(char mainGrids[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]);
//point 3 (B part)
void placeFleetRandomly(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]);
//point 3( C part)
void clearGrid(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]);
bool loadFleet(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships], string filename);

// POINT 4:   FIRE 
int fireShot(char board[BOARD_SIZE][BOARD_SIZE], char shots[BOARD_SIZE][BOARD_SIZE], Ship fleet[], int r, int c, int& shipIndex);
void showResult(int result, Ship fleet[], int shipIndex);
// for one player turn 
int playerFire(char board[BOARD_SIZE][BOARD_SIZE], char shots[BOARD_SIZE][BOARD_SIZE], Ship fleet[]);

// point 5: sunk detection
int findShip(Ship fleet[], int r, int c);
bool sunkShip(const Ship& ship);
bool allSunk(Ship fleet[]);

//PHASE 2
//point 6 
void placeComputerFleet(char compGrid[BOARD_SIZE][BOARD_SIZE], Ship compFleet[num_ships]);
//point 7
void compHuntShot(char  shots[BOARD_SIZE][BOARD_SIZE], int& r, int& c);
void compMemory(Computer& memory);
bool targetStatus(char shots[BOARD_SIZE][BOARD_SIZE], int r, int c);
bool adjacentTarget(char shots[BOARD_SIZE][BOARD_SIZE], Computer& memory, int& r, int& c);
//part 4
bool lineTarget(char shots[BOARD_SIZE][BOARD_SIZE], Computer & memory, int& r, int& c);
bool reverseLine(Computer& memory);
int computerTurn(char playerBoard[BOARD_SIZE][BOARD_SIZE], char compShots[BOARD_SIZE][BOARD_SIZE], Ship playerFleet[], Computer& memory, int& r, int& c, int& shipIndex);
// point 8
void displayStats(int pShots, int pHits, int cShots, int cHits);
//point 9: save and load
void saveGrid(ofstream& out, char grid[BOARD_SIZE][BOARD_SIZE]);
void loadGrid(ifstream& in, char grid[BOARD_SIZE][BOARD_SIZE]);
void saveFleetData(ofstream& out, Ship fleet[num_ships]);
void loadFleetData(ifstream& in, Ship fleet[num_ships]);
void saveMemory(ofstream& out, const Computer& memory);
void loadMemory(ifstream& in, Computer& memory);
bool saveGame(string filename,char mainGrid[BOARD_SIZE][BOARD_SIZE],char fireGrid[BOARD_SIZE][BOARD_SIZE],char compMainGrid[BOARD_SIZE][BOARD_SIZE],char compFireGrid[BOARD_SIZE][BOARD_SIZE],Ship fleet[num_ships],Ship compFleet[num_ships],Computer& memory,int pShots,int pHits,int cShots,int cHits,bool playerTurn);
bool loadGame(string filename, char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE],
	char compMainGrid[BOARD_SIZE][BOARD_SIZE], char compFireGrid[BOARD_SIZE][BOARD_SIZE],
	Ship fleet[num_ships], Ship compFleet[num_ships], Computer& memory,
	int& pShots, int& pHits, int& cShots, int& cHits, bool& playerTurn);
// point 10: menu
void initGame(char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE],
	char compMainGrid[BOARD_SIZE][BOARD_SIZE], char compFireGrid[BOARD_SIZE][BOARD_SIZE],
	Ship fleet[num_ships], Ship compFleet[num_ships], Computer& memory);
void showHelp();
int mainMenu();
bool choosePlacement(char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]);

int main()
{
	system("cls");
	srand(time(0));
	//player1(irha)
	char mainGrid[BOARD_SIZE][BOARD_SIZE];
	char fireGrid[BOARD_SIZE][BOARD_SIZE];
	Ship fleet[num_ships];

	//player computer
	char compMainGrid[BOARD_SIZE][BOARD_SIZE];
	char compFireGrid[BOARD_SIZE][BOARD_SIZE];
	Ship compFleet[num_ships];
	Computer memory;

	initGame(mainGrid, fireGrid, compMainGrid, compFireGrid, fleet, compFleet, memory);

	// counters for statistics
	int playerShots = 0, playerHits = 0;
	int computerShots = 0, computerHits = 0;
	bool playerTurn = true;
	bool loaded = false;
	bool started = false;

	while (!started){
		int choice = mainMenu();
		if (choice == 1){
			if (choosePlacement(mainGrid, fireGrid, fleet))
				started = true;
		}
		else if (choice == 2){
			if (loadGame(SaveFile, mainGrid, fireGrid, compMainGrid, compFireGrid,fleet, compFleet, memory,playerShots, playerHits, computerShots, computerHits, playerTurn)){
				cout << "Saved game loaded." << endl;
				loaded = true;
				started = true;
			}
			else{
				// a failed load can leave half-filled data, so start clean
				cout << "Could not load the saved game." << endl;
				initGame(mainGrid, fireGrid, compMainGrid, compFireGrid, fleet, compFleet, memory);
				playerShots = playerHits = computerShots = computerHits = 0;
				playerTurn = true;
			}
		}
		else if (choice == 3){
			showHelp();
		}
		else{
			cout << "Goodbye!" << endl;
			return 0;
		}
	}
	if(!loaded){
		// COMPUTER placefleet which stays hidden
	placeComputerFleet(compMainGrid, compFleet);
	cout << "All ships placed succesfully " << endl;
	cout << "The computer has placed its fleet. Start firing!!!" << endl;
	}

	displayGrids(mainGrid, fireGrid);
	while (true)
	{
		if (playerTurn)
		{
			cout << "--- YOUR TURN ---"<<endl;
			cout << "Ships left -> You: " << shipsLeft(fleet) << "   Computer: " << shipsLeft(compFleet) << endl;

			if (askForSave("Save and Quit?? (y/n) :")) {
				if (saveGame(SaveFile, mainGrid, fireGrid, compMainGrid, compFireGrid, fleet, compFleet, memory, playerShots, playerHits, computerShots, computerHits, playerTurn))
					cout << "Game saved to " << SaveFile << ". See you next time!" << endl;
				else
					cout << "Could not save the game." << endl;
				return 0;
			}

			int pres = playerFire(compMainGrid, fireGrid, compFleet);

			playerShots++;
			bool playerHit = (pres == HIT || pres == SUNK);
			if (playerHit)
				playerHits++;

			displayGrids(mainGrid, fireGrid);

			if (allSunk(compFleet)) {
				cout << "\nYou win! All computer ships are sunk." << endl;
				break;
			}

			if (playerHit && TURN_HIT) {
				cout << "Hit! You get another turn!" << endl;
				continue;                  // anither turn
			}
			readLine("\nPress Enter for the computer's turn...");
		}
		else
		{
			cout << "\n--- COMPUTER'S TURN ---\n";

			int r, c, idx;
			int res = computerTurn(mainGrid, compFireGrid, fleet, memory, r, c, idx);

			cout << "Computer fired at " << char('A' + r) << c + 1 << ": ";
			showResult(res, fleet, idx);

			computerShots++;
			bool compHit = (res == HIT || res == SUNK);
			if (compHit)
				computerHits++;

			displayGrids(mainGrid, fireGrid);

			if (allSunk(fleet)) {
				cout << "Computer wins! All your ships are sunk." << endl;
				break;
			}

			if (compHit && TURN_HIT) {
				readLine("The computer hit your ship, so it fires again. Press Enter...");
				continue;                
			}
			readLine("Press Enter to continue to your turn...");
		}
		playerTurn = !playerTurn;  //for other player turn
	}


	displayStats(playerShots, playerHits, computerShots, computerHits);

	// reveal the computer's fleet at the end
	cout << "\nComputer's fleet:\n";
	displayGrids(compMainGrid, fireGrid);

	return 0;
}

//BONUS: color:
string colorCell(char ch)
{
	string bg, fg;
	if (ch == '~')
	{   
		bg = "\033[44m";  fg = "\033[97m"; //blue
	}
	else if (ch == 'X')
	
	{  
		bg = "\033[41m";  fg = "\033[97m";  //red
	}
	else if (ch == 'O')
	{  
		bg = "\033[48;5;250m"; fg = "\033[30m";   // miss: light grey
	}
	else 
	{   
		bg = "\033[48;5;223m"; fg = "\033[30m";    // beige 
	}
	return bg + fg + " " + ch + " " + "\033[0m";
}
 
// extra functions definition
char makeCapital(char ch)
{
	if (ch >= 'a' && ch <= 'z')
		ch = ch - 'a' + 'A';
	return ch;
}
string readLine(string prompt){// reads the whole line as form of text where user types anything
	string line;
	cout << prompt;
	getline(cin, line);
	return line;
}
bool textToNumber(string text, int& number){ // Returns false if the text is empty or has anything that is not a digit.
	if (text.length() == 0) {
		return false;
	}
	number = 0;
	for (int i = 0; i < text.length(); i++)
	{
		if (text[i] < '0' || text[i] > '9') {
			return false;
		}

		number = number * 10 + (text[i] - '0');
	}
	return true;
}
bool readCell(string text, int& row, int& col){ // Gives back the row and column (0 to 9). Returns false if the cell is wrong.
	
	string cleaned = "";   // remove spaces and make the letter capital
	for (int i = 0; i < text.length(); i++)
	{
		if (text[i] != ' ')
			cleaned = cleaned + makeCapital(text[i]);
	}

	if (cleaned.length() < 2)
		return false;

	char letter = cleaned[0];	// the letter must be A to J
	
	if (letter < 'A' || letter > 'J')
		return false;

	string numberPart = cleaned.substr(1);// the rest must be a number from 1 to 10

	int number = 0;
	if (textToNumber(numberPart, number) == false)
		return false;

	if (number < 1 || number > 10)
		return false;

	row = letter - 'A';		// A becomes 0, B becomes 1...
	col = number - 1;		// 1 becomes 0, 10 becomes 9
	return true;
}
bool askForSave(string prompt){// keeps asking until the player types y or n 

	while (true)
	{
		string text = readLine(prompt);

		string cleaned = "";    		// remove spaces and make capital
		for (int i = 0; i < text.length(); i++)
		{
			if (text[i] != ' ')
				cleaned = cleaned + makeCapital(text[i]);
		}

		if (cleaned == "Y" || cleaned == "YES")
			return true;
		if (cleaned == "N" || cleaned == "NO")
			return false;

		cout << "Invalid answer! Please type y or n." << endl;
	}
}


// Function 1: Displaying Grids 
void displayGrids(char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE])
{
	cout << "\n      Your Fleet                                    Computer Fleet\n";

	//column

	cout << "   ";
	for (int i = 1; i <= BOARD_SIZE; i++)
	{
		cout << setw(4) << i;
	}

	cout << "      ";

	for (int i = 1; i <= BOARD_SIZE; i++)
	{
		cout << setw(4) << i;
	}
	cout << endl;

	//Top borders
	cout << "   ";
	for (int i = 0; i < BOARD_SIZE; i++)
	{
		cout << " ---";
	}
	cout << "    ";

	cout << "   ";
	for (int i = 0; i < BOARD_SIZE; i++)
	{
		cout << " ---";
	}
	cout << endl;

	//rows
	for (int i = 0; i < BOARD_SIZE; i++)
	{

		cout << " " << char('A' + i) << " ";

		for (int j = 0; j < BOARD_SIZE; j++)
		{
			cout << "|" << colorCell(mainGrid[i][j]);
		}
		cout << "|";

		//gap
		cout << "   ";
		cout << " " << char('A' + i) << " ";

		for (int j = 0; j < BOARD_SIZE; j++)
		{
			cout << "|" << colorCell(fireGrid[i][j]);
		}
		cout << "|";
		cout << endl;

		// Lines b/w rows
		if (i < BOARD_SIZE - 1)
		{
			cout << "   ";
			for (int j = 0; j < BOARD_SIZE; j++)
			{
				cout << "|---";
			}
			cout << "|";
			cout << "   ";
			cout << "   ";

			for (int j = 0; j < BOARD_SIZE; j++)
			{
				cout << "|---";
			}
			cout << "|" << endl;
		}
	}

	//Bottom
	cout << "   ";
	for (int i = 0; i < BOARD_SIZE;i++)
	{
		cout << " ---";
	}
	cout << "       ";
	for (int i = 0; i < BOARD_SIZE; i++)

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
// Function 3 : Ship Placement with validation 
bool canPlace(char mainGrids[BOARD_SIZE][BOARD_SIZE], int rows, int col, int length, char dir) {
	for (int i = 0;i < length;i++) {
		int r = rows;
		int c = col;

		if (dir == 'H')
			c = col + i;	 // going right

		else
			r = rows + i;	// going down

		if (r >= BOARD_SIZE || c >= BOARD_SIZE)			//checks wether it is inside the box
			return false;

		if (mainGrids[r][c] != '~')			//checks box is empty
			return false;
	}
	return true;
}
void placeShip(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship& ship, int rows, int col, char dir) {
	for (int i = 0;i < ship.length;i++) {
		int r = rows;
		int c = col;

		if (dir == 'H')
			c = col + i;
		else
			r = rows + i;

		mainGrids[r][c] = ship.letter; // draws letter on the gird , prevous ~(water mark) removes and the ship letter shows on the grid
		ship.rows[i] = r;  // remember the row and col , updates the previous row and col as we use &(by refernce) struct to update the struct
		ship.cols[i] = c;
	}
}
void placeFleetmanually(char mainGrids[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]) {
	for (int i = 0;i < num_ships;i++) {
		bool place = false;
		while (!place) {
			displayGrids(mainGrids, fireGrid);
			cout << "Place your " << fleet[i].name << " (" << fleet[i].length << " boxes)\n";
			char rowlet;int colnum;char direction;
			cout << "Enter Row Letter (A to J): ";cin >> rowlet;
			cout << "Enter Column Number (1 to 10): ";cin >> colnum;
			cout << "Enter Direction (H or V): ";cin >> direction;

			bool inputFailed = cin.fail();   
			cin.clear();                    
			cin.ignore(1000, '\n');        
			if (inputFailed) {
				cout << "INVALID !!!, try again..\n ";
				continue;
			}

			rowlet = makeCapital(rowlet);	// small letter converts into capital
			direction = makeCapital(direction);		// same on this side 

			if (rowlet < 'A' || rowlet>'J') {
				cout << "Rows must be in between of A to J .... TRY AGAIN!!" << endl;
				continue;
			}
			if (colnum < 1 || colnum>10) {
				cout << "Coulmn number must be between of 1 to 10...TRY AGAIN!!" << endl;
				continue;
			}
			if (direction != 'H' && direction != 'V') {
				cout << "Direction is INVALIDD!!! TRY AGAIN" << endl;
				continue;
			}

			int row = rowlet - 'A';		// converting screen numbers to index numberws or arrays
			int col = colnum - 1;

			if (canPlace(mainGrids, row, col, fleet[i].length, direction)) {
				placeShip(mainGrids, fleet[i], row, col, direction);
				place = true;
			}
			else {
				cout << "it goes into other ship or INVALID placement" << endl;
			}
		}
	}
}
// B part function 3
void placeFleetRandomly(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]) {
	for (int i = 0;i < num_ships;i++) {
		bool place = false;

		while (!place) {
			int rows = rand() % BOARD_SIZE;
			int col = rand() % BOARD_SIZE;
			char dir;

			if (rand() % 2 == 0)
				dir = 'H';
			else
				dir = 'V';


			if (canPlace(mainGrids, rows, col, fleet[i].length, dir)) {
				placeShip(mainGrids, fleet[i], rows, col, dir);
				place = true;
			}// if ship doesn't fit , while loop picks again the ship placement and then tries to place the ship
		}
	}
}
// c part of function 3
void clearGrid(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]) {
	for (int i = 0;i < BOARD_SIZE;i++)
		for (int j = 0;j < BOARD_SIZE;j++)
			mainGrids[i][j] = '~';			// clear all the grid entries again to water mark
	createFleet(fleet);
}
bool loadFleet(char mainGrids[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships], string filename) {
	ifstream file(filename);
	if (!file) {
		cout << "FILE is not opened YET!!! " << endl;
		return false;
	}

	for (int i = 0;i < num_ships;i++) {
		char shipLet;
		char row, direction;
		int colnum;

		file >> shipLet >> row >> colnum >> direction;
		if (file.fail()) {
			cout << "Line " << i + 1 << "Wrong Format!" << endl;
			clearGrid(mainGrids, fleet);
			file.close();
			return false;
		}
		shipLet = makeCapital(shipLet);
		row = makeCapital(row);
		direction = makeCapital(direction);

		if (shipLet != fleet[i].letter) {
			cout << "Line " << i + 1 << "You entered wrong row letter! " << endl;
			clearGrid(mainGrids, fleet);
			file.close();
			return false;
		}
		if (colnum < 1 || colnum>10 || row > 'J' || row < 'A' || (direction != 'H' && direction != 'V')) {
			cout << "Line: " << i + 1 << "wrong row/column/direction!" << endl;
			clearGrid(mainGrids, fleet);
			file.close();
			return false;
		}
		int rownum = row - 'A';
		int col = colnum - 1;

		if (canPlace(mainGrids, rownum, col, fleet[i].length, direction)) {
			placeShip(mainGrids, fleet[i], rownum, col, direction);
		}
		else {
			cout << "Line: " << i + 1 << fleet[i].name << " goes outside the grid or overlaps" << endl;
			clearGrid(mainGrids, fleet);
			file.close();
			return false;
		}
	}

	file.close();
	return true;
}

//point 4: fire shot 
int fireShot(char board[BOARD_SIZE][BOARD_SIZE], char shots[BOARD_SIZE][BOARD_SIZE], Ship fleet[], int r, int c, int& shipIndex)
{
	shipIndex = -1;
	if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE)
		return INVALID;

	if (shots[r][c] != '~')
		return REPEATED;
	if (board[r][c] == '~')
	{
		shots[r][c] = 'O';
		board[r][c] = 'O';
		return MISS;
	}
	//hit: 
	for (int i = 0; i < num_ships; i++)
	{
		for (int j = 0; j < fleet[i].length; j++)
		{
			if (fleet[i].rows[j] == r && fleet[i].cols[j] == c)
			{
				shipIndex = i;
				fleet[i].hits++;
				break;
			}
		}
	}
	shots[r][c] = 'X';
	board[r][c] = 'X';
	if (shipIndex != -1 && fleet[shipIndex].hits == fleet[shipIndex].length)
		return SUNK;
	return HIT;
}
void showResult(int result, Ship fleet[], int shipIndex)
{
	switch (result)
	{
	case INVALID:  cout << "Invalid coordinates!" << endl; break;
	case REPEATED: cout << "Already fired at this position!" << endl; break;
	case MISS:     cout << "MISS!" << endl; break;
	case HIT:      cout << "HIT!" << endl; break;
	case SUNK:     cout << "HIT! " << fleet[shipIndex].name << " has been sunk!" << endl; break;
	}
}
int playerFire(char board[BOARD_SIZE][BOARD_SIZE], char shots[BOARD_SIZE][BOARD_SIZE], Ship fleet[])
{
	int shipIndex = -1;
	int result = 0;

	while (true)
	{

		//ask player and read wholeline
		string text = readLine("Enter cell to fire at (like b7) : ");

		int r = 0;
		int c = 0; //check the text and get the row and col
		if (!readCell(text, r, c)) {
			cout << "Invalid cell. Use A-J and 1-10, e.g. B7.\n";
			continue;	
		}
		result = fireShot(board, shots, fleet, r, c, shipIndex);
		showResult(result, fleet, shipIndex);

		if (result == REPEATED)
			continue;     // same cell again: ask once more, turn not used

		break;            // a real shot was fired, so the turn is over
	}
	return result;
}
// point 5 funtions: 
int findShip(Ship fleet[], int r, int c) {
		for (int i = 0; i < num_ships; i++)
		{
			for (int j = 0; j < fleet[i].length; j++)
			{
				if (fleet[i].rows[j] == r && fleet[i].cols[j] == c)
					return i;
			}
		}
		return -1;
	}
bool sunkShip(const Ship & ship){
		return ship.hits == ship.length;
	}
bool allSunk(Ship fleet[]){
		for (int i = 0; i < num_ships;i++)
		{
			if (!sunkShip(fleet[i]))
				return false;
		}
		return true;
	}
// Point 6: computer places its 5 ships randomly, hidden from the player
void placeComputerFleet(char compGrid[BOARD_SIZE][BOARD_SIZE], Ship compFleet[num_ships]) {
	clearGrid(compGrid, compFleet);				// empty board, fresh ships
	placeFleetRandomly(compGrid, compFleet);	// random valid placement
}
// point 7
void compHuntShot(char  shots[BOARD_SIZE][BOARD_SIZE], int& r, int& c)
{
	int tries = 0;
	do
	{
		r = rand() % BOARD_SIZE;
		c = rand() % BOARD_SIZE;
		tries++;
	} while (shots[r][c] != '~' || ((r + c) % 2 != 0 && tries < 200));
}
//stores the memory 
void compMemory(Computer& memory)
{
	memory.target = false;
	memory.first_row = -1;
	memory.first_col = -1;
	memory.last_row = -1;
	memory.last_col = -1;
	memory.direction = -1;
	memory.direction_row = 0;
	memory.direction_col = 0;
	memory.reversed = false;
	memory.adjTarget = 0;
}
bool targetStatus(char shots[BOARD_SIZE][BOARD_SIZE], int r, int c)
{
	if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE)
		return false;

	if (shots[r][c] != '~')
		return false;

	return true;
}
bool adjacentTarget(char shots[BOARD_SIZE][BOARD_SIZE], Computer& memory, int& r, int& c)
{
	int stepRow[4] = { -1, 1, 0, 0 };    // up, down, left, right
	int stepCol[4] = { 0, 0, -1, 1 };

	while (memory.adjTarget < 4)
	{
		int i = memory.adjTarget;
		memory.adjTarget++;

		int nr = memory.first_row + stepRow[i];
		int nc = memory.first_col + stepCol[i];

		if (targetStatus(shots, nr, nc))
		{
			r = nr;
			c = nc;
			memory.direction_row = stepRow[i];   // remember which way we are trying
			memory.direction_col = stepCol[i];
			return true;
		}
	}
	return false;       // will return false if no neighbour left

}
bool lineTarget(char shots[BOARD_SIZE][BOARD_SIZE], Computer& memory, int& r, int& c)
{
	int lr = memory.last_row + memory.direction_row;
	int lc = memory.last_col + memory.direction_col;

	if (targetStatus(shots, lr, lc))
	{
		r = lr;
		c = lc;
		return true;
	}
	return false;
}
bool reverseLine(Computer& memory)
{
	if (memory.reversed)
		return false;
	if (memory.direction_row == 0 && memory.direction_col == 0)
		return false;
	memory.direction_row = -memory.direction_row;
	memory.direction_col = -memory.direction_col;
	memory.last_row = memory.first_row;
	memory.last_col = memory.first_col;
	memory.reversed = true;
	return true;

}
int computerTurn(char playerBoard[BOARD_SIZE][BOARD_SIZE], char compShots[BOARD_SIZE][BOARD_SIZE], Ship playerFleet[], Computer& memory, int& r, int& c, int& shipIndex)
{
	bool found = false;

	if (!memory.target)
	{
		compHuntShot(compShots, r, c);
		found = true;
	}
	else if (memory.direction == -1)
	{
		found = adjacentTarget(compShots, memory, r, c);
	}
	else
	{
		found = lineTarget(compShots, memory, r, c);
		if (!found && reverseLine(memory))     // edge or miss
			found = lineTarget(compShots, memory, r, c);
	}

	if (!found)
	{
		compMemory(memory);
		compHuntShot(compShots, r, c);
	}

	int result = fireShot(playerBoard, compShots, playerFleet, r, c, shipIndex);

	if (result == SUNK)
	{
		compMemory(memory);
	}
	else if (result == HIT)
	{
		if (!memory.target)
		{
			memory.target = true;
			memory.first_row = r;
			memory.first_col = c;
			memory.adjTarget = 0;
			memory.direction = -1;
		}
		else if (memory.direction == -1)
		{
			memory.direction = 1;      // direction of row and col set by adjacent target
		}
		memory.last_row = r;
		memory.last_col = c;
	}
	else if (result == MISS && memory.target && memory.direction != -1)
	{
		reverseLine(memory);
	}

	return result;
}
//point 8:
// it shows shots, hits and accuracy 
void displayStats(int pShots, int pHits, int cShots, int cHits)
{
	double pAcc = 0.0;
	double cAcc = 0.0;

	if (pShots > 0)
		pAcc = pHits * 100.0 / pShots;
	if (cShots > 0)
		cAcc = cHits * 100.0 / cShots;

	cout << "\n========== GAME STATISTICS ==========\n";
	cout << left << setw(12) << "" << setw(8) << "Shots" << setw(8) << "Hits" << "Accuracy\n";
	cout << fixed << setprecision(1);
	cout << left << setw(12) << "You" << setw(8) << pShots << setw(8) << pHits << pAcc << "%\n";
	cout << left << setw(12) << "Computer" << setw(8) << cShots << setw(8) << cHits << cAcc << "%\n";
	cout.unsetf(ios::fixed);
	cout << right;
}
//point 9
void saveGrid(ofstream& out, char grid[BOARD_SIZE][BOARD_SIZE]) {
	for (int i = 0;i < BOARD_SIZE;i++) {
		for (int j = 0;j < BOARD_SIZE;j++) {
			out << grid[i][j] << ' ';
		}
		out << '\n';
	}
}
void loadGrid(ifstream& in, char grid[BOARD_SIZE][BOARD_SIZE]) {
	for (int i = 0;i < BOARD_SIZE;i++) {
		for(int j=0;j<BOARD_SIZE;j++){
			in >> grid[i][j];
		}
	}
}
void saveFleetData(ofstream& out, Ship fleet[num_ships]) {
	for (int i = 0;i < num_ships;i++) {
		out << fleet[i].hits << '\n';
		for (int j = 0; j < 5; j++)
			out << fleet[i].rows[j] << ' ' << fleet[i].cols[j] << '\n';
	}
}
void loadFleetData(ifstream& in, Ship fleet[num_ships]) {
	for (int i = 0;i < num_ships;i++) {
		in >> fleet[i].hits;
		for (int j = 0;j < 5;j++)
			in >> fleet[i].rows[j] >> fleet[i].cols[j];
	}
}
void saveMemory(ofstream& out, const Computer& memory) {
	out << (memory.target ? 1 : 0) << ' '
		<< memory.first_row << ' ' << memory.first_col << ' '
		<< memory.last_row << ' ' << memory.last_col << ' '
		<< memory.direction << ' '
		<< memory.direction_row << ' ' << memory.direction_col << ' '
		<< (memory.reversed ? 1 : 0) << ' '
		<< memory.adjTarget << '\n';
}
void loadMemory(ifstream& in, Computer& memory) {
	int target, reversed;
	in >> target >> memory.first_row >> memory.first_col
		>> memory.last_row >> memory.last_col
		>> memory.direction
		>> memory.direction_row >> memory.direction_col
		>> reversed >> memory.adjTarget;
	memory.target = (target == 1);
	memory.reversed = (reversed == 1);
}
bool saveGame(string filename, char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE], char compMainGrid[BOARD_SIZE][BOARD_SIZE], char compFireGrid[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships], Ship compFleet[num_ships], Computer& memory, int pShots, int pHits, int cShots, int cHits, bool playerTurn) {
	ofstream out(filename);
	if (!out) {
		cout << "File is not opened!!!!" << endl;
		return false;
	}
	saveGrid(out, mainGrid);
	saveGrid(out, fireGrid);
	saveGrid(out, compMainGrid);
	saveGrid(out, compFireGrid);
	saveFleetData(out, fleet);
	saveFleetData(out, compFleet);
	saveMemory(out, memory);
	out << pShots << ' ' << pHits << ' ' << cShots << ' ' << cHits << '\n';
	out << (playerTurn ? 1 : 0) << endl;
	out.close();
	return true;

}
bool loadGame(string filename, char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE],char compMainGrid[BOARD_SIZE][BOARD_SIZE], char compFireGrid[BOARD_SIZE][BOARD_SIZE],Ship fleet[num_ships], Ship compFleet[num_ships], Computer& memory,int& pShots, int& pHits, int& cShots, int& cHits, bool& playerTurn){
	ifstream in(filename);
	if (!in) {
		cout << "File is not opened!!!!" << endl;
		return false;
	}
	loadGrid(in, mainGrid);
	loadGrid(in, fireGrid);
	loadGrid(in, compMainGrid);
	loadGrid(in, compFireGrid);
	loadFleetData(in, fleet);
	loadFleetData(in, compFleet);
	loadMemory(in, memory);
	in >> pShots >> pHits >> cShots >> cHits;

	int turn;
	in >> turn;
	playerTurn = (turn == 1);
	bool ok = !in.fail();
	in.close();
	return ok;
}
//point 10
void initGame(char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE],	char compMainGrid[BOARD_SIZE][BOARD_SIZE], char compFireGrid[BOARD_SIZE][BOARD_SIZE],Ship fleet[num_ships], Ship compFleet[num_ships], Computer& memory){
	for (int i = 0; i < BOARD_SIZE; i++)
		for (int j = 0; j < BOARD_SIZE; j++)
		{
			mainGrid[i][j] = '~';
			fireGrid[i][j] = '~';
			compMainGrid[i][j] = '~';
			compFireGrid[i][j] = '~';
		}
	createFleet(fleet);
	createFleet(compFleet);
	compMemory(memory);
}
void showHelp()
{
	cout << "\n========== HELP ==========\n";
	cout << "Goal: sink all 5 enemy ships before the computer sinks yours.\n";
	cout << "Ships: Carrier(5) Battleship(4) Rocket(3) Submarine(3) Destroyer(2)\n";
	cout << "Placing: give a row letter (A-J), column (1-10) and direction (H or V).\n";
	cout << "Firing: type a cell like B7. You can type it in small or capital letters.\n";
	cout << "Symbols: ~ water, O miss, X hit, letters are your ships.\n";
	cout << "Saving: before each of your turns you can save and quit.\n";
	cout << "==========================\n";
}
int mainMenu(){
	int choice = 0;
	while (true)
	{
		cout << "\n===== BATTLESHIP =====" << endl;
		cout << "1. New game" << endl;
		cout << "2. Load saved game" << endl;
		cout << "3. Help" << endl;
		cout << "4. Quit" << endl;

		string text = readLine("Enter choice (1-4): ");
		if (textToNumber(text, choice) && choice >= 1 && choice <= 4)
			return choice;
		cout << "Invalid choice! Please enter a number from 1 to 4." << endl;
	}
}
bool choosePlacement(char mainGrid[BOARD_SIZE][BOARD_SIZE], char fireGrid[BOARD_SIZE][BOARD_SIZE], Ship fleet[num_ships]){
	int choice = 0;
	while (true)
	{
		cout << "How do you want to place your ships?" << endl;
		cout << "1. Place ships manually" << endl;
		cout << "2. Place ships randomly" << endl;
		cout << "3. Load ships from fleet.txt" << endl;
		cout << "4. Back to main menu" << endl;

		string text = readLine("Enter choice (1-4): ");
		if (!textToNumber(text, choice) || choice < 1 || choice > 4) {
			cout << "Invalid choice! Please enter a number from 1 to 4." << endl;
			continue;
		}
		if (choice == 1) {
			placeFleetmanually(mainGrid, fireGrid, fleet);
			return true;
		}
		else if (choice == 2) {
			placeFleetRandomly(mainGrid, fleet);
			return true;
		}
		else if (choice == 3) {
			if (loadFleet(mainGrid, fleet, "fleet.txt"))
				return true;
			cout << "Try again!" << endl;
		}
		else
			return false;
	}
}

// Counts the ships that are not sunk yet
int shipsLeft(Ship fleet[])
{
	int count = 0;
	for (int i = 0; i < num_ships; i++)
		if (!sunkShip(fleet[i]))
			count++;
	return count;
}