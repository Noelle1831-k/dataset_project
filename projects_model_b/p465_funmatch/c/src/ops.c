#include "common.h"

static Field *required_field(ParsedLine *line, const char *key, Result *result) {
    Field *field = lex_field(line, key);
    if (field == NULL) {
        result_error(result, ST_BAD_ARG);
    }
    return field;
}

void ops_register(Registry *registry, Journal *journal, ParsedLine *line,
                  Result *result) {
    const char *allowed[] = {"name", "theme", "difficulty"};
    if (lex_allow_only(line, allowed, 3) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Field *field = required_field(line, "name", result);
    if (field == NULL) {
        return;
    }
    char name[MAX_NAME + 1];
    if (dom_name(field->value, name) != ST_OK) {
        result_error(result, ST_BAD_NAME);
        return;
    }
    field = required_field(line, "theme", result);
    if (field == NULL) {
        return;
    }
    char theme[MAX_THEME];
    if (dom_theme(field->value, theme) != ST_OK) {
        result_error(result, ST_BAD_THEME);
        return;
    }
    field = required_field(line, "difficulty", result);
    if (field == NULL) {
        return;
    }
    char difficulty[MAX_DIFFICULTY];
    if (dom_difficulty(field->value, difficulty) != ST_OK) {
        result_error(result, ST_BAD_DIFFICULTY);
        return;
    }
    if (reg_find(registry, name) != NULL) {
        result_error(result, ST_DUPLICATE);
        return;
    }
    if (!jrn_record(journal, registry, "REGISTER")) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    const Player player = dom_make_player(name, theme, difficulty);
    reg_add(registry, &player);
    snprintf(result->text, sizeof(result->text),
             "OK REGISTER name=%s theme=%s difficulty=%s",
             name, theme, difficulty);
    result->ok = true;
}

void ops_update(Registry *registry, Journal *journal, ParsedLine *line,
                Result *result) {
    const char *allowed[] = {"name", "theme", "difficulty"};
    if (lex_allow_only(line, allowed, 3) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Field *field = required_field(line, "name", result);
    if (field == NULL) {
        return;
    }
    char name[MAX_NAME + 1];
    if (dom_name(field->value, name) != ST_OK) {
        result_error(result, ST_BAD_NAME);
        return;
    }
    Field *theme_field = lex_field(line, "theme");
    Field *difficulty_field = lex_field(line, "difficulty");
    if (theme_field == NULL && difficulty_field == NULL) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    char theme[MAX_THEME] = "";
    char difficulty[MAX_DIFFICULTY] = "";
    if (theme_field != NULL && dom_theme(theme_field->value, theme) != ST_OK) {
        result_error(result, ST_BAD_THEME);
        return;
    }
    if (difficulty_field != NULL &&
        dom_difficulty(difficulty_field->value, difficulty) != ST_OK) {
        result_error(result, ST_BAD_DIFFICULTY);
        return;
    }
    Player *player = reg_find(registry, name);
    if (player == NULL) {
        result_error(result, ST_NOT_FOUND);
        return;
    }
    if (!jrn_record(journal, registry, "UPDATE")) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    if (theme_field != NULL) {
        snprintf(player->theme, sizeof(player->theme), "%s", theme);
    }
    if (difficulty_field != NULL) {
        snprintf(player->difficulty, sizeof(player->difficulty), "%s", difficulty);
    }
    snprintf(result->text, sizeof(result->text),
             "OK UPDATE name=%s theme=%s difficulty=%s",
             name, player->theme, player->difficulty);
    result->ok = true;
}

void ops_remove(Registry *registry, Journal *journal, ParsedLine *line,
                Result *result) {
    const char *allowed[] = {"name"};
    if (lex_allow_only(line, allowed, 1) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Field *field = required_field(line, "name", result);
    if (field == NULL) {
        return;
    }
    char name[MAX_NAME + 1];
    if (dom_name(field->value, name) != ST_OK) {
        result_error(result, ST_BAD_NAME);
        return;
    }
    if (reg_find(registry, name) == NULL) {
        result_error(result, ST_NOT_FOUND);
        return;
    }
    if (!jrn_record(journal, registry, "REMOVE")) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    reg_remove(registry, name);
    snprintf(result->text, sizeof(result->text), "OK REMOVE name=%s", name);
    result->ok = true;
}

void ops_play(Registry *registry, Journal *journal, ParsedLine *line,
              Result *result) {
    const char *allowed[] = {"player", "moves", "matches", "time_ms"};
    if (lex_allow_only(line, allowed, 4) != ST_OK) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    Field *field = required_field(line, "player", result);
    if (field == NULL) {
        return;
    }
    char name[MAX_NAME + 1];
    if (dom_name(field->value, name) != ST_OK) {
        result_error(result, ST_BAD_NAME);
        return;
    }
    int64_t moves = 0;
    int64_t matches = 0;
    int64_t time_ms = 0;
    field = required_field(line, "moves", result);
    if (field == NULL || lex_parse_uint(field->value, &moves) != ST_OK) {
        if (field != NULL) {
            result_error(result, ST_BAD_ARG);
        }
        return;
    }
    field = required_field(line, "matches", result);
    if (field == NULL || lex_parse_uint(field->value, &matches) != ST_OK) {
        if (field != NULL) {
            result_error(result, ST_BAD_ARG);
        }
        return;
    }
    field = required_field(line, "time_ms", result);
    if (field == NULL || lex_parse_uint(field->value, &time_ms) != ST_OK) {
        if (field != NULL) {
            result_error(result, ST_BAD_ARG);
        }
        return;
    }
    Player *player = reg_find(registry, name);
    if (player == NULL) {
        result_error(result, ST_NOT_FOUND);
        return;
    }
    const StatusCode game_status = dom_validate_game(player, moves, matches, time_ms);
    if (game_status != ST_OK) {
        result_error(result, game_status);
        return;
    }
    const int64_t score = dom_score(moves, matches, time_ms, player->difficulty);
    if (!jrn_record(journal, registry, "PLAY")) {
        result_error(result, ST_BAD_ARG);
        return;
    }
    player->games += 1;
    player->total_moves += moves;
    player->total_matches += matches;
    player->total_time_ms += time_ms;
    if (matches == dom_target_pairs(player->difficulty)) {
        player->completed_games += 1;
    }
    player->last_score = score;
    const int64_t new_best = score > player->best_score ? 1 : 0;
    if (new_best == 1) {
        player->best_score = score;
    }
    snprintf(result->text, sizeof(result->text),
             "OK PLAY name=%s score=%" PRId64 " best=%" PRId64
             " new_best=%" PRId64,
             name, score, player->best_score, new_best);
    result->ok = true;
}
