# Dots and Boxes

A two-player console Dots and Boxes game in C (4 x 5 boxes). Players A and B take turns drawing lines between neighbouring dots. Completing a box claims it and shows the player's initial inside it. The player with the most boxes wins.

## Team

- Perla: board.c, Makefile, and game.h
- Prescila: game.c, main.c, and Alpine

## Build and run

```
make
./dotsboxes
```

## How to play
Choose a mode from the menu: 1 for two players, 2 to play against the bot. In bot mode you are Player A and the bot is Player B.
Enter four numbers: the row and column of the first dot, then of the second dot. Example: `0 0 0 1`

## Rules
- Lines must be horizontal or vertical between neighbouring dots.
- Completing a box gives that player another turn.
- The game ends when all 20 boxes are claimed.

## Bot strategy
The bot only plays valid lines. It chooses its move in this order:
1. If a line completes a box, it takes it.
2. Otherwise it plays a random safe line, one that does not give a box its third side.
3. If no safe line is left, it uses minimax with alpha-beta pruning (6 moves ahead) to pick the cheapest sacrifice.
4. When 12 or fewer lines remain, it searches to the end of the game.

Complexity: with b free lines (at most 49) and depth d, minimax is O(b^d) and alpha-beta pruning brings the best case to about O(b^(d/2)). The capture and safe-move checks are O(b) per move.

## Alpine Linux
The game runs in an Alpine Linux VM and starts automatically at boot, with no login.
