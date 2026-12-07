#include "common.h"

StatusCode dom_name(const char *raw, char *out) {
    char trimmed[128];
    char lowered[128];
    text_trim(raw, trimmed, sizeof(trimmed));
    text_lower(trimmed, lowered, sizeof(lowered));
    const size_t length = strlen(lowered);
    if (length == 0 || length > MAX_NAME) {
        return ST_BAD_NAME;
    }
    for (size_t index = 0; index < length; index += 1) {
        const char character = lowered[index];
        const bool alpha = character >= 'a' && character <= 'z';
        const bool digit = character >= '0' && character <= '9';
        if (!alpha && !digit && character != '_' && character != '-') {
            return ST_BAD_NAME;
        }
    }
    strcpy(out, lowered);
    return ST_OK;
}

StatusCode dom_theme(const char *raw, char *out) {
    text_lower(raw, out, MAX_THEME);
    if (strcmp(out, "animals") == 0 || strcmp(out, "sports") == 0 ||
        strcmp(out, "emojis") == 0) {
        return ST_OK;
    }
    return ST_BAD_THEME;
}

StatusCode dom_difficulty(const char *raw, char *out) {
    text_lower(raw, out, MAX_DIFFICULTY);
    if (strcmp(out, "easy") == 0 || strcmp(out, "normal") == 0 ||
        strcmp(out, "hard") == 0) {
        return ST_OK;
    }
    return ST_BAD_DIFFICULTY;
}

Player dom_make_player(const char *name, const char *theme,
                       const char *difficulty) {
    Player player;
    memset(&player, 0, sizeof(player));
    snprintf(player.name, sizeof(player.name), "%s", name);
    snprintf(player.theme, sizeof(player.theme), "%s", theme);
    snprintf(player.difficulty, sizeof(player.difficulty), "%s", difficulty);
    return player;
}

int64_t dom_target_pairs(const char *difficulty) {
    if (strcmp(difficulty, "easy") == 0) {
        return 6;
    }
    if (strcmp(difficulty, "normal") == 0) {
        return 10;
    }
    return 15;
}

int64_t dom_multiplier(const char *difficulty) {
    if (strcmp(difficulty, "easy") == 0) {
        return 1;
    }
    if (strcmp(difficulty, "normal") == 0) {
        return 2;
    }
    return 3;
}

int64_t dom_score(int64_t moves, int64_t matches, int64_t time_ms,
                  const char *difficulty) {
    const int64_t target = dom_target_pairs(difficulty);
    int64_t base = matches * 100;
    if (matches == target) {
        base += 400;
    }
    const int64_t idle = moves > matches ? moves - matches : 0;
    const int64_t penalty = idle * 6 + (time_ms / 1000) * 2;
    const int64_t score = (base - penalty) * dom_multiplier(difficulty);
    return score > 0 ? score : 0;
}

StatusCode dom_validate_game(const Player *player, int64_t moves,
                             int64_t matches, int64_t time_ms) {
    if (moves < 1 || moves > 1000) {
        return ST_MOVES;
    }
    if (matches < 0 || matches > dom_target_pairs(player->difficulty)) {
        return ST_MATCHES;
    }
    if (time_ms < 1 || time_ms > 3600000) {
        return ST_TIME;
    }
    return ST_OK;
}
