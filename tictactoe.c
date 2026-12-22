/*
 * Tic-Tac-Toe with an unbeatable AI (Minimax + alpha-beta pruning)
 * Author: Amin Hanayshi
 *
 * You play X, the computer plays O. Three difficulty levels:
 *   1 = easy (random moves), 2 = medium (mixes random and smart), 3 = impossible
 * Concepts: 2D arrays, recursion, game trees, the Minimax algorithm (classic AI search).
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HUMAN 'X'
#define AI    'O'
#define EMPTY ' '

static char board[3][3];
static long nodes_searched = 0;

void reset_board(void) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) board[r][c] = EMPTY;
}

void print_board(void) {
    printf("\n");
    for (int r = 0; r < 3; r++) {
        printf("  ");
        for (int c = 0; c < 3; c++) {
            char ch = board[r][c] == EMPTY ? (char)('1' + r * 3 + c) : board[r][c];
            printf(" %c ", ch);
            if (c < 2) printf("|");
        }
        printf("\n");
        if (r < 2) printf("  ---+---+---\n");
    }
    printf("\n");
}

/* Returns HUMAN or AI if someone won, 'D' for draw, 0 if the game continues */
char winner(void) {
    static const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
    };
    for (int i = 0; i < 8; i++) {
        char a = board[lines[i][0][0]][lines[i][0][1]];
        if (a != EMPTY &&
            a == board[lines[i][1][0]][lines[i][1][1]] &&
            a == board[lines[i][2][0]][lines[i][2][1]])
            return a;
    }
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (board[r][c] == EMPTY) return 0;
    return 'D';
}

/* Minimax with alpha-beta pruning. Positive score = good for AI.
 * Depth is used so the AI prefers faster wins and slower losses. */
int minimax(int depth, int is_ai_turn, int alpha, int beta) {
    nodes_searched++;
    char w = winner();
    if (w == AI) return 10 - depth;
    if (w == HUMAN) return depth - 10;
    if (w == 'D') return 0;

    int best = is_ai_turn ? -1000 : 1000;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] != EMPTY) continue;
            board[r][c] = is_ai_turn ? AI : HUMAN;
            int score = minimax(depth + 1, !is_ai_turn, alpha, beta);
            board[r][c] = EMPTY;
            if (is_ai_turn) {
                if (score > best) best = score;
                if (best > alpha) alpha = best;
            } else {
                if (score < best) best = score;
                if (best < beta) beta = best;
            }
            if (beta <= alpha) return best; /* prune */
        }
    }
    return best;
}

void random_move(int *br, int *bc) {
    int free_cells[9], n = 0;
    for (int i = 0; i < 9; i++)
        if (board[i / 3][i % 3] == EMPTY) free_cells[n++] = i;
    int pick = free_cells[rand() % n];
    *br = pick / 3; *bc = pick % 3;
}

void best_move(int *br, int *bc) {
    int best = -1000;
    nodes_searched = 0;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) {
            if (board[r][c] != EMPTY) continue;
            board[r][c] = AI;
            int score = minimax(0, 0, -1000, 1000);
            board[r][c] = EMPTY;
            if (score > best) { best = score; *br = r; *bc = c; }
        }
}

void ai_move(int level) {
    int r = 0, c = 0;
    if (level == 1 || (level == 2 && rand() % 2 == 0)) {
        random_move(&r, &c);
        printf("Computer plays %d (random)\n", r * 3 + c + 1);
    } else {
        best_move(&r, &c);
        printf("Computer plays %d (searched %ld positions)\n", r * 3 + c + 1, nodes_searched);
    }
    board[r][c] = AI;
}

void human_move(void) {
    int cell;
    for (;;) {
        printf("Your move (1-9): ");
        if (scanf("%d", &cell) != 1) {
            int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
            if (ch == EOF) exit(0);
            continue;
        }
        if (cell >= 1 && cell <= 9 && board[(cell - 1) / 3][(cell - 1) % 3] == EMPTY) break;
        printf("That cell is not available.\n");
    }
    board[(cell - 1) / 3][(cell - 1) % 3] = HUMAN;
}

int main(void) {
    srand((unsigned)time(NULL));
    int wins = 0, losses = 0, draws = 0;
    char again = 'y';
    printf("=== Tic-Tac-Toe vs AI ===\n");
    while (again == 'y' || again == 'Y') {
        int level, first;
        printf("Difficulty: 1) Easy  2) Medium  3) Impossible : ");
        if (scanf("%d", &level) != 1 || level < 1 || level > 3) level = 3;
        printf("Who starts? 1) You  2) Computer : ");
        if (scanf("%d", &first) != 1) first = 1;

        reset_board();
        int ai_turn = (first == 2);
        char w;
        print_board();
        while ((w = winner()) == 0) {
            if (ai_turn) ai_move(level); else human_move();
            print_board();
            ai_turn = !ai_turn;
        }
        if (w == HUMAN) { printf("You win!\n"); wins++; }
        else if (w == AI) { printf("Computer wins!\n"); losses++; }
        else { printf("Draw.\n"); draws++; }
        printf("Score -> You: %d  Computer: %d  Draws: %d\n", wins, losses, draws);
        printf("Play again? (y/n): ");
        if (scanf(" %c", &again) != 1) break;
    }
    return 0;
}
