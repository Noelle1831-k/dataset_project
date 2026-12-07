#include "app.h"

static void do_form(Store *store, const Tokens *args, Lines *out) {
    char ids[MAX_HEROES][TOKEN_CHARS];
    char buf[256];
    int id_count = 0;
    Breakdown info;
    lines_clear(out);
    if (args->count != 1) {
        lines_push(out, "ERR ARGS");
        return;
    }
    ParseInt parsed = parse_integer(args->items[0]);
    if (!parsed.ok || parsed.value < K_MIN || parsed.value > K_MAX) {
        lines_push(out, "ERR K");
        return;
    }
    memset(&info, 0, sizeof(info));
    if (!best_formation(store, parsed.value, ids, &id_count, &info)) {
        lines_push(out, "ERR NO_SOLUTION");
        return;
    }
    store->formationCount = id_count;
    store->formationScore = info.score;
    store->hasFormation = 1;
    for (int i = 0; i < id_count; i += 1) {
        strcpy(store->formation[i], ids[i]);
    }
    int used = snprintf(buf, sizeof(buf), "FORMATION %d", info.score);
    for (int i = 0; i < id_count && used < (int)sizeof(buf); i += 1) {
        used += snprintf(buf + used, sizeof(buf) - (size_t)used, " %s", ids[i]);
    }
    lines_push(out, buf);
}

static void do_eval(Store *store, const Tokens *args, Lines *out) {
    Hero chosen[MAX_HEROES];
    Breakdown info;
    lines_clear(out);
    if (args->count != 0) {
        lines_push(out, "ERR ARGS");
        return;
    }
    if (!store->hasFormation || store->formationCount == 0) {
        lines_push(out, "ERR NO_FORMATION");
        return;
    }
    int n = 0;
    for (int i = 0; i < store->formationCount; i += 1) {
        Hero *hero = store_find(store, store->formation[i]);
        if (hero == NULL) {
            lines_push(out, "ERR NO_FORMATION");
            return;
        }
        chosen[n] = *hero;
        n += 1;
    }
    breakdown(chosen, n, &info);
    eval_lines(&info, out);
}

static void do_init(Store *store, History *history, const Tokens *args, Lines *out) {
    lines_clear(out);
    if (args->count != 0) {
        lines_push(out, "ERR ARGS");
        return;
    }
    store_reset(store);
    history_reset(history);
    lines_push(out, "OK INIT");
}

void dispatch(Store *store, History *history, const Tokens *tokens, Lines *out) {
    const char *verb = tokens->items[0];
    Tokens args;
    args.count = 0;
    for (int i = 1; i < tokens->count; i += 1) {
        strcpy(args.items[args.count], tokens->items[i]);
        args.count += 1;
    }
    if (strcmp(verb, "INIT") == 0) {
        do_init(store, history, &args, out);
        return;
    }
    if (strcmp(verb, "ADD") == 0) {
        add_hero(store, history, &args, out);
        return;
    }
    if (strcmp(verb, "UPD") == 0) {
        update_hero(store, history, &args, out);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        delete_hero(store, history, &args, out);
        return;
    }
    if (strcmp(verb, "FORM") == 0) {
        do_form(store, &args, out);
        return;
    }
    if (strcmp(verb, "EVAL") == 0) {
        do_eval(store, &args, out);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        undo_command(store, history, &args, out);
        return;
    }
    if (strcmp(verb, "QUERY") == 0) {
        query_command(store, &args, out);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        lines_clear(out);
        if (args.count != 0) {
            lines_push(out, "ERR ARGS");
        } else {
            stats_lines(store, out);
        }
        return;
    }
    lines_clear(out);
    lines_push(out, "ERR CMD");
}

int main(void) {
    Store store;
    History history;
    Lines out;
    char line[512];
    store_reset(&store);
    history_reset(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            printf("BYE\n");
            return 0;
        }
        dispatch(&store, &history, &tokens, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
