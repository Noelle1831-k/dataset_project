#include "app.h"

void cmd_add(Store *store, History *history, const TokenList *tokens) {
    AddArgs args;
    Character ch;
    if (!parse_add(tokens, &args)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_class(args.cls)) {
        printf("ERR CLASS\n");
        return;
    }
    if (store_find(store, args.id) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (store->count >= MAX_ROSTER) {
        printf("ERR RANGE\n");
        return;
    }
    history_push(history, store);
    ch.id = args.id;
    snprintf(ch.name, NAME_LEN, "%s", args.name);
    snprintf(ch.cls, CLASS_LEN, "%s", args.cls);
    ch.power = args.power;
    ch.synergy = args.synergy;
    store_insert(store, &ch);
    printf("ADD OK %d\n", args.id);
}

void cmd_del(Store *store, History *history, const TokenList *tokens) {
    long long id = 0;
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tokens->items[1], &id) || !in_range(id, 1, 9999)) {
        printf("ERR ARGS\n");
        return;
    }
    if (store_find(store, (int)id) < 0) {
        printf("ERR NOENT\n");
        return;
    }
    history_push(history, store);
    store_remove(store, (int)id);
    printf("DEL OK %d\n", (int)id);
}

void cmd_set(Store *store, History *history, const TokenList *tokens) {
    SetArgs args;
    Character *ch;
    if (!parse_set(tokens, &args)) {
        printf("ERR ARGS\n");
        return;
    }
    ch = store_get(store, args.id);
    if (ch == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    history_push(history, store);
    ch = store_get(store, args.id);
    ch->power = args.power;
    ch->synergy = args.synergy;
    printf("SET OK %d\n", args.id);
}

void cmd_form(Store *store, History *history, const TokenList *tokens) {
    long long maxsize = 0;
    PartyResult result;
    int i;
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_maxsize(tokens, &maxsize) || !in_range(maxsize, 1, 8)) {
        printf("ERR RANGE\n");
        return;
    }
    history_push(history, store);
    result = build_party(store, (int)maxsize);
    store->party_size = result.size;
    for (i = 0; i < result.size; i += 1) {
        store->party[i] = result.ids[i];
    }
    printf("FORM %d %d", result.score, result.size);
    for (i = 0; i < result.size; i += 1) {
        printf(" %d", result.ids[i]);
    }
    printf("\n");
}

void cmd_eval(const Store *store) {
    int ids[MAX_PARTY];
    int n = store_party_sorted(store, ids, MAX_PARTY);
    ScoreParts parts = evaluate_party(store, ids, n);
    printf("EVAL %d %d %d %d %d\n", parts.total, parts.base, parts.pair,
           parts.bonus, store->party_size);
}

void cmd_undo(Store *store, History *history, const TokenList *tokens) {
    if (tokens->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!history_undo(history, store)) {
        printf("UNDO EMPTY\n");
        return;
    }
    printf("UNDO OK\n");
}
