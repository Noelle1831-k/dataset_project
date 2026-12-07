#include "app.h"

static const int FIELD_LO[FIELD_COUNT] = {1, 0, 0, 0, 0};
static const int FIELD_HI[FIELD_COUNT] = {100000, 10000, 10000, 200, 100};

int cyclomatic(const Item *item) {
    return 1 + item->branches + item->loops;
}

int penalty_of(const Item *item) {
    return item->depth * item->depth;
}

int score_of(const Item *item) {
    return 10 * cyclomatic(item) + 4 * penalty_of(item) + item->dupes;
}

const char *grade_of(int score) {
    if (score >= 150) {
        return "CRITICAL";
    }
    if (score >= 90) {
        return "HIGH";
    }
    if (score >= 50) {
        return "MEDIUM";
    }
    if (score >= 20) {
        return "LOW";
    }
    return "SIMPLE";
}

static void add_part(char *buf, size_t cap, int *count, const char *text) {
    size_t used = strlen(buf);
    const char *sep = (*count > 0) ? "+" : "";
    if (used < cap) {
        snprintf(buf + used, cap - used, "%s%s", sep, text);
    }
    *count += 1;
}

void hints_of(const Item *item, char *buf, size_t cap) {
    int count = 0;
    buf[0] = '\0';
    if (cyclomatic(item) >= 12) {
        add_part(buf, cap, &count, "SPLIT_FUNCTIONS");
    }
    if (item->depth >= 4) {
        add_part(buf, cap, &count, "REDUCE_NESTING");
    }
    if (item->dupes >= 25) {
        add_part(buf, cap, &count, "EXTRACT_HELPERS");
    }
    if (item->loops >= 4) {
        add_part(buf, cap, &count, "LIMIT_LOOPS");
    }
    if (item->loc >= 400) {
        add_part(buf, cap, &count, "MODULARIZE");
    }
    if (count == 0) {
        snprintf(buf, cap, "NONE");
    }
}

void cmd_add(Store *store, History *hist, char **tok, int count) {
    int values[FIELD_COUNT];
    int idx = 0;
    Action action;
    Item *item = NULL;
    int score = 0;
    if (!need_args(count, 8)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!valid_id(tok[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_name(tok[2])) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    for (idx = 0; idx < FIELD_COUNT; idx += 1) {
        int status = parse_int(tok[3 + idx], FIELD_LO[idx], FIELD_HI[idx],
                               &values[idx]);
        if (status != PARSE_OK) {
            printf("ERR %s\n", parse_error(status));
            return;
        }
    }
    if (store_has(store, tok[1])) {
        printf("ERR DUPLICATE_ID\n");
        return;
    }
    item = item_new(tok[1], tok[2], values[0], values[1], values[2],
                    values[3], values[4]);
    if (item == NULL || !store_put(store, item)) {
        item_free(item);
        printf("ERR CAPACITY\n");
        return;
    }
    memset(&action, 0, sizeof(action));
    action.kind = ACT_ADD;
    strncpy(action.id, tok[1], ID_MAX);
    history_push(hist, action);
    score = score_of(item);
    printf("OK ADD %s %d %s\n", item->id, score, grade_of(score));
}

void cmd_update(Store *store, History *hist, char **tok, int count) {
    int field = -1;
    int value = 0;
    int status = PARSE_BAD;
    int old_value = 0;
    Action action;
    Item *item = NULL;
    if (!need_args(count, 4)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!valid_id(tok[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    field = field_index(tok[2]);
    if (field < 0) {
        printf("ERR BAD_FIELD\n");
        return;
    }
    status = parse_int(tok[3], FIELD_LO[field], FIELD_HI[field], &value);
    if (status != PARSE_OK) {
        printf("ERR %s\n", parse_error(status));
        return;
    }
    item = store_get(store, tok[1]);
    if (item == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    old_value = item_get_field(item, field);
    item_set_field(item, field, value);
    memset(&action, 0, sizeof(action));
    action.kind = ACT_UPDATE;
    strncpy(action.id, tok[1], ID_MAX);
    action.field = field;
    action.old_value = old_value;
    history_push(hist, action);
    printf("OK UPDATE %s %d %s\n", item->id, score_of(item),
           grade_of(score_of(item)));
}

void cmd_del(Store *store, History *hist, char **tok, int count) {
    Action action;
    Item *item = NULL;
    Item *snapshot = NULL;
    if (!need_args(count, 2)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!valid_id(tok[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    item = store_get(store, tok[1]);
    if (item == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    snapshot = item_clone(item);
    store_remove(store, tok[1]);
    memset(&action, 0, sizeof(action));
    action.kind = ACT_DEL;
    strncpy(action.id, tok[1], ID_MAX);
    action.snapshot = snapshot;
    history_push(hist, action);
    printf("OK DEL %s\n", tok[1]);
}

void cmd_compute(Store *store, char **tok, int count) {
    Item *item = NULL;
    char hints[256];
    int score = 0;
    if (!need_args(count, 2)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!valid_id(tok[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    item = store_get(store, tok[1]);
    if (item == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    score = score_of(item);
    hints_of(item, hints, sizeof(hints));
    printf("COMPLEX %s %d %d %d %d %d %s %s\n", item->id, cyclomatic(item),
           item->loc, item->depth, item->dupes, score, grade_of(score), hints);
}
