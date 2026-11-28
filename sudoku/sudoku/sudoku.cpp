#include "sudoku.h"
#include <stdio.h>
#include "funkce.h"


using namespace std;

int main()
{
    Sudoku game;
    init_game(&game);

    char operace;
    char soubor[64];
    int row, col, num, value;

    while (1) {
        print_grid(&game);
        printf("\nOperace: Hrat (p), Nova hra (n), Ulozit (s), Nacist (l), Bonus(g), Konec (q): "); 

        if (scanf_s(" %c", &operace, 1) != 1) {
            continue;
        }

        switch (operace) {
        case 'p':
            printf("Zadejte radek, sloupec a cislo (oddelene carkou): ");
            if (scanf_s("%d,%d,%d", &row, &col, &num) != 3) {
                printf("Neplatny format vstupu!\n");
                break;
            }

            if (make_move(&game, row - 1, col - 1, num) == 1) {
                if (game_complete(&game) == 1) {
                    print_grid(&game);
                    printf("\nGratulujeme! Uspesne jste dokoncili Sudoku.\n");
                    return 0;
                }
            }
            break;

        case 'n':
            init_game(&game);
            printf("Vytvorena nova prazdna plocha.\n");
            break;

        case 's':
            printf("Zadejte nazev souboru pro ulozeni (napr. hra1.txt): ");
            scanf_s("%63s", soubor, (unsigned int)sizeof(soubor));
            if (save_game(&game, soubor) == 1) {
                printf("Hra byla uspesne ulozena do souboru '%s'.\n", soubor);
            }
            else {
                printf("Soubor nelze ulozit!\n");
            }
            break;

        case 'l':
            printf("Zadejte nazev souboru pro nacteni (napr. hra1.txt): ");
            scanf_s("%63s", soubor, (unsigned int)sizeof(soubor));
            if (load_game(&game, soubor) == 1) {
                printf("Hra byla uspesne nactena ze souboru '%s'.\n", soubor);
            }
            else {
                printf("Soubor nelze otevrit nebo ma poskozeny format!\n");
            }
            break;
        case 'g':
            printf("Zadejte pocet policek pro generovani: ");
            scanf_s("%d",&value);
            generate_game(&game,value);
            break;

        case 'q':
            printf("Hra ukoncena.\n");
            return 0;

        default:
            printf("Neplatna operace.\n");
            break;
        }
    }

    return 0;
    
}