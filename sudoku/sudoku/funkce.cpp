#include "funkce.h"
#include <stdio.h>
#include <stdlib.h>

void init_game(Sudoku* game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->playable[i][j] = 0;
            game->fixed[i][j] = 0;
        }
    }
}

void print_grid(Sudoku* game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", game->playable[i][j]);
        }
        printf("\n");
    }
}

int valid_move(Sudoku* game, int row, int col, int num) {

    int block_row = 0;
    int block_col = 0;
    for (int i = 0; i < SIZE; i++) {
        if (game->playable[row][i] == num && i != col) {
            return 0;
        }
        if (game->playable[i][col] == num && i != row) {
            return 0;
        }
    }

    block_row = (row / 3) * 3;
    block_col = (col / 3) * 3;

    for (int r = block_row; r < block_row + 3; r++) {
        for (int c = block_col; c < block_col + 3; c++) {
            if (game->playable[r][c] == num && (r != row || c != col)) {
                return 0;
            }
        }
    }
    return 1;
}

int make_move(Sudoku* game, int row, int col, int num) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        printf("Souradnice musi byt od 1 do 9.\n");
        return 0;
    }
    if (num < 1 || num > 9) {
        printf("Cislo musi byt od 1 do 9.\n");
        return 0;
    }
    if (game->fixed[row][col] == 1) {
        printf("Nemuzete prepsat zadanou hodnotu!\n");
        return 0;
    }
    if (!valid_move(game, row, col, num)) {
        printf("Cislo %d porusuje pravidla sudoku v radku, sloupci nebo 3x3 bloku.\n", num);
        return 0;
    }

    game->playable[row][col] = num;
    return 1;
}

int game_complete(Sudoku* game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->playable[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int save_game(Sudoku* game, const char* filename) {
    FILE* fw = NULL;
    if (fopen_s(&fw, filename, "w") != 0 || fw == NULL) {
        return 0;
    }

    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            fprintf(fw, "%d ", game->playable[i][j]); //playable area
        }
        fprintf(fw, "\n");
    }

    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            fprintf(fw, "%d ", game->fixed[i][j]); //fixed area
        }
        fprintf(fw, "\n");
    }

    fclose(fw);
    return 1;
}

int load_game(Sudoku* game, const char* filename) {
    FILE* fr = NULL;
    if (fopen_s(&fr, filename, "r") != 0) {
        return 0;
    }

    init_game(game);

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (fscanf_s(fr, "%d", &game->playable[i][j]) != 1) {
                fclose(fr);
                return 0;
            }
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (fscanf_s(fr, "%d", &game->fixed[i][j]) != 1) {
                if (game->playable[i][j] != 0) {
                    game->fixed[i][j] = 1;
                }
            }
        }
    }

    fclose(fr);
    return 1;
}

void generate_game(Sudoku* game, int value) {
    init_game(game);

    
    if (value < 1) value = 1;
    if (value > 40) value = 40;

    int placed = 0;
    int attempts = 0;    

    while (placed < value && attempts < 10000) {
        int row = rand() % 9;
        int col = rand() % 9;
        int num = (rand() % 9) + 1;

        if (game->playable[row][col] == 0 && valid_move(game, row, col, num) == 1) {
            game->playable[row][col] = num;
            game->fixed[row][col] = 1; 
            placed++;
        }
        attempts++;
    }
}