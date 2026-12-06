#include "app.h"

static int check_id(char *tok, int *value) {
    if (!parse_range(tok, 1, 1000000, value)) {
        printf("ERR BAD_ID\n");
        return 0;
    }
    return 1;
}

static int check_fields(char *tok[], int at, int *sev, int *dur) {
    if (!parse_range(tok[at], 1, 10, sev)) {
        printf("ERR BAD_SEVERITY\n");
        return 0;
    }
    if (!parse_range(tok[at + 1], 1, 1440, dur)) {
        printf("ERR BAD_DURATION\n");
        return 0;
    }
    return 1;
}

void handle_add(App *app, char *tok[], int n) {
    int ident = 0;
    int day = 0;
    int severity = 0;
    int duration = 0;
    Entry item;
    (void)n;
    if (!check_id(tok[1], &ident)) {
        return;
    }
    if (!parse_range(tok[2], 0, 999, &day)) {
        printf("ERR BAD_DAY\n");
        return;
    }
    if (!is_symptom(tok[3])) {
        printf("ERR BAD_SYMPTOM\n");
        return;
    }
    if (!check_fields(tok, 4, &severity, &duration)) {
        return;
    }
    if (store_by_id(app, ident) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    item.id = ident;
    item.day = day;
    snprintf(item.symptom, SYMPTOM_MAX, "%s", tok[3]);
    item.severity = severity;
    item.duration = duration;
    if (!store_append(app, &item)) {
        printf("ERR CAPACITY\n");
        return;
    }
    hist_record(app, ident, NULL);
    printf("OK %d\n", ident);
}

void handle_update(App *app, char *tok[], int n) {
    int ident = 0;
    int severity = 0;
    int duration = 0;
    Entry *item;
    (void)n;
    if (!check_id(tok[1], &ident)) {
        return;
    }
    if (!check_fields(tok, 2, &severity, &duration)) {
        return;
    }
    item = store_by_id(app, ident);
    if (item == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    hist_record(app, ident, item);
    item->severity = severity;
    item->duration = duration;
    printf("OK %d\n", ident);
}

void handle_del(App *app, char *tok[], int n) {
    int ident = 0;
    int index = 0;
    (void)n;
    if (!check_id(tok[1], &ident)) {
        return;
    }
    index = store_find(app, ident);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    hist_record(app, ident, &app->records[index]);
    store_remove_at(app, index);
    printf("OK %d\n", ident);
}
