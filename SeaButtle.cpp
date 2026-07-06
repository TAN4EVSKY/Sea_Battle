#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define SIZE 10
#define SHIP_COUNT 1  
#define MAX_NAME_LENGTH 50
#define LEADERBOARD_FILE "leaders.txt"

typedef struct {
    int size;
    int count;
} ShipType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    time_t date;
} Leader;

ShipType shipTypes[] = {
    {1, SHIP_COUNT},
    {2, SHIP_COUNT},
    {3, SHIP_COUNT},
    {4, SHIP_COUNT},
    {5, SHIP_COUNT} };

char playerBoard[SIZE][SIZE];
char computerBoard[SIZE][SIZE];
char displayComputer[SIZE][SIZE];
char displayPlayer[SIZE][SIZE];

void initializeBoards() {
    __asm {
        mov ecx, SIZE* SIZE
        lea esi, playerBoard
        lea edi, computerBoard
        lea ebx, displayComputer
        lea edx, displayPlayer
        init_loop :
        mov byte ptr[esi], '.'
            mov byte ptr[edi], '.'
            mov byte ptr[ebx], '.'
            mov byte ptr[edx], '.'
            inc esi
            inc edi
            inc ebx
            inc edx
            loop init_loop
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("   ");
    for (int i = 0; i < SIZE; i++) printf("%2d ", i);
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%2c ", board[i][j]);
        }
        printf("\n");
    }
}
int canPlaceShip(char board[SIZE][SIZE], int x, int y, int size, int direction) {
    if (direction == 0) {
        if (y + size > SIZE) return 0;
        for (int i = 0; i < size; i++) {
            if (board[x][y + i] != '.') return 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int nx = x + dx;
                    int ny = y + i + dy;
                    if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                        if (board[nx][ny] == 'S') return 0;
                    }
                }
            }
        }
    }
    else {
        if (x + size > SIZE) return 0;
        for (int i = 0; i < size; i++) {
            if (board[x + i][y] != '.') return 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int nx = x + i + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                        if (board[nx][ny] == 'S') return 0;
                    }
                }
            }
        }
    }
    return 1;
}

void placeShip(char board[SIZE][SIZE], int size) {
    int x, y, direction;
    int attempts = 0;
    int maxAttempts = 100;
    while (attempts < maxAttempts) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        direction = rand() % 2;
        if (canPlaceShip(board, x, y, size, direction)) {
            if (direction == 0) {
                for (int i = 0; i < size; i++) {
                    board[x][y + i] = 'S';
                }
            }
            else {
                for (int i = 0; i < size; i++) {
                    board[x + i][y] = 'S';
                }
            }
            return;
        }
        attempts++;
    }
}
void placeAllShips(char board[SIZE][SIZE]) {
    for (int i = 0; i < sizeof(shipTypes) / sizeof(shipTypes[0]); i++) {
        for (int j = 0; j < shipTypes[i].count; j++) {
            placeShip(board, shipTypes[i].size);
        }
    }
}
int attack(char board[SIZE][SIZE], char display[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        printf("Wrong coordinates!\n");
        return 0;
    }
    if (board[x][y] == 'S') {
        display[x][y] = 'X';
        board[x][y] = 'X';
        printf("Hit!\n");
        return 1;
    }
    else if (board[x][y] == '.') {
        display[x][y] = '*';
        printf("Miss!\n");
        return 0;
    }
    else {
        printf("You have already shot there.\n");
        return 0;
    }
}
int allShipsSunk(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == 'S') return 0;
    return 1;
}
void computerTurn() {
    int x, y;
    printf("Computers turn...\n");
    while (1) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (displayPlayer[x][y] == '.') {
            if (playerBoard[x][y] == 'S') {
                printf("Computer successfully hits your ship on coordinates (%d, %d)!\n", x, y);
                displayPlayer[x][y] = 'X';
                playerBoard[x][y] = 'X';
            }
            else {
                printf("Computer has missed while attacking (%d, %d).\n", x, y);
                displayPlayer[x][y] = '*';
            }
            break;
        }
    }
}
void saveLeader() {
    FILE* file;
    fopen_s(&file, LEADERBOARD_FILE, "a+");
    if (file == NULL) {
        printf("Error!.\n");
        return;
    }
    char name[MAX_NAME_LENGTH];
    printf("Please write your name for the Leaderboard!: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';
    if (strlen(name) == 0) {
        strcpy_s(name, _countof(name), "Anonymous");
    }
    time_t now = time(NULL);
    fprintf(file, "%s %ld\n", name, now);
    fclose(file);
}
void showLeaders() {
    FILE* file;
    fopen_s(&file, LEADERBOARD_FILE, "rb");
    if (file == NULL) {
        printf("\nFor now the Leaderboard is empty.\n");
        return;
    }
    printf("\n=== Leaderboard ===\n");
    printf("Player\t\tDate of victory\n");
    printf("----------------------------\n");
    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        char* space = strchr(line, ' ');
        if (space == NULL) continue;
        *space = '\0';
        char* name = line;
        time_t date = atol(space + 1);
        char dateStr[50];
        struct tm timeinfo;
        localtime_s(&timeinfo, &date);
        strftime(dateStr, sizeof(dateStr), "%d.%m.%Y %H:%M", &timeinfo);
        printf("%-15s\t%s\n", name, dateStr);
    }
    fclose(file);
    printf("============================\n\n");
}