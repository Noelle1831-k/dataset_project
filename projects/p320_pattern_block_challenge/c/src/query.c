#include "app.h"

void query_board(const AppState *state) {
    printf("BOARD %d %d\n", state->width, state->height);
    for (int y = 0; y < state->height; y++) {
        for (int x = 0; x < state->width; x++) {
            putchar(board_get(state, x, y) ? '#' : '.');
        }
        putchar('\n');
    }
}

void query_piece(const AppState *state, const char *id) {
    int index = find_index(state, id);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    const Piece *piece = &state->pieces[index];
    printf("PIECE %s %s %d", piece->id, piece->shape, piece->size);
    if (!piece->placed) {
        printf(" UNPLACED\n");
        return;
    }
    printf(" %d %d %d %d\n", piece->x, piece->y, piece->rot,
           cell_count(piece));
}

void query_free(const AppState *state) {
    int width = state->width;
    int height = state->height;
    unsigned char seen[MAX_BOARD];
    int queue_x[MAX_BOARD];
    int queue_y[MAX_BOARD];
    memset(seen, 0, sizeof(seen));
    int free_cells = 0;
    int components = 0;
    int largest = 0;
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    for (int sy = 0; sy < height; sy++) {
        for (int sx = 0; sx < width; sx++) {
            if (board_get(state, sx, sy) != 0) {
                continue;
            }
            free_cells++;
            int index = sy * width + sx;
            if (seen[index] != 0) {
                continue;
            }
            components++;
            int head = 0;
            int tail = 1;
            int size = 0;
            queue_x[0] = sx;
            queue_y[0] = sy;
            seen[index] = 1;
            while (head < tail) {
                int x = queue_x[head];
                int y = queue_y[head];
                head++;
                size++;
                for (int direction = 0; direction < 4; direction++) {
                    int nx = x + dx[direction];
                    int ny = y + dy[direction];
                    if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
                        continue;
                    }
                    int nindex = ny * width + nx;
                    if (seen[nindex] != 0 || board_get(state, nx, ny) != 0) {
                        continue;
                    }
                    seen[nindex] = 1;
                    queue_x[tail] = nx;
                    queue_y[tail] = ny;
                    tail++;
                }
            }
            if (size > largest) {
                largest = size;
            }
        }
    }
    printf("FREE %d %d %d\n", free_cells, components, largest);
}

void query_top(const AppState *state, int limit) {
    int indices[MAX_PIECES];
    int count = top_placed(state, indices);
    int shown = limit;
    if (shown > count) {
        shown = count;
    }
    printf("TOP %d\n", shown);
    for (int i = 0; i < shown; i++) {
        const Piece *piece = &state->pieces[indices[i]];
        printf("%s %d\n", piece->id, cell_count(piece));
    }
}

void query_hint(const AppState *state) {
    Hint hint = find_hint(state);
    if (!hint.found) {
        printf("HINT NONE\n");
        return;
    }
    printf("HINT %s %d %d %d %d\n", hint.piece.id, hint.x, hint.y, hint.rot,
           hint.count);
}
