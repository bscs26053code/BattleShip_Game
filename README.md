# **Battleship**

A simple console Battleship game written in C++. You play against the computer. Each side hides five ships on a 10 x 10 grid, and you take turns firing until one fleet is gone.

Made by Hafiz Muhammad Fahad Fiaz and Irha Farooq.

## **What it can do**

* Place your ships by hand, randomly, or load them from a file.  
* The computer places its ships at random and keeps them hidden.  
* After a hit, the computer searches around that spot until the ship sinks.  
* If you hit, you get another shot. The computer does too.  
* Save during your turn and load the game later.  
* At the end, it shows shots, hits and accuracy for both sides.

## **How to run**

Keep all the files into one main folder after cloning the project mainly `fleet.txt` in the folder you run the game from. The save file, `savegame.txt`, is made in the same folder when you save.

## **Main menu**

1. New game  
2. Load saved game  
3. Help  
4. Quit

## **Placing your ships**

After New game, choose how to place your ships:

1. Place ships manually  
2. Place ships randomly  
3. Load ships from fleet.txt  
4. Back to main menu

For manual placement, type:

* a row letter from A to J  
* a column number from 1 to 10  
* a direction: H for across (to the right), or V for down

Ships cannot go off the grid or overlap each other.

The ships are:

* Carrier, letter C, 5 cells  
* Battleship, letter B, 4 cells  
* Rocket, letter R, 3 cells  
* Submarine, letter S, 3 cells  
* Destroyer, letter D, 2 cells

## **Firing**

Type a cell like B7 or j10. Spaces and small letters are fine.

* If you miss, your turn ends.  
* If you hit, you go again.  
* If the cell is invalid, or you already fired there, you are asked again and your turn is not used.

Press Enter to move on after each result. Then it is the computer's turn.

## **Saving and loading**

At the start of each of your turns, the game asks "Save and Quit? (y/n)".

* Type y to save and close the game.  
* Type n to keep playing.

To continue later, choose Load saved game from the main menu.

## **Reading the screen**

The left grid is your fleet. Your ship letters are shown there. An X means the computer hit one of your ships. An O means the computer missed.

The right grid shows where you have fired. The computer's ships stay hidden until the end.

Colours:

* Blue is water.  
* Beige is your ship.  
* Red is a hit.  
* Light grey is a miss.

When the game ends, the computer's fleet is shown.

## **The fleet.txt file**

Each line is one ship, in this order: Carrier, Battleship, Rocket, Submarine, Destroyer. Each line has the ship letter, the row letter, the column number and the direction.

`C A 1 H`  
`B C 1 H`  
`R E 1 H`  
`S G 1 H`  
`D I 1 H`

If a line is wrong, or a ship goes off the grid or overlaps another, the file is rejected. The game tells you which line is wrong and takes you back to the placement menu.

## **How the computer plays**

The computer fires at random cells and never repeats one. After a hit, it tries the cells next to it. Once it has two hits in a line, it knows the direction and follows the line. If it reaches the end, it turns around and tries the other side. When a ship sinks, it goes back to firing at random.

## **Project files**

All the code is in `.cpp` file.

## **Known limits**

* The board is always 10 x 10\.  
* Loading only checks that the save file can be read. A save file edited by hand could cause odd results.  
* Clearing the screen uses `cls`, which works on Windows only.

## 

## **Additions**

We only add colours in our code,ship counter which shows number of ships at every turn after getting a hit of both users,smart hunting by targeting in cross after a successful hit.