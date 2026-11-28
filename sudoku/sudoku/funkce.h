#pragma once

#define SIZE 9

typedef struct {
    int playable[SIZE][SIZE];   // hraci plocha
    int fixed[SIZE][SIZE];  // fixni plocha
} Sudoku;

void init_game(Sudoku* game);

void print_grid(Sudoku* game);

int valid_move(Sudoku* game, int row, int col, int num);

int make_move(Sudoku* game, int row, int col, int num);

int game_complete(Sudoku* game);

int save_game(Sudoku* game, const char* filename);

int load_game(Sudoku* game, const char* filename);

void generate_game(Sudoku* game, int value);