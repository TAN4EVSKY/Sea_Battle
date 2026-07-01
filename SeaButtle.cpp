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