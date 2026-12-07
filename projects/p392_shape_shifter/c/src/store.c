#include "app.h"

void game_init(Game *game) {
    game->initialized = false;
    game->width = 0;
    game->height = 0;
    game->piece_count = 0;
    game->undo_stack = NULL;
    game->undo_count = 0;
    game->undo_cap = 0;
    for (int y = 0; y < MAX_DIM; ++y) {
        for (int x = 0; x < MAX_DIM; ++x) {
            game->target[y][x] = 0;
        }
    }
}

void game_reset(Game *game, int width, int height, const char *mask) {
    game->initialized = true;
    game->width = width;
    game->height = height;
    for (int y = 0; y < MAX_DIM; ++y) {
        for (int x = 0; x < MAX_DIM; ++x) {
            if (x < width && y < height) {
                game->target[y][x] = mask[y * width + x] == '1';
            } else {
                game->target[y][x] = 0;
            }
        }
    }
    game->piece_count = 0;
    free(game->undo_stack);
    game->undo_stack = NULL;
    game->undo_count = 0;
    game->undo_cap = 0;
}

CellSet shape_cells(char kind, int size, int rot) {
    CellSet cells;
    cells.count = 0;
    int turn = rot % 4;
    if (kind == 'S') {
        for (int dy = 0; dy < size; ++dy) {
            for (int dx = 0; dx < size; ++dx) {
                cells.items[cells.count].x = dx;
                cells.items[cells.count].y = dy;
                cells.count += 1;
            }
        }
    } else if (kind == 'T') {
        for (int dy = 0; dy < size; ++dy) {
            for (int dx = 0; dx <= dy; ++dx) {
                int px = 0;
                int py = 0;
                if (turn == 0) {
                    px = dx;
                    py = dy;
                } else if (turn == 1) {
                    px = dy;
                    py = size - 1 - dx;
                } else if (turn == 2) {
                    px = size - 1 - dx;
                    py = size - 1 - dy;
                } else {
                    px = size - 1 - dy;
                    py = dx;
                }
                cells.items[cells.count].x = px;
                cells.items[cells.count].y = py;
                cells.count += 1;
            }
        }
    } else {
        int center = (size - 1) / 2;
        int radius = center;
        for (int dy = 0; dy < size; ++dy) {
            for (int dx = 0; dx < size; ++dx) {
                int distance = abs(dx - center) + abs(dy - center);
                if (distance <= radius) {
                    cells.items[cells.count].x = dx;
                    cells.items[cells.count].y = dy;
                    cells.count += 1;
                }
            }
        }
    }
    return cells;
}

CellSet piece_cells(const Piece *piece) {
    CellSet local = shape_cells(piece->kind, piece->size, piece->rot);
    CellSet cells;
    cells.count = local.count;
    for (int index = 0; index < local.count; ++index) {
        cells.items[index].x = piece->x + local.items[index].x;
        cells.items[index].y = piece->y + local.items[index].y;
    }
    return cells;
}

bool in_board(const Game *game, int x, int y) {
    return x >= 0 && y >= 0 && x < game->width && y < game->height;
}

void build_occupancy(const Game *game, int ignore_id,
                     int marks[MAX_DIM][MAX_DIM]) {
    for (int y = 0; y < MAX_DIM; ++y) {
        for (int x = 0; x < MAX_DIM; ++x) {
            marks[y][x] = 0;
        }
    }
    for (int index = 0; index < game->piece_count; ++index) {
        const Piece *piece = &game->pieces[index];
        if (!piece->placed || piece->id == ignore_id) {
            continue;
        }
        CellSet cells = piece_cells(piece);
        for (int cell = 0; cell < cells.count; ++cell) {
            marks[cells.items[cell].y][cells.items[cell].x] = piece->id;
        }
    }
}

const char *validate_placement(const Game *game, const Piece *piece,
                               int x, int y, int rot) {
    if (x < 0 || y < 0 || x + piece->size > game->width ||
        y + piece->size > game->height) {
        return "ERR BOUNDS";
    }
    int marks[MAX_DIM][MAX_DIM];
    build_occupancy(game, piece->id, marks);
    CellSet cells = shape_cells(piece->kind, piece->size, rot);
    for (int index = 0; index < cells.count; ++index) {
        int cx = x + cells.items[index].x;
        int cy = y + cells.items[index].y;
        if (!in_board(game, cx, cy)) {
            return "ERR BOUNDS";
        }
        if (marks[cy][cx] != 0) {
            return "ERR COLLISION";
        }
    }
    return "OK";
}

int target_hit_count(const Game *game, const CellSet *cells) {
    int total = 0;
    for (int index = 0; index < cells->count; ++index) {
        int x = cells->items[index].x;
        int y = cells->items[index].y;
        if (in_board(game, x, y) && game->target[y][x]) {
            total += 1;
        }
    }
    return total;
}

int piece_index(const Game *game, int id) {
    for (int index = 0; index < game->piece_count; ++index) {
        if (game->pieces[index].id == id) {
            return index;
        }
    }
    return -1;
}

void piece_insert(Game *game, const Piece *piece) {
    int position = game->piece_count;
    while (position > 0 && game->pieces[position - 1].id > piece->id) {
        game->pieces[position] = game->pieces[position - 1];
        position -= 1;
    }
    game->pieces[position] = *piece;
    game->piece_count += 1;
}

void piece_remove_at(Game *game, int index) {
    for (int position = index; position + 1 < game->piece_count; ++position) {
        game->pieces[position] = game->pieces[position + 1];
    }
    game->piece_count -= 1;
}
