#include "app.h"

void add_hero(Store *store, History *history, const Tokens *args, Lines *out) {
    char buf[128];
    lines_clear(out);
    if (args->count != 6) {
        lines_push(out, "ERR ARGS");
        return;
    }
    const char *hid = args->items[0];
    const char *role = args->items[1];
    if (!valid_id(hid)) {
        lines_push(out, "ERR ID");
        return;
    }
    if (!valid_role(role)) {
        lines_push(out, "ERR ROLE");
        return;
    }
    ParseInt atk = parse_integer(args->items[2]);
    ParseInt dfn = parse_integer(args->items[3]);
    ParseInt util = parse_integer(args->items[4]);
    if (!(atk.ok && dfn.ok && util.ok)) {
        lines_push(out, "ERR STAT");
        return;
    }
    if (!(stat_ok(atk.value) && stat_ok(dfn.value) && stat_ok(util.value))) {
        lines_push(out, "ERR STAT");
        return;
    }
    if (!valid_name(args->items[5])) {
        lines_push(out, "ERR NAME");
        return;
    }
    if (store_find(store, hid) != NULL) {
        lines_push(out, "ERR DUP");
        return;
    }
    if (store->count >= MAX_HEROES) {
        lines_push(out, "ERR FULL");
        return;
    }
    Hero hero;
    strcpy(hero.hid, hid);
    strcpy(hero.role, role);
    hero.atk = atk.value;
    hero.dfn = dfn.value;
    hero.util = util.value;
    strcpy(hero.name, args->items[5]);
    history_record(history, store);
    store_add(store, &hero);
    snprintf(buf, sizeof(buf), "OK ADD %s", hid);
    lines_push(out, buf);
}

void update_hero(Store *store, History *history, const Tokens *args, Lines *out) {
    char buf[128];
    lines_clear(out);
    if (args->count != 3) {
        lines_push(out, "ERR ARGS");
        return;
    }
    const char *hid = args->items[0];
    const char *field = args->items[1];
    const char *value = args->items[2];
    if (!valid_id(hid)) {
        lines_push(out, "ERR ID");
        return;
    }
    Hero *hero = store_find(store, hid);
    if (hero == NULL) {
        lines_push(out, "ERR NOENT");
        return;
    }
    if (strcmp(field, "role") == 0) {
        if (!valid_role(value)) {
            lines_push(out, "ERR ROLE");
            return;
        }
        history_record(history, store);
        hero = store_find(store, hid);
        strcpy(hero->role, value);
    } else if (strcmp(field, "name") == 0) {
        if (!valid_name(value)) {
            lines_push(out, "ERR NAME");
            return;
        }
        history_record(history, store);
        hero = store_find(store, hid);
        strcpy(hero->name, value);
    } else if (strcmp(field, "atk") == 0 || strcmp(field, "defn") == 0 ||
               strcmp(field, "util") == 0) {
        ParseInt parsed = parse_integer(value);
        if (!parsed.ok || !stat_ok(parsed.value)) {
            lines_push(out, "ERR STAT");
            return;
        }
        history_record(history, store);
        hero = store_find(store, hid);
        if (strcmp(field, "atk") == 0) {
            hero->atk = parsed.value;
        } else if (strcmp(field, "defn") == 0) {
            hero->dfn = parsed.value;
        } else {
            hero->util = parsed.value;
        }
    } else {
        lines_push(out, "ERR FIELD");
        return;
    }
    clear_formation(store);
    snprintf(buf, sizeof(buf), "OK UPD %s %s", hid, field);
    lines_push(out, buf);
}

void delete_hero(Store *store, History *history, const Tokens *args, Lines *out) {
    char buf[128];
    lines_clear(out);
    if (args->count != 1) {
        lines_push(out, "ERR ARGS");
        return;
    }
    const char *hid = args->items[0];
    if (!valid_id(hid)) {
        lines_push(out, "ERR ID");
        return;
    }
    if (store_find(store, hid) == NULL) {
        lines_push(out, "ERR NOENT");
        return;
    }
    history_record(history, store);
    store_remove(store, hid);
    snprintf(buf, sizeof(buf), "OK DEL %s", hid);
    lines_push(out, buf);
}
