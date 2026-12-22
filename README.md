# Tic-Tac-Toe with Minimax AI (C)

A console Tic-Tac-Toe game where the computer uses the **Minimax** algorithm with **alpha-beta pruning**, a classic AI search technique. On "Impossible" the computer never loses.

## Features
- Three difficulty levels: Easy (random), Medium (half random, half smart), Impossible (full Minimax)
- Choose who starts
- Shows how many positions the AI searched for each move
- Keeps score across games

## How the AI works
1. The AI tries every empty cell.
2. For each one, it imagines the rest of the game recursively: it assumes the human always picks their best reply and the AI always picks its best move.
3. A win scores `10 - depth`, a loss scores `depth - 10`, a draw scores `0`, so the AI prefers fast wins and slow losses.
4. **Alpha-beta pruning** skips branches that can't change the result, which cuts the search a lot.

## Build and run
```bash
gcc -Wall -Wextra -O2 -o tictactoe tictactoe.c
./tictactoe
```

## What I practised
2D arrays, recursion, game trees, search algorithms, pruning, and writing clean C functions.
