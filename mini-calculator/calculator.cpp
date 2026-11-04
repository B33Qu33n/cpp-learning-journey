//calculator.cpp
// 1.Create a new C++ file named calculator.cpp.
// 2.Include the necessary libraries.
// 3.Create variables for the two numbers and chosen operator.
// 4.Display a welcome message.
// 5.Ask the user to enter the first number.
// 6.Ask the user to enter the second number.
// 7.Ask the user to choose an operation.
// 8.Use a switch statement or if/else statements to select the operation.
// 9.Calculate and display the result.
// 10.Handle division by zero.
// 11.Handle invalid operators.
// 12.Compile and test all four operations.
// 13.Test division by zero and an invalid operator.
// 14.Commit the completed project to GitHub.

#include <iostream>
using namespace std; 

//Welcome message
void welcomeMessage(){
cout << "Hello! I am Simple Calculator!" << endl;
}

//variables
double firstN;
double secondN;
int userChoice;
double solution;  


//Calculating
void calculating(){
cout << "Which of the following would you like me to perform: " << endl; 
cout << "Addition (1) \nSubtraction (2) \nMultiplecation (3) \nDivision (4)" << endl; 
cout << "\nPerform: ";
cin >> userChoice; 

if(userChoice == 1){
solution = firstN + secondN; 
cout << solution; 
}else if (userChoice == 2){
solution = firstN - secondN; 
cout << solution; 
}else if(userChoice == 3){
solution = firstN * secondN; 
cout << solution;
}else if(userChoice == 4){
solution = firstN / secondN; 
if(secondN == 0){
cout << "Error: Cannot divide by zero!" << endl;
}else{
cout << solution; 
}
}
}


int main(){
welcomeMessage(); 
cout << "Enter 1st Number: "; 
cin >> firstN; 
cout << "Enter 2nd Number: ";
cin >> secondN;
calculating();
return 0; 
}
