#include <stdlib.h>
#define MAX_MOVES        ((ROWS + 1) * COLS + ROWS * (COLS + 1))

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

