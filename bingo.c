// Rachel White

// Step 2: Library headers
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include "bingo.h"

// Step 3: Define global macros

#ifndef BINGO_H
#define BINGO_H

#define ROW 5
#define COL 5
#define FREE 2
#define SCALE 15
#define SHIFT 1
#define NAME 25
#define MAXVAL 75
#define ZERO 0
#define ONE 1
#define FALSE 0
#define TRUE 1
#define PLAY 1
#define LEAD 2
#define EXIT 3
#define LINE 100
#define FIELDS 3
#define DATA 30

#endif // BINGO_H



// Step 3: Declare all functions
void introduction();
void playBingo();
void generateCard(int card[ROW][COL], int usedNumbers[MAXVAL]);
void displayCard(int bingoCard[ROW][COL]);
int getNumber(int col);
int displayMenu();
void readLeaderboardFile();
char *trim(char *str);
void callNumber(int called[], int *number);
char getLetter(int number);
int isBingo(int card[ROW][COL]);
void checkNumber(int number, int card[ROW][COL]);

// Step 4: Main program control
int main()
{
    introduction();
    srand((unsigned int)time(NULL));
    playBingo();
    return 0;
}

// Step 5: Game intro screen
void introduction()
{
    printf("\t\t\t ____   ___   _   _   ____     ___   \n");
    printf("\t\t\t| __ )  |  | | \\ | | | ___)  /  _  \\  \n");
    printf("\t\t\t|  _ \\  |  | |  \\| | | |___  | | | | \n");
    printf("\t\t\t| |_) | |  | | |\\  | | |_) | | |_| | \n");
    printf("\t\t\t|____/  |__| |_| \\_| |____/  |_____/  \n\n");

    printf("RULES OF THE GAME:\n");
    printf("1. A player receives a Bingo card\n");
    printf("2. Each card has a random placement of numbers for each column, B, I, N, G, O\n");
    printf("   Column B contains values 1 - 15\n");
    printf("   Column I contains values 16 - 30\n");
    printf("   Column N contains values 31 - 45 in addition to a FREE space\n");
    printf("   Column G contains values 46 - 60\n");
    printf("   Column O contains values 61 - 75\n");
    printf("3. Numbers cannot be repeated \n");
    printf("4. Various patterns are identified to accomplish a BINGO\n");
    printf("5. Each round of the game will identify which pattern should be accomplished to win a BINGO\n");
    printf("6. Winning numbers are randomly selected during play\n");
    printf("7. Good Luck and win BIG!\n\n");
}


// Step 6: Generate bingo card
void generateCard(int bingoCard[ROW][COL], int usedNumbers[MAXVAL])
{
    int row = ZERO, col = ZERO, number = ZERO, idx = ZERO;

    for (col = 0; col < COL; col++)
    {
        row = ZERO;
        while (row < ROW)
        {
            if (row == FREE && col == FREE)
            {
                bingoCard[row][col] = ZERO;
                row++;
            }
            else
            {
                number = getNumber(col);
                idx = number - ONE;

                if (usedNumbers[idx] == FALSE)
                {
                    usedNumbers[idx] = TRUE;
                    bingoCard[row][col] = number;
                    row++;
                }
            }
        }
    }
}

// Step 7: Get column number
int getNumber(int col)
{
    int base = SCALE * col;
    int num = rand() % SCALE + SHIFT + base;
    return num;
}

// Step 8: Print bingo card
void displayCard(int bingoCard[ROW][COL])
{
    int row, col;
    printf("\n Bingo Card\n");
    printf("|-----------------------------|\n");
    printf("|  B  |  I  |  N  |  G  |  O  |\n");
    printf("|-----------------------------|\n");

    for (row = 0; row < ROW; row++)
    {
        for (col = 0; col < COL; col++)
        {
            if (row == FREE && col == FREE)
            {
                printf("|FREE ");
            }
            else if (bingoCard[row][col] == MARK)  // Check if it's a marked cell
            {
                printf("|  %c  ", DOB);  // Print 'X'
            }
            else
            {
                printf("|%4d ", bingoCard[row][col]);
            }
        }
        printf("|\n|-----------------------------|\n");
    }
}

void callNumber(int called[], int *number) //Core Game Functions
{
    int idx = ZERO, num = ZERO, newNum = FALSE;

    while (newNum == FALSE)
    {
        idx = rand() % MAXVAL;
        num = idx + SHIFT;

        if (called[idx] == FALSE)
        {
            called[idx] = TRUE;
            newNum = TRUE;
        }
    }

    *number = num;
}


