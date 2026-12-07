#include "app.h"

void cmd_add(Store *st, const Tokens *t) {
    if (t->count < 5 || t->count > 7) {
        printf("ERR SYNTAX\n");
        return;
    }
    char eid[MAX_NAME];
    char kind[MAX_NAME];
    char cat[MAX_NAME];
    int amount = 0;
    int goal = 0;
    int prio = 50;
    const char *code = parse_id_tok(t->tok[1], eid);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    code = parse_kind_tok(t->tok[2], kind);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    code = parse_amount_tok(t->tok[3], &amount);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    code = parse_cat_tok(t->tok[4], cat);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    if (t->count >= 6) {
        code = parse_amount_tok(t->tok[5], &goal);
        if (code != NULL) {
            printf("ERR %s\n", code);
            return;
        }
    }
    if (t->count == 7) {
        code = parse_prio_tok(t->tok[6], &prio);
        if (code != NULL) {
            printf("ERR %s\n", code);
            return;
        }
    }
    if (store_has(st, eid)) {
        printf("ERR DUP\n");
        return;
    }
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    memcpy(entry.eid, eid, sizeof(entry.eid));
    memcpy(entry.kind, kind, sizeof(entry.kind));
    entry.amount = amount;
    memcpy(entry.cat, cat, sizeof(entry.cat));
    entry.goal = goal;
    entry.prio = prio;
    store_insert(st, &entry);
    Record rec;
    memset(&rec, 0, sizeof(rec));
    rec.op = OP_ADD;
    memcpy(rec.eid, eid, sizeof(rec.eid));
    store_push_history(st, &rec);
    printf("OK ADD %s %d\n", eid, store_count(st));
}

static const char *apply_field(Entry *target, const char *field, const char *raw) {
    if (strcmp(field, "kind") == 0) {
        char kind[MAX_NAME];
        const char *code = parse_kind_tok(raw, kind);
        if (code != NULL) {
            return code;
        }
        memcpy(target->kind, kind, sizeof(target->kind));
        return NULL;
    }
    if (strcmp(field, "amount") == 0 || strcmp(field, "goal") == 0) {
        int value = 0;
        const char *code = parse_amount_tok(raw, &value);
        if (code != NULL) {
            return code;
        }
        if (strcmp(field, "amount") == 0) {
            target->amount = value;
        } else {
            target->goal = value;
        }
        return NULL;
    }
    if (strcmp(field, "prio") == 0) {
        int value = 0;
        const char *code = parse_prio_tok(raw, &value);
        if (code != NULL) {
            return code;
        }
        target->prio = value;
        return NULL;
    }
    if (strcmp(field, "cat") == 0) {
        char cat[MAX_NAME];
        const char *code = parse_cat_tok(raw, cat);
        if (code != NULL) {
            return code;
        }
        memcpy(target->cat, cat, sizeof(target->cat));
        return NULL;
    }
    return "FIELD";
}

void cmd_set(Store *st, const Tokens *t) {
    if (t->count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    char eid[MAX_NAME];
    const char *code = parse_id_tok(t->tok[1], eid);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    if (!store_has(st, eid)) {
        printf("ERR MISSING\n");
        return;
    }
    char field[MAX_TOKEN];
    int i = 0;
    while (t->tok[2][i] != '\0' && i < MAX_TOKEN - 1) {
        char c = t->tok[2][i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        field[i] = c;
        i += 1;
    }
    field[i] = '\0';
    Entry *target = store_find(st, eid);
    Entry before;
    entry_copy(&before, target);
    const char *err = apply_field(target, field, t->tok[3]);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    Record rec;
    memset(&rec, 0, sizeof(rec));
    rec.op = OP_SET;
    memcpy(rec.eid, eid, sizeof(rec.eid));
    entry_copy(&rec.prev, &before);
    st->seq += 1;
    store_push_history(st, &rec);
    printf("OK SET %s %d\n", eid, store_count(st));
}

void cmd_del(Store *st, const Tokens *t) {
    if (t->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    char eid[MAX_NAME];
    const char *code = parse_id_tok(t->tok[1], eid);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    if (!store_has(st, eid)) {
        printf("ERR MISSING\n");
        return;
    }
    Entry old;
    memset(&old, 0, sizeof(old));
    store_remove(st, eid, &old);
    Record rec;
    memset(&rec, 0, sizeof(rec));
    rec.op = OP_DEL;
    memcpy(rec.eid, eid, sizeof(rec.eid));
    entry_copy(&rec.prev, &old);
    store_push_history(st, &rec);
    printf("OK DEL %s %d\n", eid, store_count(st));
}
