#include "app.h"

Stats summarize(const Board *board) {
    Stats stats;
    stats.placed = board_placed_count(board);
    stats.correct = board_correct_count(board);
    stats.empty = board->total - stats.placed;
    stats.rot = board_rotation_sum(board);
    return stats;
}

int efficiency_permille(int correct, int placed) {
    int denominator = placed;
    if (denominator < 1) {
        denominator = 1;
    }
    return (10000 * correct) / denominator;
}

int average_rotation(int rot_total, int placed) {
    if (placed <= 0) {
        return 0;
    }
    return rot_total / placed;
}

int median_rotation(const Board *board) {
    int values[BOARD_MAX_PIECES];
    int count = 0;
    int mid = 0;
    for (int i = 0; i < board->total; i += 1) {
        if (board->pieces[i].placed >= 0) {
            values[count] = board->pieces[i].rot;
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    for (int i = 1; i < count; i += 1) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int outlier_count(const Board *board, int threshold) {
    int count = 0;
    for (int i = 0; i < board->total; i += 1) {
        const Piece *piece = &board->pieces[i];
        if (piece->placed < 0) {
            continue;
        }
        if (piece->rot > threshold) {
            count += 1;
        }
    }
    return count;
}

void format_stats(const Board *board) {
    Stats stats = summarize(board);
    int ids[BOARD_MAX_PIECES];
    int top[5];
    int id_count = 0;
    int top_count = 0;
    int best = best_id(board);
    int eff = 0;
    id_count = correct_ids(board, ids, BOARD_MAX_PIECES);
    top_count = rank_desc(ids, id_count, top, 5, 5);
    eff = efficiency_permille(stats.correct, stats.placed);
    printf("STATS placed=%d correct=%d empty=%d rot=%d best=%d\n",
           stats.placed, stats.correct, stats.empty, stats.rot, best);
    printf("EFF %d\n", eff);
    if (top_count > 0) {
        printf("RANK");
        for (int i = 0; i < top_count; i += 1) {
            printf(" %d", top[i]);
        }
        printf("\n");
    } else {
        printf("RANK -\n");
    }
}

void render_board(const Board *board) {
    printf("BOARD %d %d\n", board->rows, board->cols);
    for (int row = 0; row < board->rows; row += 1) {
        for (int col = 0; col < board->cols; col += 1) {
            int idx = row * board->cols + col;
            int owner = board->slots[idx];
            if (col > 0) {
                printf(" ");
            }
            if (owner == 0) {
                printf(".");
            } else {
                printf("%d", owner);
            }
        }
        printf("\n");
    }
    printf("PLACED %d correct %d\n", board_placed_count(board), board_correct_count(board));
}
