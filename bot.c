#include <stdlib.h>
#define MAX_MOVES        ((ROWS + 1) * COLS + ROWS * (COLS + 1))
#include <time.h>
#include "bot.h"

#define FULL_SEARCH_LINES 12
#define SHALLOW_DEPTH 6
#define INF 1000

typedef struct { int r1, c1, r2, c2; } Move;
static int numberofboxsides(const Game *g, int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return -1;
    return g->hlines[r][c] + g->hlines[r + 1][c] +
           g->vlines[r][c] + g->vlines[r][c + 1];
}

static void touched(Move m, int br[2], int bc[2]) {
    if (m.r1 == m.r2) {                      /* horizontal: above and below */
        int c = (m.c1 < m.c2) ? m.c1 : m.c2;
        br[0] = m.r1 - 1; bc[0] = c;
        br[1] = m.r1;     bc[1] = c;
    } else {                                 /* vertical: left and right */
        int r = (m.r1 < m.r2) ? m.r1 : m.r2;
        br[0] = r; bc[0] = m.c1 - 1;
        br[1] = r; bc[1] = m.c1;
    }
}

/* 2 = completes a box, 1 = safe, 0 = gives a box its third side. */
static int classify(const Game *g, Move m) {
    int br[2], bc[2], i, s, unsafe = 0;
    touched(m, br, bc);
    for (i = 0; i < 2; i++) {
        s = numberofboxsides(g, br[i], bc[i]);
        if (s == 3)
            return 2;
        if (s == 2)
            unsafe = 1;
    }
    return unsafe ? 0 : 1;
}
/* Lists every free line, with box-completing lines first (helps pruning). */
static int ordermoves(const Game *g, Move *out) {
    int r, c, n = 0, k = 0, i;
    Move tmp;
    for (r = 0; r <= ROWS; r++)
        for (c = 0; c < COLS; c++)
            if (!g->hlines[r][c]) {
                out[n].r1 = r; out[n].c1 = c; out[n].r2 = r; out[n].c2 = c + 1;
                n++;
            }
    for (r = 0; r < ROWS; r++)
        for (c = 0; c <= COLS; c++)
            if (!g->vlines[r][c]) {
                out[n].r1 = r; out[n].c1 = c; out[n].r2 = r + 1; out[n].c2 = c;
                n++;
            }
    for (i = 0; i < n; i++)
        if (classify(g, out[i]) == 2) {
            tmp = out[i]; out[i] = out[k]; out[k] = tmp;
            k++;
        }
    return n;
}
/* Plays a move on a copy. The same player moves again after a capture. */
static void whosplaying(Game *g, Move m) {
    int boxes;
    apply_move(g, m.r1, m.c1, m.r2, m.c2);
    boxes = check_boxes(g, m.r1, m.c1, m.r2, m.c2);
    if (boxes == 0)
        g->current = 1 - g->current;
}
/* Minimax with alpha-beta. Value = bot boxes - human boxes (bot is player B). */
static int search(const Game *g, int depth, int alpha, int beta) {
    Move moves[MAX_MOVES];
    int n, i, val, best;

    if (is_game_over(g) || depth == 0)
        return g->score[1] - g->score[0];

    n = ordermoves(g, moves);
    if (g->current == 1) {                   /* bot maximises */
        best = -INF;
        for (i = 0; i < n; i++) {
            Game next = *g;
            whosplaying(&next, moves[i]);
            val = search(&next, depth - 1, alpha, beta);
            if (val > best) best = val;
            if (best > alpha) alpha = best;
            if (alpha >= beta) break;
        }
    } else {                                 /* human minimises */
        best = INF;
        for (i = 0; i < n; i++) {
            Game next = *g;
            whosplaying(&next, moves[i]);
            val = search(&next, depth - 1, alpha, beta);
            if (val < best) best = val;
            if (best < beta) beta = best;
            if (alpha >= beta) break;
        }
    }
    return best;
}
/* Tries every move at the root and returns the best one. */
static Move best_by_search(const Game *g, Move *moves, int n, int depth) {
    int i, val, best = -INF, alpha = -INF;
    Move choice = moves[0];
    for (i = 0; i < n; i++) {
        Game next = *g;
        whosplaying(&next, moves[i]);
        val = search(&next, depth - 1, alpha, INF);
        if (val > best) {
            best = val;
            choice = moves[i];
        }
        if (best > alpha) alpha = best;
    }
    return choice;
}
void bot_choose_move(const Game *g, int *r1, int *c1, int *r2, int *c2) {
    static int seeded = 0;
    Move moves[MAX_MOVES], safe[MAX_MOVES], choice;
    int n, i, nsafe = 0;

    if (!seeded) {
        srand((unsigned) time(NULL));
        seeded = 1;
    }

    n = ordermoves(g, moves);
    choice = moves[0];

    if (n <= FULL_SEARCH_LINES) {
        /* Endgame: exact search to the end of the game (handles captures too). */
        choice = best_by_search(g, moves, n, n);
    } else if (classify(g, moves[0]) == 2) {
        /* 1. Take a box if one can be completed. */
        choice = moves[0];
    } else {
        /* 2. Play a random safe move. */
        for (i = 0; i < n; i++)
            if (classify(g, moves[i]) == 1)
                safe[nsafe++] = moves[i];
        if (nsafe > 0)
            choice = safe[rand() % nsafe];
        else
            /* 3. No safe move left: alpha-beta minimax. */
            choice = best_by_search(g, moves, n, SHALLOW_DEPTH);
    }

    *r1 = choice.r1; *c1 = choice.c1;
    *r2 = choice.r2; *c2 = choice.c2;
}

