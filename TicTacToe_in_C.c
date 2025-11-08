#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void introduction();
void manual();
void printBoard(char player1[], char player2[], int player1wins, int player2wins);
void resetBoard();
int checkWin();
void printWinner1(int winner, char player1[]);
void printWinner2(int result, int player, char player1[], char player2[], int *player1wins, int *player2wins);
void playerMove(char player1[]);
void computerMove();
void playAgain(int *player1wins, int *player2wins);
void clearBuffer();

// Global variables
char square[10] = {'o', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
int player1wins = 0, player2wins = 0;
int result = -1, winner = 0, player = 1, option; 
char mark, choice;

// Main function
int main() {
    char player1[100], player2[100];

    system("clear");
    printf("\033[1;31mWelcome to the game of Tic Tac Toe!\033[0m\n\n");

    int restartGame = 1;

    // Main game loop
    while (restartGame) {

        introduction();

        switch (option) {
            case 3:
                manual();
                break;
            case 2:
                resetBoard();
                printf("\nPlayer 1, please enter your name: ");
                scanf("%s", player1);
                clearBuffer();
                printf("Player 2, please enter your name: ");
                scanf("%s", player2);
                clearBuffer();

                do {
                    do {
                        printBoard(player1, player2, player1wins, player2wins);
                        player = (player % 2) ? 1 : 2;
                        printf("%s, enter your move (1-9): ", (player == 1) ? player1 : player2);
                        int choice;    // Change the type of choice to int
                        
                        
                        if (scanf("%d", &choice) == 1) {
                            mark = (player == 1) ? 'X' : 'O';
                                
                            if (choice >= 1 && choice <= 9 && square[choice] == '0' + choice) {
                                square[choice] = mark;
                            } else {
                                printf("\033[1;33mInvalid option!\033[0m Please enter a number between 1 and 9 that has not already been picked.\n");
                                player--;
                            }
                        } else {
                            printf("\033[1;33mInvalid option!\033[0m Please enter a number between 1 and 9.\n");
                            player--;
                        }
                        player++;


                        clearBuffer();
                    
                    } while (result == -1);

                    printWinner2(result, player, player1, player2, &player1wins, &player2wins);

                    // Reset the board for the next game
                    resetBoard();

                } while (player1wins < 10 && player2wins < 10);

                printf("\n\033[1;34mGame Over\033[0m\n");
                printf("%s wins: %d\n", player1, player1wins);
                printf("%s wins: %d\n", player2, player2wins);
                
                // Ask if the user wants to play again
                playAgain(&player1wins, &player2wins);

                break;
            
            case 1:
                resetBoard();
                printf("\nEnter your name: ");
                scanf("%s", player1);
                clearBuffer();

                do {
                    do {
                        printBoard(player1, "Computer", player1wins, player2wins);
                        playerMove(player1);
                        result = checkWin();
                        if (result == 1) {
                            winner = 1;
                            break;
                        }
                        if (result == 0) {
                            winner = 0;
                            break;
                        }
                        computerMove();
                        result = checkWin();
                        if (result == 1) {
                            winner = 2;
                            break;
                        }
                        if (result == 0) {
                            winner = 0;
                            break;
                        }
                    } while (result == -1);

                    printWinner1(winner, player1);

                    // Reset the board for the next game
                    resetBoard();
                } while (player1wins < 10 && player2wins < 10);

                printf("\n\033[1;34mGame Over\033[0m\n");
                printf("%s wins: %d\n", player1, player1wins);
                printf("Computer wins: %d\n", player2wins);

                // Ask if the user wants to play again
                playAgain(&player1wins, &player2wins);

                break;
        }
    }
    printf("\033[1;32mThanks for playing!\033[0m\n");
    return 0;
}

// Function to display introduction and get user input
void introduction() {
    printf("\033[1mPress '1' if you would like to play against the computer, '2' if you would like to play against a friend, or '3' to read the rules of the game: \033[0m");

    do {
        if (scanf(" %d", &option) == 1) {
            clearBuffer();
            if (!((option == 1) || (option == 2) || (option == 3))) {
                printf("\033[1;33mInvalid input.\033[0m Please enter the number '1', the number '2' or the number '3': ");
            } else {
                break;  // Exit the loop if the input is valid
            }
        } else {
            printf("\033[1;33mInvalid input.\033[0m Please enter the number '1', the number '2' or the number '3': ");
            clearBuffer();
        }
    } while (1);
}

// Function to display game rules
void manual() {
    system("clear");
    printf("\t\t\033[31m⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽⎽\n"
           "\t\t⸾ Rules for Tic Tac Toe ⸾\n"
           "\t\t⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺⎺\033[0m\n"
           "1. The game is played on a grid that's 3 squares by 3 squares.\n"
           "2. You are '\033[1;32mX\033[0m', your friend (or the computer) is '\033[1;34mO\033[0m'. Players take turns putting their marks in empty squares.\n"
           "3. The first player to get 3 of her marks in a row (up, down, across, or diagonally) is the winner.\n"
           "4. When all 9 squares are full, the game is over. If no player has 3 marks in a row, the game ends in a tie.\n"
           "5. First one to reach 10 wins is the winner.\n"
           "6. Take note that when asked for a move, only the first number that you enter will be taken into account.\n"
           "Good luck!\n\n");

    printf("Press 'Enter' to continue: ");
    getchar();
    system("clear");
}

// Function to display the Tic Tac Toe board
void printBoard(char player1[], char player2[], int player1wins, int player2wins) {
    printf("\n\n\t \033[1;31mTic Tac Toe\033[0m\n\n");
    printf("%s (\033[1;32mX\033[0m) - %s (\033[1;34mO\033[0m) \n\n", player1, player2);
    printf("\033[1;34mScore: %s  %d   -   %d  %s\033[0m\n\n", player1, player1wins, player2wins, player2);
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", square[1], square[2], square[3]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", square[4], square[5], square[6]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", square[7], square[8], square[9]);
    printf("     |     |     \n");
}

// Function to reset the Tic Tac Toe board
void resetBoard() {
    for (int k = 1; k < 10; k++) {
        square[k] = '0' + k;
    }
}

// Function to check if a player has won or if it's a tie
int checkWin() {
    if(square[1] == square[2] && square[2] == square[3])
        return 1;
    else if (square[4] == square[5] && square[5] == square[6])
        return 1;
    else if(square[7] == square[8] && square[8] == square[9])
        return 1;
    else if(square[1] == square[4] && square[4] == square[7])
        return 1;
    else if(square[2] == square[5] && square[5] == square[8])
        return 1;
    else if(square[3] == square[6] && square[6] == square[9])
        return 1;
    else if(square[1] == square[5] && square[5] == square[9])
        return 1;
    else if(square[3] == square[5] && square[5] == square[7])
        return 1;
    else if(square[1] != '1' && square[2] != '2' && square[3] != '3' && square[4] !='4' && square[5] != '5' && square[6] != '6' && square[7] != '7' && square[8] != '8' && square[9] != '9')
        return 0;
    else 
        return -1;    
}

// Function to print the winner for a game played against the computer
void printWinner1(int winner, char player1[]) {
   printBoard(player1, "Computer", player1wins, player2wins);
   if (winner == 1) {
      printf("\033[1;32m==>Congratulations %s! You win!\033[0m\n", player1);
      player1wins++;
   } else if (winner == 2) {
      printf("\033[1;31m==>Sorry %s, you lose. Better luck next time!\033[0m\n", player1);
      player2wins++;
   } else if (winner == 0) {
      printf("\033[1;34m==>It's a tie! Good game.\033[0m\n");
   }
}

// Function to print the winner for a game played against a friend
void printWinner2(int result, int player, char player1[], char player2[], int *player1wins, int *player2wins) {
    if (result == 1) {
        printf("\033[1;32m==>Congratulations %s! You win.\033[0m\n", (player == 2) ? player1 : player2);

        // Update the score
        if (player == 2) {
            (*player1wins)++;
        } else {
            (*player2wins)++;
        }
    } else {
        printf("\033[1;34m==>It's a tie! Good game.\033[0m\n");
    }
}

// Function for a player to make a move
void playerMove(char player1[]) {
    do {
        printf("%s, enter your move (1-9): ", player1);
        if (scanf("%hhd", &choice) == 1) {
            mark = 'X';  // Always set the mark to 'X' for the player

            if (choice >= 1 && choice <= 9 && square[choice] == '0' + choice) {
                square[choice] = mark;
                break;
            } else {
                if (choice < 1 || choice > 9) {
                    printf("\033[1;31mInvalid option!\033[0m Please enter a number between 1 and 9.\n");
                } else {
                    printf("\033[1;31mInvalid option!\033[0m The chosen square is already taken. Please choose another.\n");
                }
            }
        } else {
            printf("\033[1;31mInvalid option!\033[0m Please enter a number between 1 and 9.\n");
            clearBuffer();
        }
    } while (1);
}

// Function for the computer to make a move
void computerMove() {
   int move;
   printf("Computer is making a move...\n");
   srand(time(NULL));

   do {
      move = rand() % 9 + 1;
   } while (square[move] == 'X' || square[move] == 'O');

   square[move] = 'O';
}

// Function to ask the player if they want to play again
void playAgain(int *player1wins, int *player2wins) {
    int input;
    do {
        printf("\nDo you want to play again? Press '0' for Yes, Press '1' for No: ");
        if (scanf("%d", &input) == 1) {
            if (input == 0 || input == 1) {
                break;
            } else {
                printf("\033[1;31mInvalid input.\033[0m Please enter 0 or 1.\n");
            }
        } else {
            printf("\033[1;31mInvalid input.\033[0m Please enter 0 or 1.\n");
            clearBuffer();
        }
    } while (1);

    if (input == 1) {
        printf("\nThanks for playing!\n");
        exit(0);
    } else {
        // Reset the board and scores for the next game
        resetBoard();
        system("clear");
        *player1wins = 0;
        *player2wins = 0;
        printf("\n");
    }
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n');
}