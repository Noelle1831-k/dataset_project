#include "app.h"

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void copy_event(Event *target, const Event *source) {
    target->eid = source->eid;
    target->score = source->score;
    target->ts = source->ts;
    memcpy(target->host, source->host, HOST_MAX + 1);
    memcpy(target->cat, source->cat, CAT_MAX + 1);
}

void cmd_add(Store *store, const TokenList *args) {
    if (args->count != 5) {
        emit_error("E_CMD");
        return;
    }
    int eid = 0;
    if (!parse_integer(args->items[0], 1, ID_MAX, &eid)) {
        emit_error("E_ID");
        return;
    }
    if (!valid_host(args->items[1])) {
        emit_error("E_HOST");
        return;
    }
    if (!valid_category(args->items[2])) {
        emit_error("E_CAT");
        return;
    }
    int score = 0;
    if (!parse_integer(args->items[3], SCORE_MIN, SCORE_MAX, &score)) {
        emit_error("E_SCORE");
        return;
    }
    int ts = 0;
    if (!parse_integer(args->items[4], 0, TS_MAX, &ts)) {
        emit_error("E_TS");
        return;
    }
    if (has_event(store, eid)) {
        emit_error("E_DUP");
        return;
    }
    Event event;
    event.eid = eid;
    event.score = score;
    event.ts = ts;
    memset(event.host, 0, HOST_MAX + 1);
    memset(event.cat, 0, CAT_MAX + 1);
    memcpy(event.host, args->items[1], strlen(args->items[1]));
    memcpy(event.cat, args->items[2], strlen(args->items[2]));
    insert_event(store, &event);
    record_step(store, 0, &event);
    printf("OK ADD %d\n", eid);
}

void cmd_update(Store *store, const TokenList *args) {
    if (args->count != 3) {
        emit_error("E_CMD");
        return;
    }
    int eid = 0;
    if (!parse_integer(args->items[0], 1, ID_MAX, &eid)) {
        emit_error("E_ID");
        return;
    }
    Event *existing = find_event(store, eid);
    if (existing == NULL) {
        emit_error("E_NOENT");
        return;
    }
    const char *field = args->items[1];
    const char *raw = args->items[2];
    Event fresh;
    copy_event(&fresh, existing);
    if (strcmp(field, "score") == 0) {
        int value = 0;
        if (!parse_integer(raw, SCORE_MIN, SCORE_MAX, &value)) {
            emit_error("E_SCORE");
            return;
        }
        fresh.score = value;
    } else if (strcmp(field, "ts") == 0) {
        int value = 0;
        if (!parse_integer(raw, 0, TS_MAX, &value)) {
            emit_error("E_TS");
            return;
        }
        fresh.ts = value;
    } else if (strcmp(field, "host") == 0) {
        if (!valid_host(raw)) {
            emit_error("E_HOST");
            return;
        }
        memset(fresh.host, 0, HOST_MAX + 1);
        memcpy(fresh.host, raw, strlen(raw));
    } else if (strcmp(field, "cat") == 0) {
        if (!valid_category(raw)) {
            emit_error("E_CAT");
            return;
        }
        memset(fresh.cat, 0, CAT_MAX + 1);
        memcpy(fresh.cat, raw, strlen(raw));
    } else {
        emit_error("E_FIELD");
        return;
    }
    record_step(store, 1, existing);
    replace_event(store, &fresh);
    printf("OK UPDATE %d\n", eid);
}

void cmd_del(Store *store, const TokenList *args) {
    if (args->count != 1) {
        emit_error("E_CMD");
        return;
    }
    int eid = 0;
    if (!parse_integer(args->items[0], 1, ID_MAX, &eid)) {
        emit_error("E_ID");
        return;
    }
    Event *existing = find_event(store, eid);
    if (existing == NULL) {
        emit_error("E_NOENT");
        return;
    }
    record_step(store, 1, existing);
    remove_event(store, eid);
    printf("OK DEL %d\n", eid);
}
