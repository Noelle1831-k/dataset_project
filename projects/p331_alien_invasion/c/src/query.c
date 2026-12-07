#include "app.h"

static void append_text(char *out, size_t out_size, const char *text) {
    size_t length = strlen(out);
    if (length >= out_size) {
        return;
    }
    snprintf(out + length, out_size - length, "%s", text);
}

static void alien_line(const Alien *alien, char *line, size_t line_size) {
    snprintf(line, line_size, "ALIEN %s %d %d %d %d %d", alien->ident,
             alien->lane, alien->distance, alien->hp, alien->threat,
             alien->speed);
}

static void emit_aliens(char *out, size_t out_size, const Alien **aliens,
                        int count) {
    int index = 0;
    while (index < count) {
        char line[128];
        alien_line(aliens[index], line, sizeof(line));
        append_text(out, out_size, line);
        append_text(out, out_size, "\n");
        index += 1;
    }
    char ending[32];
    snprintf(ending, sizeof(ending), "END %d", count);
    append_text(out, out_size, ending);
}

void query_cmd(const Game *game, char tokens[][TOKEN_SIZE], int count,
               char *out, size_t out_size) {
    out[0] = '\0';
    if (count < 2) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    char mode[32];
    uppercase_copy(tokens[1], mode, sizeof(mode));
    const Alien *selected[MAX_ALIENS];
    int selected_count = 0;
    if (strcmp(mode, "ALL") == 0) {
        if (count != 2) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        selected_count = order_by_id(game, selected);
        emit_aliens(out, out_size, selected, selected_count);
        return;
    }
    if (strcmp(mode, "TOP") == 0) {
        if (count != 3) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        int limit = 0;
        if (!parse_integer(tokens[2], 1, 50, &limit)) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        selected_count = rank_top(game, limit, selected);
        emit_aliens(out, out_size, selected, selected_count);
        return;
    }
    if (strcmp(mode, "LANE") == 0) {
        if (count != 3) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        int lane = 0;
        if (!parse_integer(tokens[2], 0, 7, &lane)) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        int total = order_by_id(game, selected);
        int index = 0;
        int picked = 0;
        while (index < total) {
            if (selected[index]->lane == lane) {
                selected[picked] = selected[index];
                picked += 1;
            }
            index += 1;
        }
        emit_aliens(out, out_size, selected, picked);
        return;
    }
    if (strcmp(mode, "RANGE") == 0) {
        if (count != 4) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        int low = 0;
        int high = 0;
        if (!parse_integer(tokens[2], 0, 100, &low) ||
            !parse_integer(tokens[3], 0, 100, &high) || low > high) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        int total = order_by_id(game, selected);
        int index = 0;
        int picked = 0;
        while (index < total) {
            int distance = selected[index]->distance;
            if (distance >= low && distance <= high) {
                selected[picked] = selected[index];
                picked += 1;
            }
            index += 1;
        }
        emit_aliens(out, out_size, selected, picked);
        return;
    }
    if (strcmp(mode, "ID") == 0) {
        if (count != 3) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        if (!valid_id(tokens[2])) {
            snprintf(out, out_size, "ERR ID");
            return;
        }
        int found = game_find_index(game, tokens[2]);
        if (found >= 0) {
            selected[0] = &game->aliens[found];
            selected_count = 1;
        }
        emit_aliens(out, out_size, selected, selected_count);
        return;
    }
    snprintf(out, out_size, "ERR ARG");
}
