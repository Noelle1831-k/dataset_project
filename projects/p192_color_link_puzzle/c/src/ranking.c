#include "app.h"

static Candidate candidates[MAX_CANDIDATES];

static int compare_candidates(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->gain != b->gain) {
        return a->gain < b->gain ? 1 : -1;
    }
    if (a->steps != b->steps) {
        return a->steps > b->steps ? 1 : -1;
    }
    if (a->r1 != b->r1) {
        return a->r1 > b->r1 ? 1 : -1;
    }
    if (a->c1 != b->c1) {
        return a->c1 > b->c1 ? 1 : -1;
    }
    if (a->r2 != b->r2) {
        return a->r2 > b->r2 ? 1 : -1;
    }
    if (a->c2 != b->c2) {
        return a->c2 > b->c2 ? 1 : -1;
    }
    return 0;
}

static int collect_candidates(const Game *game) {
    int total = game->rows * game->cols;
    int count = 0;
    int first = 0;
    int second = 0;
    for (first = 0; first < total; first += 1) {
        int r1 = first / game->cols;
        int c1 = first % game->cols;
        int color = game->board[r1][c1];
        if (color == 0) {
            continue;
        }
        for (second = first + 1; second < total; second += 1) {
            int r2 = second / game->cols;
            int c2 = second % game->cols;
            int steps = 0;
            if (game->board[r2][c2] != color) {
                continue;
            }
            steps = shortest_path(game, r1, c1, r2, c2);
            if (steps == 0) {
                continue;
            }
            if (count >= MAX_CANDIDATES) {
                break;
            }
            candidates[count].r1 = r1 + 1;
            candidates[count].c1 = c1 + 1;
            candidates[count].r2 = r2 + 1;
            candidates[count].c2 = c2 + 1;
            candidates[count].color = color;
            candidates[count].steps = steps;
            candidates[count].gain = 100 + 5 * color + 10 * (steps - 1);
            count += 1;
        }
    }
    return count;
}

void command_rank(Game *game, char **tokens, int argc) {
    int limit = 0;
    int total = 0;
    int chosen = 0;
    int i = 0;
    if (argc != 2) {
        print_error("ARGS");
        return;
    }
    if (!parse_int_token(tokens[1], &limit)) {
        print_error("ARG");
        return;
    }
    if (!game->initialized) {
        print_error("NOSTATE");
        return;
    }
    if (limit < 1 || limit > 20) {
        print_error("K");
        return;
    }
    total = collect_candidates(game);
    qsort(candidates, (size_t)total, sizeof(Candidate), compare_candidates);
    chosen = limit < total ? limit : total;
    printf("RANK %d\n", chosen);
    for (i = 0; i < chosen; i += 1) {
        printf("CAND %d %d %d %d %d %d %d %d\n", i + 1, candidates[i].r1,
            candidates[i].c1, candidates[i].r2, candidates[i].c2,
            candidates[i].color, candidates[i].steps, candidates[i].gain);
    }
}
