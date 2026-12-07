#include "app.h"

void format_hero(const Hero *hero, char *buf, size_t size) {
    snprintf(buf, size, "%s %s %d %d %d %s", hero->hid, hero->role,
             hero->atk, hero->dfn, hero->util, hero->name);
}

static void push_listing(Lines *out, const Hero *arr, int n) {
    char buf[128];
    snprintf(buf, sizeof(buf), "LIST %d", n);
    lines_push(out, buf);
    for (int i = 0; i < n; i += 1) {
        format_hero(&arr[i], buf, sizeof(buf));
        lines_push(out, buf);
    }
}

static void sort_top(Hero *arr, int n, const char *metric) {
    for (int i = 1; i < n; i += 1) {
        Hero key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            int lv = metric_value(&arr[j], metric);
            int rv = metric_value(&key, metric);
            bool move = false;
            if (lv < rv) {
                move = true;
            } else if (lv == rv && strcmp(arr[j].hid, key.hid) > 0) {
                move = true;
            }
            if (!move) {
                break;
            }
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = key;
    }
}

static void query_top(Store *store, int k, const char *metric, Lines *out) {
    Hero arr[MAX_HEROES];
    char buf[128];
    int n = store_sorted(store, arr);
    sort_top(arr, n, metric);
    if (k < n) {
        n = k;
    }
    snprintf(buf, sizeof(buf), "TOP %s %d", metric, n);
    lines_push(out, buf);
    for (int i = 0; i < n; i += 1) {
        snprintf(buf, sizeof(buf), "%s %d", arr[i].hid, metric_value(&arr[i], metric));
        lines_push(out, buf);
    }
}

void query_command(Store *store, const Tokens *args, Lines *out) {
    char buf[128];
    lines_clear(out);
    if (args->count == 0) {
        lines_push(out, "ERR ARGS");
        return;
    }
    const char *sub = args->items[0];
    if (strcmp(sub, "ALL") == 0) {
        if (args->count != 1) {
            lines_push(out, "ERR ARGS");
            return;
        }
        Hero arr[MAX_HEROES];
        int n = store_sorted(store, arr);
        push_listing(out, arr, n);
        return;
    }
    if (strcmp(sub, "ROLE") == 0) {
        if (args->count != 2) {
            lines_push(out, "ERR ARGS");
            return;
        }
        if (!valid_role(args->items[1])) {
            lines_push(out, "ERR ROLE");
            return;
        }
        Hero arr[MAX_HEROES];
        Hero keep[MAX_HEROES];
        int n = store_sorted(store, arr);
        int m = 0;
        for (int i = 0; i < n; i += 1) {
            if (strcmp(arr[i].role, args->items[1]) == 0) {
                keep[m] = arr[i];
                m += 1;
            }
        }
        push_listing(out, keep, m);
        return;
    }
    if (strcmp(sub, "RANGE") == 0) {
        if (args->count != 3) {
            lines_push(out, "ERR ARGS");
            return;
        }
        ParseInt low = parse_integer(args->items[1]);
        ParseInt high = parse_integer(args->items[2]);
        if (!(low.ok && high.ok)) {
            lines_push(out, "ERR RANGE");
            return;
        }
        if (low.value < 0 || high.value < 0 || low.value > high.value) {
            lines_push(out, "ERR RANGE");
            return;
        }
        Hero arr[MAX_HEROES];
        Hero keep[MAX_HEROES];
        int n = store_sorted(store, arr);
        int m = 0;
        for (int i = 0; i < n; i += 1) {
            int total = hero_total(&arr[i]);
            if (total >= low.value && total <= high.value) {
                keep[m] = arr[i];
                m += 1;
            }
        }
        push_listing(out, keep, m);
        return;
    }
    if (strcmp(sub, "TOP") == 0) {
        if (args->count != 3) {
            lines_push(out, "ERR ARGS");
            return;
        }
        ParseInt parsed = parse_integer(args->items[1]);
        if (!parsed.ok || parsed.value < 1 || parsed.value > MAX_HEROES) {
            lines_push(out, "ERR K");
            return;
        }
        if (!valid_metric(args->items[2])) {
            lines_push(out, "ERR ARGS");
            return;
        }
        query_top(store, parsed.value, args->items[2], out);
        return;
    }
    if (strcmp(sub, "ID") == 0) {
        if (args->count != 2) {
            lines_push(out, "ERR ARGS");
            return;
        }
        if (!valid_id(args->items[1])) {
            lines_push(out, "ERR ID");
            return;
        }
        Hero *hero = store_find(store, args->items[1]);
        if (hero == NULL) {
            lines_push(out, "ERR NOENT");
            return;
        }
        char rendered[128];
        format_hero(hero, rendered, sizeof(rendered));
        snprintf(buf, sizeof(buf), "HERO %s", rendered);
        lines_push(out, buf);
        return;
    }
    lines_push(out, "ERR CMD");
}
