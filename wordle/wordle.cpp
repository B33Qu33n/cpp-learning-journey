//wordle.cpp
//create a wordle game

//STEPS

//UPLOAD WORD FILES IMMEDIATELY: Complete
//--> BOARD <--
//Create Board (Must be separate from presenting the board so a new one is made each time): Complete
// - will have to repeat since it isnt a function anymore: Complete
//Function | Present Board: Complete 
//Function | Rules: Complete
//  - Create Rules: Complete
//  - Display Rules: Complete 
//Function | Player Moves
// - enter the players name and save it: Complete 
// - Display attempts remaining (ESTABLISH HERE that it starts at 6): Complete
//  -ex: Player: You have # turns remaining: Complete
// - player enters a word (use a character variable for each letter): Complete
// -Saves player moves (return): Complete
//Function | Update Board: Complete
// - Establish X, +, -  with if/else(fav), switch, or for statements: Complete 
// - Choose which one to replace the X (or not) with: Complete
//While | around every function above in int main (or do-while, I havent decided yet): Complete
// - while turns left is greater than or equal to 1: Complete
// - number of turns moves down: Complete
// - continue this sequence: Complete
//Function | Play Again
// - ask user if they want to play again 
//  - char Y and N 
// - if else statement for yes and no 
//  - yes runs it back (MAKE SURE ITS A NEW WORD EACH TIME)
//  - no... FINISH HIM mortal kombat style 
// (if feeling generous give them optional concession which is not required for the assignment... and I'm never generous :D) 


//--> Actual Program Run <-- 
//1. Create fresh Board
//2. Random word generator from provides csv files
//3. Present Rules and the Board 
//4. Ask for the character
//5. Ask for the slot
//6. Slot remains X, Shows + (correct letter and placement), or Shows - (correct letter, wrong placement)
//7. Win Loss sequence

//Lovely headers
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include <cctype>

using namespace std; 


//vectors that I'll probably need (contain all the words)
vector<string> wordBank;
vector<string> validWords; 

//FUNCTIONS HERE 

//UPLOADING THE WORDS LIST 
// --> The PRE-STEPS <-- (before the main algorithm)

void readWords(string filename) {

ifstream file(filename);

if(!file.is_open()){
cout << "Error: Could not open file" << endl; 
return; 
}

string line; 

while (getline(file, line)){

if (filename == "Words Case/word-bank.csv") {

wordBank.push_back(line);

} else if (filename == "Words Case/valid-words.csv"){ //no idea why we were given two of these?

validWords.push_back(line);


}
}

}

//String Function (identification of a not purple function)

string pickWord(vector<string> wordBank){

random_device rd;
mt19937 gen(rd());
uniform_int_distribution<int> distribution(0, wordBank.size() - 1);

if (wordBank.empty()) {
cout << "Error: Word bank is empty!" << endl;
return "";
}

return wordBank[distribution(gen)];//generates random word from the word bank
}

//1. Make the Board
char board[2][6] = {  //creates a 2x6 matrix
{'-','-','-','-','-','-'}, //dashes for letter characters
{'X','X','X','X','X','X'}, //x's to validate input 
};


//2. Present the Board
void presentBoard(){

cout << "\n"; //Gives me that extra space I like before jumping into a game

for (int row = 0; row < 2; ++row){
for (int col = 0; col < 5; ++col){ 
cout << board[row][col] << ' ';
}
cout << "\n"; 
}
}

//3. Make the Rules / Welcome Message
string makeRules (){

//player name
string playerName; 

cout << "========= LETS PLAY WORDLE ========="; 
cout << "\nYou have 6 attempts to guess a five letter word!";
cout << "\nX means INCORRECT letter and placement";
cout << "\n+ means CORRECT letter and placement";
cout << "\n- meand CORRECT letter and INCORRECT placement";
cout << "\nNote that letters must be entered LOWERCASE or the game will END"<< endl; 

//asking for the name
cout << "\nWho will be playing WORDLE today: ";
cin >> playerName; 

cout << "\n========= WORDLE =========" << endl; 

return playerName; 
}

