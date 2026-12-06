#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_add(Store *st, History *hist, char **args, int argc) {
    if (argc != 5) {
        fail("ARGC");
        return;
    }
    if (!is_word(args[0], 24)) {
        fail("ID");
        return;
    }
    if (!is_medium(args[1])) {
        fail("MEDIUM");
        return;
    }
    if (!is_word(args[2], 32)) {
        fail("CULTURE");
        return;
    }
    int year = 0;
    if (!parse_integer(args[3], &year) || !valid_year(year)) {
        fail("YEAR");
        return;
    }
    int score = 0;
    if (!parse_integer(args[4], &score) || !valid_score(score)) {
        fail("SCORE");
        return;
    }
    if (store_has(st, args[0])) {
        fail("DUP_ID");
        return;
    }
    Item rec;
    memset(&rec, 0, sizeof(Item));
    strcpy(rec.id, args[0]);
    strcpy(rec.medium, args[1]);
    strcpy(rec.culture, args[2]);
    rec.year = year;
    rec.score = score;
    store_put(st, &rec);
    history_record(hist, 0, args[0], 0, NULL);
    printf("OK ADD %s %d\n", args[0], store_size(st));
}

void cmd_update(Store *st, History *hist, char **args, int argc) {
    if (argc != 2) {
        fail("ARGC");
        return;
    }
    if (!is_word(args[0], 24)) {
        fail("ID");
        return;
    }
    int score = 0;
    if (!parse_integer(args[1], &score) || !valid_score(score)) {
        fail("SCORE");
        return;
    }
    Item *rec = store_get(st, args[0]);
    if (rec == NULL) {
        fail("NO_ID");
        return;
    }
    int old = rec->score;
    rec->score = score;
    history_record(hist, 1, args[0], old, NULL);
    printf("OK UPDATE %s %d %d\n", args[0], old, score);
}

void cmd_delete(Store *st, History *hist, char **args, int argc) {
    if (argc != 1) {
        fail("ARGC");
        return;
    }
    if (!is_word(args[0], 24)) {
        fail("ID");
        return;
    }
    Item *rec = store_get(st, args[0]);
    if (rec == NULL) {
        fail("NO_ID");
        return;
    }
    Item saved = *rec;
    store_remove(st, args[0]);
    history_record(hist, 2, args[0], saved.score, &saved);
    printf("OK DEL %s %d\n", args[0], saved.score);
}
