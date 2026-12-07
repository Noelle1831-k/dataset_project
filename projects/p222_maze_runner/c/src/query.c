#include "app.h"

void cmd_state(const Game *game, const Tokens *tokens, char *out) {
    out_clear(out);
    if (tokens->count != 0) {
        out_append(out, "ERR ARGS");
        return;
    }
    out_append(out, "STATE ");
    out_append_int(out, game->level);
    out_append(out, " ");
    out_append_int(out, game->pr);
    out_append(out, " ");
    out_append_int(out, game->pc);
    out_append(out, " ");
    out_append_int(out, game->score);
    out_append(out, " ");
    out_append_int(out, game->ticks);
    out_append(out, " ");
    out_append_int(out, game->moves);
    out_append(out, " ");
    out_append_int(out, game->stars);
    out_append(out, " ");
    out_append_int(out, game->completed ? 1 : 0);
}

void cmd_path(const Game *game, const Tokens *tokens, char *out) {
    out_clear(out);
    if (tokens->count != 2) {
        out_append(out, "ERR ARGS");
        return;
    }
    int r = 0;
    int c = 0;
    if (!parse_int_token(tokens->items[0], &r) || !parse_int_token(tokens->items[1], &c)) {
        out_append(out, "ERR ARGS");
        return;
    }
    if (r < 0 || c < 0 || r >= game->rows || c >= game->cols) {
        out_append(out, "ERR RANGE");
        return;
    }
    int *field = game_distances(game);
    if (field == NULL) {
        out_append(out, "ERR STATE");
        return;
    }
    int dist = field[game_index(game, r, c)];
    free(field);
    if (dist == UNREACHABLE) {
        out_append(out, "NOPATH");
        return;
    }
    out_append(out, "PATH ");
    out_append_int(out, dist);
}

int reachable_stars(const Game *game, StarHit *hits, int limit) {
    int *field = game_distances(game);
    if (field == NULL) {
        return 0;
    }
    int found = 0;
    for (int r = 0; r < game->rows; r += 1) {
        for (int c = 0; c < game->cols; c += 1) {
            if (found >= limit) {
                break;
            }
            if (game_cell(game, r, c) != CELL_STAR) {
                continue;
            }
            int dist = field[game_index(game, r, c)];
            if (dist == UNREACHABLE) {
                continue;
            }
            hits[found].dist = dist;
            hits[found].r = r;
            hits[found].c = c;
            found += 1;
        }
    }
    free(field);
    return found;
}
