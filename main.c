#include <stdio.h>
#include "game.h"
#include "bot.h"

static int choose_mode(void) {
    char line[100];
    int choice;
    while (1) {
        printf("\nDots and Boxes\n");
        printf("1. Two players\n");
        printf("2. Play against the bot\n");
        printf("Choose 1 or 2: ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL)
            return 0;
        if (sscanf(line, "%d", &choice) == 1 && (choice == 1 || choice == 2))
            return choice;
        printf("Invalid choice.\n");
    }
}

int main(void) {
    Game g;
    int r1, c1, r2, c2, rc, err, boxes;
    int mode;

    mode = choose_mode();
    if (mode == 0) {
        printf("\nInput ended. Exiting.\n");
        return 1;
    }

    init_game(&g);

    while (!is_game_over(&g)) {
        print_board(&g);

        if (mode == 2 && g.current == 1) {
            /* Bot is Player B */
            bot_choose_move(&g, &r1, &c1, &r2, &c2);
            printf("Bot (Player B) plays: %d %d %d %d\n", r1, c1, r2, c2);
        } else {
            printf("Player %c's turn. Enter the row and column of the first dot "
                   "and second dot (e.g. 0 0 0 1): ", g.current == 0 ? 'A' : 'B');
            fflush(stdout);

            rc = read_move(&r1, &c1, &r2, &c2);
            if (rc < 0) {
                printf("\nInput ended. Exiting.\n");
                return 1;
            }
            if (rc == 0) {
                printf("Invalid input. Enter four numbers.\n");
                continue;
            }

            err = validate_move(&g, r1, c1, r2, c2);
            if (err == 1) {
                printf("Dots must be inside the grid (rows 0-%d, columns 0-%d).\n", ROWS, COLS);
                continue;
            }
            if (err == 2) {
                printf("Dots must be next to each other, horizontally or vertically.\n");
                continue;
            }
            if (err == 3) {
                printf("That line is already drawn.\n");
                continue;
            }
        }

        apply_move(&g, r1, c1, r2, c2);
        boxes = check_boxes(&g, r1, c1, r2, c2);
        if (boxes == 0)
            g.current = 1 - g.current;   /* completing a box gives another turn */
    }

    print_board(&g);
    declare_winner(&g);
    return 0;
}

