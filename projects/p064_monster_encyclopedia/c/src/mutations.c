#include "app.h"

static int validate_value(const char *field, const char *raw, int *numeric,
                          ResultCode *code) {
    if (strcmp(field, "name") == 0 || strcmp(field, "family") == 0 ||
        strcmp(field, "weakness") == 0) {
        int limit = field_word_limit(field);
        if (is_word(raw, limit) == 0) {
            *code = RC_ARG;
            return 0;
        }
        *numeric = 0;
        return 1;
    }
    if (parse_uint(raw, numeric) == 0) {
        *code = RC_ARG;
        return 0;
    }
    int low = 0;
    int high = 0;
    field_bounds(field, &low, &high);
    if (*numeric < low || *numeric > high) {
        *code = RC_DOMAIN;
        return 0;
    }
    return 1;
}

static void read_field(const Monster *mon, const char *field, char *out, size_t cap) {
    if (strcmp(field, "name") == 0) {
        copy_token(out, cap, mon->name);
        return;
    }
    if (strcmp(field, "family") == 0) {
        copy_token(out, cap, mon->family);
        return;
    }
    if (strcmp(field, "weakness") == 0) {
        copy_token(out, cap, mon->weakness);
        return;
    }
    int value = mon->tier;
    if (strcmp(field, "hp") == 0) {
        value = mon->hp;
    } else if (strcmp(field, "atk") == 0) {
        value = mon->atk;
    } else if (strcmp(field, "def") == 0) {
        value = mon->dfn;
    } else if (strcmp(field, "reward") == 0) {
        value = mon->reward;
    }
    snprintf(out, cap, "%d", value);
}

static void apply_update(Monster *mon, const char *field, int numeric, const char *text) {
    if (strcmp(field, "name") == 0) {
        copy_token(mon->name, sizeof(mon->name), text);
    } else if (strcmp(field, "family") == 0) {
        copy_token(mon->family, sizeof(mon->family), text);
    } else if (strcmp(field, "tier") == 0) {
        mon->tier = numeric;
    } else if (strcmp(field, "hp") == 0) {
        mon->hp = numeric;
    } else if (strcmp(field, "atk") == 0) {
        mon->atk = numeric;
    } else if (strcmp(field, "def") == 0) {
        mon->dfn = numeric;
    } else if (strcmp(field, "reward") == 0) {
        mon->reward = numeric;
    } else {
        copy_token(mon->weakness, sizeof(mon->weakness), text);
    }
}

ResultCode add_monster(Store *state, char (*args)[MAX_TOKEN_LEN], int argc,
                       char *out, HistoryEntry *entry) {
    entry->op[0] = '\0';
    if (argc != 9) {
        return RC_ARG;
    }
    int mid = 0;
    if (parse_uint(args[0], &mid) == 0) {
        return RC_ARG;
    }
    if (mid < 1 || mid > 9999) {
        return RC_DOMAIN;
    }
    if (is_word(args[1], MON_NAME_MAX) == 0) {
        return RC_ARG;
    }
    if (is_word(args[2], FAMILY_MAX) == 0) {
        return RC_ARG;
    }
    int low_bounds[5] = {1, 1, 0, 0, 0};
    int high_bounds[5] = {10, 99999, 9999, 9999, 9999};
    int numbers[5];
    for (int slot = 0; slot < 5; slot += 1) {
        int value = 0;
        if (parse_uint(args[3 + slot], &value) == 0) {
            return RC_ARG;
        }
        if (value < low_bounds[slot] || value > high_bounds[slot]) {
            return RC_DOMAIN;
        }
        numbers[slot] = value;
    }
    if (is_word(args[8], WEAK_MAX) == 0) {
        return RC_ARG;
    }
    if (store_find(state, mid) != NULL) {
        return RC_DUP;
    }
    if (store_full(state) != 0) {
        return RC_FULL;
    }
    Monster mon;
    mon.mid = mid;
    copy_token(mon.name, sizeof(mon.name), args[1]);
    copy_token(mon.family, sizeof(mon.family), args[2]);
    mon.tier = numbers[0];
    mon.hp = numbers[1];
    mon.atk = numbers[2];
    mon.dfn = numbers[3];
    mon.reward = numbers[4];
    copy_token(mon.weakness, sizeof(mon.weakness), args[8]);
    mon.defeated = 0;
    store_insert(state, &mon);
    state->version += 1;
    buf_append(out, "ADD %d %d", mid, threat_score(&mon));
    return RC_OK;
}

ResultCode update_monster(Store *state, char (*args)[MAX_TOKEN_LEN], int argc,
                          char *out, HistoryEntry *entry) {
    entry->op[0] = '\0';
    if (argc != 3) {
        return RC_ARG;
    }
    int mid = 0;
    if (parse_uint(args[0], &mid) == 0) {
        return RC_ARG;
    }
    if (mid < 1 || mid > 9999) {
        return RC_DOMAIN;
    }
    const char *field = args[1];
    if (is_field(field) == 0) {
        return RC_FIELD;
    }
    Monster *mon = store_find(state, mid);
    if (mon == NULL) {
        return RC_NOENT;
    }
    int numeric = 0;
    ResultCode code = RC_OK;
    if (validate_value(field, args[2], &numeric, &code) == 0) {
        return code;
    }
    copy_token(entry->op, sizeof(entry->op), "UPDATE");
    entry->mid = mid;
    copy_token(entry->field, sizeof(entry->field), field);
    read_field(mon, field, entry->old_value, sizeof(entry->old_value));
    entry->reward = 0;
    apply_update(mon, field, numeric, args[2]);
    state->version += 1;
    buf_append(out, "UPDATE %d %s %s", mid, field, args[2]);
    return RC_OK;
}

ResultCode defeat_monster(Store *state, char (*args)[MAX_TOKEN_LEN], int argc,
                          char *out, HistoryEntry *entry) {
    entry->op[0] = '\0';
    if (argc != 1) {
        return RC_ARG;
    }
    int mid = 0;
    if (parse_uint(args[0], &mid) == 0) {
        return RC_ARG;
    }
    if (mid < 1 || mid > 9999) {
        return RC_DOMAIN;
    }
    Monster *mon = store_find(state, mid);
    if (mon == NULL) {
        return RC_NOENT;
    }
    if (mon->defeated != 0) {
        return RC_ALREADY;
    }
    mon->defeated = 1;
    state->defeats += 1;
    state->total_reward += mon->reward;
    state->version += 1;
    copy_token(entry->op, sizeof(entry->op), "DEFEAT");
    entry->mid = mid;
    entry->reward = mon->reward;
    buf_append(out, "DEFEAT %d %d %lld", mid, mon->reward, state->total_reward);
    return RC_OK;
}
