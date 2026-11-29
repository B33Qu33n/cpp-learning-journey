//connectfour.cpp
// 1. Create a new C++ file named connectfour.cpp.
// 2. Include the necessary libraries.
// 3. Declare the variables needed for the game.
// 4. Create a 6x7 game board using a two-dimensional character array.
// 5. Display a welcome message and explain the game rules.
// 6. Ask both players to enter their names.
// 7. Display the game board.
// 8. Set Player 1 (X) as the starting player.
// 9. Ask the current player to select a column for their piece.
// 10. Allow a player to concede the game by entering 0.
// 11. Check that the selected column is valid and not full.
// 12. Place the player's piece in the lowest available space.
// 13. Display the updated game board.
// 14. Check for four consecutive pieces horizontally, vertically, and diagonally.
// 15. Announce the winner when a player connects four pieces.
// 16. Announce the opposing player's victory if a player concedes.
// 17. Alternate turns between the two players.
// 18. Ask whether the players would like to play again.
// 19. Reset the board and game variables before starting a new game.
// 20. Compile and test the game, including wins in all directions.
// 21. Test full columns, invalid input, and player concession.
// 22. Commit the completed project to GitHub.


//Plan: 
//1. Ask and Recieve Players Names
//2. Present the Rules
//3. Create the Board
//4. Present the Board 
//5. Player Moves (including the condede option which counts as a loss)
//6. Switch Players
//7. Count the Numbers of Each Turn
//8. Update the Board
//9. Check Win
//10. Win Sequence
//11. Option to Play the Game Over Again (Y or N)
//If not:  "Game(s) Over"
 

#include <iostream>
#include <string>

using namespace std; 

//A few stringy strings
string player1; 
string player2; 

//Variables
int row;
int col; 
int turn; 

//Character(s)
char currentPlayer; 
char redoSelect; 

//Our lovely Bool Variables 
bool win; 
bool concede; 

//1. Function to Recieve the Players' Names 
void playerNames(){
cout << "Player 1 (X), enter your name: "; 
cin >> player1; 
cout << "Player 2 (O), enter your name: "; 
cin >> player2; 

}

//2. Present the Rules
void presentRules(){
cout << "When asked for a column number, you may enter 0 to concede the game." << endl;
}

//3. Create the Board
char board[7][8] = {
{' ','1','2','3','4','5','6','7'},
{'6','-','-','-','-','-','-','-'},
{'5','-','-','-','-','-','-','-'},
{'4','-','-','-','-','-','-','-'},
{'3','-','-','-','-','-','-','-'},
{'2','-','-','-','-','-','-','-'},
{'1','-','-','-','-','-','-','-'}
}; 

//4. Present the Board
void presentBoard(){
for (int row = 0; row < 7; ++row){
for (int col = 0; col < 8; ++col){ 
cout << board[row][col] << ' ';
}
cout << "\n"; 
}
}

//5. Player Moves
void playerMoves(){
if(currentPlayer == 'X'){

cout << player1 << "(X) enter column to place a piece: ";
} else {
cout << player2 << "(O) enter column to place a piece: ";  
}
cin >> col;
cout << "After turn " << turn << ":" << endl;

turn++;
if (col == 0){
concede = true; 
return;
}
}
//6. Switch Players
void switchPlayers(){
if (currentPlayer == 'X'){
currentPlayer = 'O';
} else {
currentPlayer = 'X';
}
}

//8. Update the Board

void updateBoard() {
for (int row = 6; row >= 1; --row) { //conditions: start at the bottom row, when one is occupied move up as long as it doesnt move above 1, count down not up
if (board[row][col] == '-') {
board[row][col] = currentPlayer;
return;
}
}

    cout << "That column is full! Choose another column." << endl;
}
//9. Check Win
bool checkWin(){

//check horizontal
for (int row = 1; row <= 6; ++row){

for (int col = 1; col <= 4; ++col){

if (board[row][col] == currentPlayer &&
board[row][col + 1] == currentPlayer &&
board[row][col + 2] == currentPlayer &&
board[row][col + 3] == currentPlayer){

return true;
}
}
}

//check vertical
for (int row = 1; row <= 3; ++row) {

for (int col = 1; col <= 7; ++col) {

if (board[row][col] == currentPlayer &&
board[row + 1][col] == currentPlayer &&
board[row + 2][col] == currentPlayer &&
board[row + 3][col] == currentPlayer) {

return true;
}
}
}

//check diagonal increasing
for (int row = 1; row <= 3; ++row) {

for (int col = 1; col <= 4; ++col) {

if (board[row][col] == currentPlayer &&
board[row + 1][col + 1] == currentPlayer &&
board[row + 2][col + 2] == currentPlayer &&
board[row + 3][col + 3] == currentPlayer) {

return true;
}
}
}

//check diagonal decreasing
for (int row = 1; row <= 3; ++row) {

for (int col = 4; col <= 7; ++col) {

if (board[row][col] == currentPlayer &&
board[row + 1][col - 1] == currentPlayer &&
board[row + 2][col - 2] == currentPlayer &&
board[row + 3][col - 3] == currentPlayer) {

return true;
}
}
}return false; 
}

//10.Win Sequence

void winSequence(){
if (currentPlayer == 'X') {
cout << player1 << " (X) Won!" << endl;

}else{
cout << player2 << " (O) Won!" << endl;
}
}

//11. Reset Board
void resetBoard(){
for (row = 1; row <= 6; ++row) {

for (col = 1; col <=7; ++col){
board [row][col] = '-';
}
}

}

//12. Play Again?
bool playAgain(){

cout << "Play again? (Y or N): "; 
cin >> redoSelect; 

if (redoSelect == 'Y'){
return true; 

} else if (redoSelect == 'N'){
cout << "Game(s) Over";
return false; 
}

return false; 
}

//Main Function
int main (){

do{

//fresh Board
resetBoard(); 

currentPlayer = 'X'; 
turn = 1; 
win = false; 
concede = false; 

playerNames(); 
presentRules(); 
presentBoard(); 

while (win == false && concede == false){
playerMoves(); 
updateBoard();
presentBoard();
win = checkWin();
if (win == false){ //Is there a better way to do this -_- , Feels like a hassle to put or plain uneccessary
switchPlayers();
}
}

winSequence();

} while (playAgain() == true);


return 0;
}