// displayMenu: User Interface Functions
int displayMenu()
{
    int choice = ZERO;
    int valid = FALSE;

    while (!valid)
    {
        // Display menu options
        printf("\nSelect a menu option:\n");
        printf("1. Play Bingo\n");
        printf("2. View Leaderboard\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        if (choice != PLAY && choice != LEAD && choice != EXIT)
        {
            valid = FALSE;
        }
        else
        {
            valid = TRUE;
        }
    }
    return choice;
}

char getLetter(int number)
{
    char letter;

    // Decision - making to determine column letter
    if (number >= 1 && number <= 15)
        letter = 'B';
    else if (number >= 16 && number <= 30)
        letter = 'I';
    else if (number >= 31 && number <= 45)
        letter = 'N';
    else if (number >= 46 && number <= 60)
        letter = 'G';
    else if (number >= 61 && number <= 75)
        letter = 'O';
    else
        letter = '?';

    return letter;
}

void displayNumber(int number)
{
    char letter = getLetter(number);
    char enter;

    // Output letter and number together
    printf("\nNumber called: %c-%d\n", letter, number);

    // Output letter only
    printf("Letter: %c\n", letter);

    // Output number only
    printf("Number: %d\n", number);

    // Pause for user input
    printf("When you see the plot press any key\n");
    printf("Press ENTER to continue...\n");
    scanf("%c", &enter);
}


void checkNumber(int number, int card[ROW][COL])
{
    int row;
    int col;
    char letter = getLetter(number);

    // Determine the column based on the letter
    if (letter == 'B')
        col = B;
    else if (letter == 'I')
        col = I;
    else if (letter == 'N')
        col = N;
    else if (letter == 'G')
        col = G;
    else if (letter == 'O')
        col = O;

    //Loop through rows to check if number is found in that column
    for (row = 0; row < ROW; row++)
    {
        if (card[row][col] == number)
        {
            card[row][col] = MARK;
        }
    }
}

int isBingo(int card[ROW][COL])
{
    int hasBingo = FALSE;

    //Check for horizontal or vertical bingo
    if (checkVertical(card) || checkHorizontal(card))
    {
        hasBingo = TRUE;
    }
    else
    {
        hasBingo = FALSE;
    }

    return hasBingo;
}


int checkVertical(int card[ROW][COL])
{
    int hasBingo = FALSE;
    int dobs = ZERO;

    // Outer loop through columns
    for (int col = 0; col < COL; col++)
    {
        dobs = ZERO;

        //Inner loop through rows
        for (int row = 0; row < ROW; row++)
        {
            // Step e.ii.1: Check for MARK
            if (card[row][col] == MARK)
            {
                dobs += ONE;
            }
        }

        //Check if column has 5 marks
        if (dobs == FIVE)
        {
            hasBingo = TRUE;
            break;  // Exit the outer loop
        }
    }

    return hasBingo;
}







// Read leaderboard from file — reads and prints leaderboard from leaderboard.txt.
void readLeaderboardFile()
{
    char line[100];
    int fieldIdx = ZERO;
    char *data[DATA];
    FILE *fp = fopen("leaderboard.txt", "r");

    if (fp == NULL)
    {
        perror("Error opening file");
        return;
    }

    printf("\n%-10s %-10s %-10s\n", "Position", "Player", "Bank");
    printf("---------  --------   -----\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        fieldIdx = ZERO;
        char *field = strtok(line, ",");
        field = trim(field);

        while (field != NULL && fieldIdx < DATA)
        {
            data[fieldIdx] = malloc(strlen(field) + 1);
            strcpy(data[fieldIdx], field);
            field = strtok(NULL, ",");
            if (field != NULL)
                field = trim(field);
            fieldIdx++;
        }

        if (fieldIdx >= FIELDS)
        {
            printf("%-10s %-10s %-9s\n", data[0], data[1], data[2]);
        }

        for (int i = 0; i < fieldIdx; i++)
        {
            free(data[i]);
        }
    }

    fclose(fp);
}

// Trim whitespace — removes leading/trailing spaces from a string.
char *trim(char *str)
{
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';
    return str;
}

int checkHorizontal(int card[ROW][COL]) {
    int hasBingo = FALSE;
    int dobs = ZERO;

    for (int row = 0; row < ROW; row++) {
        dobs = ZERO;
        for (int col = 0; col < COL; col++) {
            if (card[row][col] == MARK) {
                dobs += 1;
            }
        }
        if (dobs == FIVE) {
            hasBingo = TRUE;
            break;
        }
    }

    return hasBingo;
}
// Declare structure Player
typedef struct {
    char playerName[NAME];
    int bingoCard[ROW][COL];
    double bank;
} Player;

void playBingo() // Main game flow — handles gameplay, number drawing, card checking, and winning logic.
{
    int usedNumbers[MAXVAL] = {0};  // For card generation
    int called[MAXVAL] = {0};       // Track called numbers
    int number;                     // Current number
    Player bingoPlayer;
    int choice = displayMenu();

    while (choice != EXIT)
    {
        if (choice == PLAY)
        {
            printf("Please enter your name: ");
            scanf("%s", bingoPlayer.playerName);
            bingoPlayer.bank = 200.00;

            memset(usedNumbers, ZERO, MAXVAL * sizeof(usedNumbers[0]));
            memset(called, ZERO, MAXVAL * sizeof(called[0]));

            printf("\nGenerating Bingo card for %s...\n", bingoPlayer.playerName);
            generateCard(bingoPlayer.bingoCard, usedNumbers);
            displayCard(bingoPlayer.bingoCard);

            // Game loop
            while (!isBingo(bingoPlayer.bingoCard))
            {
                int called[MAXVAL] = {0};
                int number = 0;
                callNumber(called, &number);
                displayNumber(number);
                checkNumber(number, bingoPlayer.bingoCard);
                displayCard(bingoPlayer.bingoCard);

                if (isBingo(bingoPlayer.bingoCard))
                {
                    printf("\nWE HAVE A BINGO!\n");
                    printf("Congratulations %s! You've won the prize of $50.00!\n", bingoPlayer.playerName);
                    bingoPlayer.bank += 50;
                    printf("%s, your new bank total is: $%.2f\n", bingoPlayer.playerName, bingoPlayer.bank);
                    break;
                }
            }

        }
        else if (choice == LEAD)
        {
            readLeaderboardFile(); // Display leaderboard
        }
        else if (choice == EXIT)
        {
            exit(ZERO); // Exit program
        }

        choice = displayMenu(); // Ask again after game or leaderboard
    }
}