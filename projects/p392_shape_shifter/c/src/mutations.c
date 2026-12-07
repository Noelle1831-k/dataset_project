#include "app.h"

#define MAX_ALLOWED_PIECES 50

void add_piece(Game *game, int id, char kind, int size,
               char *out, size_t cap) {
    if (piece_index(game, id) >= 0) {
        snprintf(out, cap, "ERR DUPLICATE");
        return;
    }
    if (game->piece_count >= MAX_ALLOWED_PIECES) {
        snprintf(out, cap, "ERR LIMIT");
        return;
    }
    if (!record_snapshot(game, "ADD")) {
        snprintf(out, cap, "ERR LIMIT");
        return;
    }
    Piece piece;
    piece.id = id;
    piece.kind = kind;
    piece.size = size;
    piece.rot = 0;
    piece.placed = 0;
    piece.x = 0;
    piece.y = 0;
    piece_insert(game, &piece);
    snprintf(out, cap, "OK ADD %d", id);
}

void place_piece(Game *game, int id, int x, int y, char *out, size_t cap) {
    int index = piece_index(game, id);
    if (index < 0) {
        snprintf(out, cap, "ERR MISSING");
        return;
    }
    Piece *piece = &game->pieces[index];
    const char *check = validate_placement(game, piece, x, y, piece->rot);
    if (strcmp(check, "OK") != 0) {
        snprintf(out, cap, "%s", check);
        return;
    }
    CellSet local = shape_cells(piece->kind, piece->size, piece->rot);
    CellSet prospective;
    prospective.count = local.count;
    for (int cell = 0; cell < local.count; ++cell) {
        prospective.items[cell].x = x + local.items[cell].x;
        prospective.items[cell].y = y + local.items[cell].y;
    }
    int covered = target_hit_count(game, &prospective);
    if (!record_snapshot(game, "PLACE")) {
        snprintf(out, cap, "ERR LIMIT");
        return;
    }
    piece->placed = 1;
    piece->x = x;
    piece->y = y;
    snprintf(out, cap, "OK PLACE %d covered=%d", id, covered);
}

void rotate_piece(Game *game, int id, char *out, size_t cap) {
    int index = piece_index(game, id);
    if (index < 0) {
        snprintf(out, cap, "ERR MISSING");
        return;
    }
    Piece *piece = &game->pieces[index];
    int next_rot = (piece->rot + 1) % 4;
    if (piece->placed) {
        const char *check = validate_placement(game, piece,
                                                piece->x, piece->y, next_rot);
        if (strcmp(check, "OK") != 0) {
            snprintf(out, cap, "%s", check);
            return;
        }
    }
    if (!record_snapshot(game, "ROTATE")) {
        snprintf(out, cap, "ERR LIMIT");
        return;
    }
    piece->rot = next_rot;
    snprintf(out, cap, "OK ROTATE %d rot=%d", id, next_rot);
}

void remove_piece(Game *game, int id, char *out, size_t cap) {
    int index = piece_index(game, id);
    if (index < 0) {
        snprintf(out, cap, "ERR MISSING");
        return;
    }
    if (!record_snapshot(game, "REMOVE")) {
        snprintf(out, cap, "ERR LIMIT");
        return;
    }
    piece_remove_at(game, index);
    snprintf(out, cap, "OK REMOVE %d", id);
}

int placed_count(const Game *game) {
    int total = 0;
    for (int index = 0; index < game->piece_count; ++index) {
        if (game->pieces[index].placed) {
            total += 1;
        }
    }
    return total;
}
