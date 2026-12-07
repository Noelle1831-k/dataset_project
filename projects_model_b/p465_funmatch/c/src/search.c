#include "common.h"

static int filter_order(const void *left_raw, const void *right_raw) {
    const Player *left = (const Player *)left_raw;
    const Player *right = (const Player *)right_raw;
    if (left->best_score != right->best_score) {
        return left->best_score > right->best_score ? -1 : 1;
    }
    return strcmp(left->name, right->name);
}

static int board_order(const void *left_raw, const void *right_raw) {
    const Player *left = (const Player *)left_raw;
    const Player *right = (const Player *)right_raw;
    if (left->best_score != right->best_score) {
        return left->best_score > right->best_score ? -1 : 1;
    }
    if (left->games != right->games) {
        return left->games > right->games ? -1 : 1;
    }
    return strcmp(left->name, right->name);
}

bool srch_matches(const Player *player, const char *theme,
                  const char *difficulty, int64_t min_score) {
    if (theme[0] != '\0' && strcmp(player->theme, theme) != 0) {
        return false;
    }
    if (difficulty[0] != '\0' && strcmp(player->difficulty, difficulty) != 0) {
        return false;
    }
    return player->best_score >= min_score;
}

void srch_handle_filter(Registry *registry, ParsedLine *line, Result *result) {
    const char *allowed[] = {"theme", "difficulty", "min_score"};
    if (lex_allow_only(line, allowed, 3) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    char theme[MAX_THEME] = "";
    char difficulty[MAX_DIFFICULTY] = "";
    int64_t min_score = 0;
    Field *field = lex_field(line, "theme");
    if (field != NULL && dom_theme(field->value, theme) != ST_OK) {
        result_error(result, ST_BAD_THEME);
        return;
    }
    field = lex_field(line, "difficulty");
    if (field != NULL && dom_difficulty(field->value, difficulty) != ST_OK) {
        result_error(result, ST_BAD_DIFFICULTY);
        return;
    }
    field = lex_field(line, "min_score");
    if (field != NULL && lex_parse_uint(field->value, &min_score) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Player selected[MAX_PLAYERS];
    int count = 0;
    for (int index = 0; index < registry->count; index += 1) {
        const Player *player = &registry->players[index];
        if (srch_matches(player, theme, difficulty, min_score)) {
            selected[count] = *player;
            count += 1;
        }
    }
    qsort(selected, (size_t)count, sizeof(Player), filter_order);
    met_render_filter(selected, count, result->text, sizeof(result->text));
    result->ok = true;
    result->status = ST_OK;
}

void srch_handle_leaderboard(Registry *registry, ParsedLine *line,
                             Result *result) {
    const char *allowed[] = {"top", "theme", "difficulty", "min_games"};
    if (lex_allow_only(line, allowed, 4) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Field *field = lex_field(line, "top");
    if (field == NULL) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    int64_t top = 0;
    if (lex_parse_uint(field->value, &top) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    if (top < 1 || top > 10) {
        result_error(result, ST_TOP);
        return;
    }
    char theme[MAX_THEME] = "";
    char difficulty[MAX_DIFFICULTY] = "";
    int64_t min_games = 0;
    field = lex_field(line, "theme");
    if (field != NULL && dom_theme(field->value, theme) != ST_OK) {
        result_error(result, ST_BAD_THEME);
        return;
    }
    field = lex_field(line, "difficulty");
    if (field != NULL && dom_difficulty(field->value, difficulty) != ST_OK) {
        result_error(result, ST_BAD_DIFFICULTY);
        return;
    }
    field = lex_field(line, "min_games");
    if (field != NULL && lex_parse_uint(field->value, &min_games) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Player ranked[MAX_PLAYERS];
    int count = 0;
    for (int index = 0; index < registry->count; index += 1) {
        const Player *player = &registry->players[index];
        const bool theme_ok = theme[0] == '\0' ||
                              strcmp(player->theme, theme) == 0;
        const bool difficulty_ok = difficulty[0] == '\0' ||
                                   strcmp(player->difficulty, difficulty) == 0;
        if (theme_ok && difficulty_ok && player->games >= min_games) {
            ranked[count] = *player;
            count += 1;
        }
    }
    qsort(ranked, (size_t)count, sizeof(Player), board_order);
    if (count > (int)top) {
        count = (int)top;
    }
    met_render_leaderboard(ranked, count, result->text, sizeof(result->text));
    result->ok = true;
    result->status = ST_OK;
}