//4. Player Moves
string playerMoves(string playerName, int turnsLeft){

string input;

cout << playerName << ": You have " << turnsLeft
<< " turns remaining" << endl;

do {
cout << "Type in a five-letter word: ";
cin >> input;

//bypasses capitalization
for (int i = 0; i < input.length(); i++) {
    input[i] = tolower(input[i]);
}

if (input.length() != 5) {
cout << "Please enter exactly five letters." << endl;
}

} while (input.length() != 5);

return input;
}
//5. Update the Board
void updateBoard(char letter1, char letter2, char letter3, char letter4, char letter5, string playerGuess, string mysteryWord){

//FIRST ROW UPDATE
for (int row = 0; row < 1; ++row) { 
board[row][0] = letter1;
board[row][1] = letter2;
board[row][2] = letter3;
board[row][3] = letter4;
board[row][4] = letter5;
}

//SECOND ROW UPDATE

//slot 1
if (playerGuess[0] == mysteryWord[0]) {
board[1][0] = '+';

}else if (mysteryWord.find(playerGuess[0]) != string::npos) { //Does this letter exist anywhere in the mystery word?
board[1][0] = '-';

}else {
board[1][0] = 'X';
}

//slot 2
if (playerGuess[1] == mysteryWord[1]) {
board[1][1] = '+';

}else if (mysteryWord.find(playerGuess[1]) != string::npos) {
board[1][1] = '-';

}else {
board[1][1] = 'X';
}

//slot 3
if (playerGuess[2] == mysteryWord[2]) {
board[1][2] = '+';

}else if (mysteryWord.find(playerGuess[2]) != string::npos) {
board[1][2] = '-';

}else {
board[1][2] = 'X';
}

//slot 4
if (playerGuess[3] == mysteryWord[3]) {
board[1][3] = '+';

}else if (mysteryWord.find(playerGuess[3]) != string::npos) {
board[1][3] = '-';

}else {
board[1][3] = 'X';
}

if (playerGuess[4] == mysteryWord[4]) {
board[1][4] = '+';

}else if (mysteryWord.find(playerGuess[4]) != string::npos) {
board[1][4] = '-';

}else {
board[1][4] = 'X';
}

}

//6. Check for win
bool checkWin(int turnsLeft){

for (int col = 0; col < 5; col++) {
if (board[1][col] != '+') {
return false;
}
}

return true;

}


//7. Win and Loss functions

void winSequence(string mysteryWord, string playerName){

cout << "\n========= WORDLE WIN  =========";
cout << "\nCongrats " << playerName << "! You Won!";
cout << "\nMystery Word: " << mysteryWord << endl;
}

void lossSequence(string mysteryWord, string playerName){
cout << "\n========= WORDLE LOSS  =========";
cout << "\nYou ran out of turns!";
cout << "\nBetter luck next time " << playerName;  
cout << "\nMystery Word: " << mysteryWord << endl; 
}

//8. Reset Board
void resetBoard(){


//Reset the first row
for (int col = 0; col < 5; col++) {
board[0][col] = '-';
}

//Reset the second row
for (int col = 0; col < 5; col++) {
board[1][col] = 'X';
}

}

//9. Play Again?
bool playAgain(char redoSelect){

cout << "\nPlay again? (Y or N): "; 
cin >> redoSelect; 

if (redoSelect == 'Y'){
return true; 

} else if (redoSelect == 'N'){
cout << "Game(s) Over";
return false; 
}

return false; 
}



//Main Sequence 
int main (){
char redoSelect; 

do{

//fresh board
resetBoard();

bool win = false;
int turnsLeft = 6;

//reading the words list
readWords("Words Case/valid-words.csv"); 
readWords("Words Case/word-bank.csv");

//pick random word
string mysteryWord = pickWord(wordBank);

//display rules
string playerName = makeRules();

presentBoard();

//game and win Conditions
while (win == false && turnsLeft > 0) {

string playerGuess = playerMoves(playerName, turnsLeft);

updateBoard(playerGuess[0], playerGuess[1], playerGuess[2], playerGuess[3], playerGuess[4], playerGuess , mysteryWord);

presentBoard();

win = checkWin(turnsLeft);

//no win? decrease a turn
if (win == false) {
turnsLeft--;
}

} 

//Win or a loss?
if (turnsLeft > 0){

winSequence(mysteryWord, playerName); 

} else {

lossSequence(mysteryWord, playerName);

} 
}while (playAgain(redoSelect) == true);

return 0; 

}
