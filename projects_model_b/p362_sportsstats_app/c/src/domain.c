#include "common.h"

static const char *SPORTS[] = {"basketball", "football", "tennis", "running"};
static const char *RESULTS[] = {"win", "loss", "draw"};

bool dom_valid_sport(const char *sport) {
    for (size_t index = 0; index < sizeof(SPORTS) / sizeof(SPORTS[0]); index++) {
        if (strcmp(sport, SPORTS[index]) == 0) {
            return true;
        }
    }
    return false;
}

int64_t dom_impact(const Player *player) {
    return player->points * 2 + player->assists * 3 + player->wins * 5 + player->rating;
}

int64_t dom_efficiency(const Player *player) {
    if (player->minutes <= 0) {
        return 0;
    }
    return (player->points + 2 * player->assists + 3 * player->wins) * 100 /
           player->minutes;
}

int64_t dom_metric(const Player *player, const char *metric) {
    if (strcmp(metric, "impact") == 0) {
        return dom_impact(player);
    }
    if (strcmp(metric, "efficiency") == 0) {
        return dom_efficiency(player);
    }
    if (strcmp(metric, "points") == 0) {
        return player->points;
    }
    if (strcmp(metric, "assists") == 0) {
        return player->assists;
    }
    return player->minutes;
}

StatusCode dom_parse_register(const Parsed *parsed, Player *out) {
    static const char *required[] = {"id", "name", "sport", "team", "rating"};
    static const char *allowed[] = {"id", "name", "sport", "team", "rating"};
    StatusCode status = lex_require(parsed, required, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_unknown(parsed, allowed, 5);
    if (status != ST_OK) {
        return status;
    }
    char id[ID_SIZE];
    char name[NAME_SIZE];
    char team[TEAM_SIZE];
    int64_t rating;
    status = lex_ident(lex_get(parsed, "id"), "id", ID_SIZE - 1, id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(lex_get(parsed, "name"), "name", NAME_SIZE - 1, name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(lex_get(parsed, "team"), "team", TEAM_SIZE - 1, team);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(parsed, "rating"), 1, 100, "rating", &rating);
    if (status != ST_OK) {
        return status;
    }
    const char *sport = lex_get(parsed, "sport");
    if (!dom_valid_sport(sport)) {
        return err_status(ST_BAD_ARG, "sport=%s", sport);
    }
    memset(out, 0, sizeof(Player));
    memcpy(out->id, id, sizeof(out->id));
    memcpy(out->name, name, sizeof(out->name));
    memcpy(out->sport, sport, strlen(sport) + 1);
    memcpy(out->team, team, sizeof(out->team));
    out->rating = rating;
    return ST_OK;
}

StatusCode dom_parse_record(const Parsed *parsed, RecordValues *out) {
    static const char *required[] = {"id", "points", "assists", "minutes", "result"};
    static const char *allowed[] = {"id", "points", "assists", "minutes", "result"};
    StatusCode status = lex_require(parsed, required, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_unknown(parsed, allowed, 5);
    if (status != ST_OK) {
        return status;
    }
    const char *result = lex_get(parsed, "result");
    bool valid_result = false;
    for (size_t index = 0; index < sizeof(RESULTS) / sizeof(RESULTS[0]); index++) {
        if (strcmp(result, RESULTS[index]) == 0) {
            valid_result = true;
            break;
        }
    }
    if (!valid_result) {
        return err_status(ST_BAD_ARG, "result=%s", result);
    }
    memset(out, 0, sizeof(RecordValues));
    status = lex_ident(lex_get(parsed, "id"), "id", ID_SIZE - 1, out->id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(parsed, "points"), 0, 200, "points", &out->points);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(parsed, "assists"), 0, 100, "assists", &out->assists);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(lex_get(parsed, "minutes"), 1, 120, "minutes", &out->minutes);
    if (status != ST_OK) {
        return status;
    }
    memcpy(out->result, result, strlen(result) + 1);
    return ST_OK;
}

StatusCode dom_parse_update(const Parsed *parsed, UpdateValues *out) {
    static const char *required[] = {"id"};
    static const char *allowed[] = {"id", "name", "team", "rating"};
    StatusCode status = lex_require(parsed, required, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_unknown(parsed, allowed, 4);
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(UpdateValues));
    if (lex_has(parsed, "name")) {
        out->has_name = true;
        status = lex_ident(lex_get(parsed, "name"), "name", NAME_SIZE - 1, out->name);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(parsed, "team")) {
        out->has_team = true;
        status = lex_ident(lex_get(parsed, "team"), "team", TEAM_SIZE - 1, out->team);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(parsed, "rating")) {
        out->has_rating = true;
        status = lex_parse_int(lex_get(parsed, "rating"), 1, 100, "rating", &out->rating);
        if (status != ST_OK) {
            return status;
        }
    }
    if (!out->has_name && !out->has_team && !out->has_rating) {
        return err_status(ST_BAD_ARG, "missing=field");
    }
    return lex_ident(lex_get(parsed, "id"), "id", ID_SIZE - 1, out->id);
}
