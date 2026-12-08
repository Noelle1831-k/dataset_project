#include "common.h"

static StatusCode parse_pairs(char *tokens[], int count, Pair pairs[], int *out_count) {
    int used = 0;
    for (int index = 0; index < count; index += 1) {
        char *token = tokens[index];
        char *mark = strchr(token, '=');
        if (mark == NULL || strchr(mark + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *mark = '\0';
        char *key = token;
        char *value = mark + 1;
        if (*key == '\0' || *value == '\0') {
            return ST_SYNTAX;
        }
        for (int seen = 0; seen < used; seen += 1) {
            if (strcmp(pairs[seen].key, key) == 0) {
                return ST_SYNTAX;
            }
        }
        if (used >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        pairs[used].key = key;
        pairs[used].value = value;
        used += 1;
    }
    *out_count = used;
    return ST_OK;
}

static StatusCode require_fields(const Pair pairs[], int count, const char *const required[],
                                int required_count, const char *const allowed[], int allowed_count) {
    for (int index = 0; index < count; index += 1) {
        bool known = false;
        for (int slot = 0; slot < allowed_count; slot += 1) {
            if (strcmp(pairs[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    for (int slot = 0; slot < required_count; slot += 1) {
        bool found = false;
        for (int index = 0; index < count; index += 1) {
            if (strcmp(pairs[index].key, required[slot]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static const char *pair_value(const Pair pairs[], int count, const char *key) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(pairs[index].key, key) == 0) {
            return pairs[index].value;
        }
    }
    return NULL;
}

static StatusCode handle_found(Registry *registry, Journal *journal, const Pair pairs[], int count) {
    static const char *const keys[] = {"id", "house", "gold", "grain"};
    StatusCode status = require_fields(pairs, count, keys, 4, keys, 4);
    if (status != ST_OK) {
        return status;
    }
    char kid[16];
    char house[13];
    int64_t gold = 0;
    int64_t grain = 0;
    status = lex_decode_id(pair_value(pairs, count, "id"), kid, sizeof(kid));
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_house(pair_value(pairs, count, "house"), house, sizeof(house));
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(pair_value(pairs, count, "gold"), 0, MAX_RESOURCE, &gold);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(pair_value(pairs, count, "grain"), 0, MAX_RESOURCE, &grain);
    if (status != ST_OK) {
        return status;
    }
    return ops_found(registry, journal, kid, house, gold, grain);
}

static StatusCode handle_develop(Registry *registry, Journal *journal, const Pair pairs[], int count) {
    static const char *const keys[] = {"id", "asset"};
    StatusCode status = require_fields(pairs, count, keys, 2, keys, 2);
    if (status != ST_OK) {
        return status;
    }
    char kid[16];
    char asset[16];
    status = lex_decode_id(pair_value(pairs, count, "id"), kid, sizeof(kid));
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_asset(pair_value(pairs, count, "asset"), asset, sizeof(asset));
    if (status != ST_OK) {
        return status;
    }
    return ops_develop(registry, journal, kid, asset);
}

static StatusCode handle_recruit(Registry *registry, Journal *journal, const Pair pairs[], int count) {
    static const char *const keys[] = {"id", "troops"};
    StatusCode status = require_fields(pairs, count, keys, 2, keys, 2);
    if (status != ST_OK) {
        return status;
    }
    char kid[16];
    int64_t troops = 0;
    status = lex_decode_id(pair_value(pairs, count, "id"), kid, sizeof(kid));
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(pair_value(pairs, count, "troops"), 1, MAX_TROOPS, &troops);
    if (status != ST_OK) {
        return status;
    }
    return ops_recruit(registry, journal, kid, troops);
}

static StatusCode handle_march(Registry *registry, Journal *journal, const Pair pairs[], int count) {
    static const char *const keys[] = {"id", "target", "troops"};
    StatusCode status = require_fields(pairs, count, keys, 3, keys, 3);
    if (status != ST_OK) {
        return status;
    }
    char kid[16];
    char name[8];
    int64_t troops = 0;
    int index = 0;
    status = lex_decode_id(pair_value(pairs, count, "id"), kid, sizeof(kid));
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(pair_value(pairs, count, "troops"), 1, MAX_TROOPS, &troops);
    if (status != ST_OK) {
        return status;
    }
    status = dom_parse_territory(pair_value(pairs, count, "target"), &index, name, sizeof(name));
    if (status != ST_OK) {
        return status;
    }
    return ops_march(registry, journal, kid, index, name, troops);
}

static StatusCode handle_rollback(Registry *registry, Journal *journal, const Pair pairs[], int count) {
    static const char *const keys[] = {"steps"};
    StatusCode status = require_fields(pairs, count, keys, 1, keys, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    int64_t restored = 0;
    int64_t turn = 0;
    status = lex_decode_int(pair_value(pairs, count, "steps"), 1, MAX_RESOURCE, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(journal, registry, steps, &restored, &turn);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK restored=%" PRId64 " turn=%" PRId64 "\n", restored, turn);
    return ST_OK;
}

static StatusCode handle_rank(Registry *registry, const Pair pairs[], int count) {
    static const char *const required[] = {"k"};
    static const char *const allowed[] = {"k", "by", "min", "max"};
    StatusCode status = require_fields(pairs, count, required, 1, allowed, 4);
    if (status != ST_OK) {
        return status;
    }
    int64_t k = 0;
    status = lex_decode_int(pair_value(pairs, count, "k"), 1, 1000, &k);
    if (status != ST_OK) {
        return status;
    }
    const char *by = pair_value(pairs, count, "by");
    char field[16] = "score";
    if (by != NULL) {
        size_t length = strlen(by);
        if (length >= sizeof(field)) {
            return ST_RANGE;
        }
        for (size_t index = 0; index <= length; index += 1) {
            field[index] = (char)tolower((unsigned char)by[index]);
        }
    }
    int code = 0;
    if (strcmp(field, "score") == 0) {
        code = 0;
    } else if (strcmp(field, "troops") == 0) {
        code = 1;
    } else if (strcmp(field, "gold") == 0) {
        code = 2;
    } else {
        return ST_RANGE;
    }
    int64_t low = 0;
    int64_t high = MAX_QUERY;
    const char *minimum = pair_value(pairs, count, "min");
    if (minimum != NULL) {
        status = lex_decode_int(minimum, 0, MAX_RESOURCE, &low);
        if (status != ST_OK) {
            return status;
        }
    }
    const char *maximum = pair_value(pairs, count, "max");
    if (maximum != NULL) {
        status = lex_decode_int(maximum, 0, MAX_QUERY, &high);
        if (status != ST_OK) {
            return status;
        }
    }
    if (low > high) {
        return ST_RANGE;
    }
    return srch_leaderboard(registry, code, k, low, high);
}

static StatusCode handle_report(Registry *registry, Journal *journal, const Pair pairs[], int count) {
    static const char *const allowed[] = {"id"};
    StatusCode status = require_fields(pairs, count, NULL, 0, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *id = pair_value(pairs, count, "id");
    if (id != NULL) {
        char kid[16];
        status = lex_decode_id(id, kid, sizeof(kid));
        if (status != ST_OK) {
            return status;
        }
        Kingdom *kingdom = reg_get(registry, kid);
        if (kingdom == NULL) {
            return ST_NOT_FOUND;
        }
        met_print_kingdom(kingdom);
        met_print_assets(kingdom);
        return ST_OK;
    }
    size_t realm_count = reg_size(registry);
    int64_t *scores = NULL;
    if (realm_count > 0) {
        scores = (int64_t *)malloc(realm_count * sizeof(int64_t));
        if (scores == NULL) {
            return ST_LIMIT;
        }
    }
    for (size_t index = 0; index < realm_count; index += 1) {
        scores[index] = dom_score(&registry->items[index]);
    }
    met_print_report(registry, journal, scores, realm_count);
    free(scores);
    return ST_OK;
}

static StatusCode dispatch(Registry *registry, Journal *journal, char *line, bool *stop) {
    char *tokens[MAX_TOKENS];
    int count = lex_split_line(line, tokens, MAX_TOKENS);
    if (count < 0) {
        return ST_SYNTAX;
    }
    if (count == 0) {
        return ST_OK;
    }
    if (!lex_is_command_word(tokens[0])) {
        return ST_SYNTAX;
    }
    if (strlen(tokens[0]) >= 16) {
        return ST_SYNTAX;
    }
    char command[16];
    for (size_t index = 0; index <= strlen(tokens[0]); index += 1) {
        command[index] = (char)toupper((unsigned char)tokens[0][index]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (count > 1) {
            return ST_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    Pair pairs[MAX_TOKENS];
    int pair_count = 0;
    StatusCode status = parse_pairs(tokens + 1, count - 1, pairs, &pair_count);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(command, "FOUND") == 0) {
        return handle_found(registry, journal, pairs, pair_count);
    }
    if (strcmp(command, "DEVELOP") == 0) {
        return handle_develop(registry, journal, pairs, pair_count);
    }
    if (strcmp(command, "RECRUIT") == 0) {
        return handle_recruit(registry, journal, pairs, pair_count);
    }
    if (strcmp(command, "MARCH") == 0) {
        return handle_march(registry, journal, pairs, pair_count);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return handle_rollback(registry, journal, pairs, pair_count);
    }
    if (strcmp(command, "RANK") == 0) {
        return handle_rank(registry, pairs, pair_count);
    }
    if (strcmp(command, "REPORT") == 0) {
        return handle_report(registry, journal, pairs, pair_count);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        bool stop = false;
        StatusCode status = dispatch(&registry, &journal, line, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        if (stop) {
            break;
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
