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