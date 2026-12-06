#include "app.h"

void do_add(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *pid = args[0];
    if (!is_ident(pid)) {
        printf("ERR ID\n");
        return;
    }
    int slot = category_index(args[1]);
    if (slot < 0) {
        printf("ERR CAT\n");
        return;
    }
    int level = 0;
    if (!parse_level(args[2], &level)) {
        printf("ERR LEVEL\n");
        return;
    }
    if (!is_text_token(args[3])) {
        printf("ERR TEXT\n");
        return;
    }
    if (store_find(store, pid) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (store_size(store) >= MAX_PHRASES) {
        printf("ERR FULL\n");
        return;
    }
    Image image;
    image_of(NULL, &image);
    journal_push(journal, pid, "ADD", &image);
    Record rec;
    make_record(&rec, pid, CATEGORIES[slot], level, args[3], 0);
    store_put(store, &rec);
    printf("OK ADD %s\n", pid);
}

void do_upd(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *pid = args[0];
    if (!is_ident(pid)) {
        printf("ERR ID\n");
        return;
    }
    int slot = field_index(args[1]);
    if (slot < 0) {
        printf("ERR FIELD\n");
        return;
    }
    Record *rec = store_get(store, pid);
    if (rec == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    const char *value = args[2];
    int cat_slot = -1;
    int level = 0;
    int mastery = 0;
    if (slot == 0) {
        cat_slot = category_index(value);
        if (cat_slot < 0) {
            printf("ERR CAT\n");
            return;
        }
    } else if (slot == 1) {
        if (!parse_level(value, &level)) {
            printf("ERR LEVEL\n");
            return;
        }
    } else if (slot == 2) {
        if (!parse_mastery(value, &mastery)) {
            printf("ERR VALUE\n");
            return;
        }
    } else if (!is_text_token(value)) {
        printf("ERR TEXT\n");
        return;
    }
    Image image;
    image_of(rec, &image);
    journal_push(journal, pid, "UPD", &image);
    if (slot == 0) {
        strcpy(rec->cat, CATEGORIES[cat_slot]);
    } else if (slot == 1) {
        rec->level = level;
    } else if (slot == 2) {
        rec->mastery = mastery;
    } else {
        strcpy(rec->text, value);
    }
    printf("OK UPD %s\n", pid);
}

void do_del(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *pid = args[0];
    if (!is_ident(pid)) {
        printf("ERR ID\n");
        return;
    }
    Record *rec = store_get(store, pid);
    if (rec == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    Image image;
    image_of(rec, &image);
    journal_push(journal, pid, "DEL", &image);
    store_drop(store, pid);
    printf("OK DEL %s\n", pid);
}

void do_quiz(Store *store, Journal *journal, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *pid = args[0];
    if (!is_ident(pid)) {
        printf("ERR ID\n");
        return;
    }
    int delta = 0;
    if (!parse_int_token(args[1], &delta)) {
        printf("ERR ARG\n");
        return;
    }
    if (delta < -QUIZ_LIMIT || delta > QUIZ_LIMIT) {
        printf("ERR ARG\n");
        return;
    }
    Record *rec = store_get(store, pid);
    if (rec == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    Image image;
    image_of(rec, &image);
    journal_push(journal, pid, "QUIZ", &image);
    store->attempts += 1;
    int next = rec->mastery + delta;
    if (next > MASTERY_MAX) {
        next = MASTERY_MAX;
    }
    if (next < MASTERY_MIN) {
        next = MASTERY_MIN;
    }
    rec->mastery = next;
    printf("OK QUIZ %s %d\n", pid, next);
}
