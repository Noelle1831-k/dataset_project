#include "app.h"

int target_total(const Game *game) {
    int total = 0;
    for (int y = 0; y < game->height; ++y) {
        for (int x = 0; x < game->width; ++x) {
            if (game->target[y][x]) {
                total += 1;
            }
        }
    }
    return total;
}

int piece_hits(const Game *game, const Piece *piece) {
    if (!piece->placed) {
        return 0;
    }
    CellSet cells = piece_cells(piece);
    int hit = 0;
    for (int index = 0; index < cells.count; ++index) {
        int x = cells.items[index].x;
        int y = cells.items[index].y;
        if (in_board(game, x, y) && game->target[y][x]) {
            hit += 1;
        }
    }
    return hit;
}

CoverageCounts coverage_counts(const Game *game) {
    CoverageCounts counts;
    counts.target = target_total(game);
    counts.covered = 0;
    counts.off = 0;
    counts.area = 0;
    counts.placed = placed_count(game);
    int marks[MAX_DIM][MAX_DIM];
    build_occupancy(game, 0, marks);
    for (int y = 0; y < game->height; ++y) {
        for (int x = 0; x < game->width; ++x) {
            if (marks[y][x] != 0) {
                counts.area += 1;
                if (game->target[y][x]) {
                    counts.covered += 1;
                } else {
                    counts.off += 1;
                }
            }
        }
    }
    return counts;
}

void board_row(const Game *game, int y, const int marks[MAX_DIM][MAX_DIM],
               char *out) {
    int position = 0;
    for (int x = 0; x < game->width; ++x) {
        bool marked = marks[y][x] != 0;
        bool target = game->target[y][x] != 0;
        if (marked && target) {
            out[position] = 'X';
        } else if (marked) {
            out[position] = 'o';
        } else if (target) {
            out[position] = '.';
        } else {
            out[position] = '-';
        }
        position += 1;
    }
    out[position] = '\0';
}

void format_piece(const Game *game, const Piece *piece, char *out, size_t cap) {
    int hit = piece->placed ? piece_hits(game, piece) : 0;
    const char *state = piece->placed ? "p=1" : "p=0";
    snprintf(out, cap,
             "P %d %c %d rot=%d x=%d y=%d %s hit=%d",
             piece->id, piece->kind, piece->size, piece->rot,
             piece->x, piece->y, state, hit);
}

void print_state(const Game *game) {
    CoverageCounts counts = coverage_counts(game);
    printf("STATE w=%d h=%d placed=%d target=%d covered=%d off=%d area=%d\n",
           game->width, game->height, counts.placed, counts.target,
           counts.covered, counts.off, counts.area);
    int marks[MAX_DIM][MAX_DIM];
    build_occupancy(game, 0, marks);
    char row[MAX_DIM + 1];
    for (int y = 0; y < game->height; ++y) {
        board_row(game, y, marks, row);
        printf("ROW %s\n", row);
    }
    printf("PIECES\n");
    char line[160];
    for (int index = 0; index < game->piece_count; ++index) {
        format_piece(game, &game->pieces[index], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("END\n");
}
