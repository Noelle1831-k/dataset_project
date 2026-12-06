#include "app.h"

static void cmd_photo(Store *store, History *history, char *tokens[], int count)
{
    Color colors[MAX_COLORS];
    int total = 0;
    if (count < 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_identifier(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_int(tokens[2], 1, 64, &total)) {
        printf("ERR RANGE\n");
        return;
    }
    if (count != 3 + total) {
        printf("ERR ARG\n");
        return;
    }
    for (int i = 3; i < count; i += 1) {
        if (!parse_hex(tokens[i], &colors[i - 3])) {
            printf("ERR HEX\n");
            return;
        }
    }
    mutation_add(store, history, tokens[1], colors, total);
}

static void cmd_extract(Store *store, History *history, char *tokens[], int count)
{
    int limit = 0;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_identifier(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_int(tokens[2], 1, 8, &limit)) {
        printf("ERR RANGE\n");
        return;
    }
    mutation_extract(store, history, tokens[1], limit);
}

static void cmd_palette(Store *store, char *tokens[], int count)
{
    Photo *record;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_identifier(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    record = store_find(store, tokens[1]);
    if (record == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    if (!record->has_palette) {
        printf("ERR NOPALETTE\n");
        return;
    }
    print_palette(record);
}

static void cmd_match(Store *store, char *tokens[], int count)
{
    Photo *record;
    Color target;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_identifier(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_hex(tokens[2], &target)) {
        printf("ERR HEX\n");
        return;
    }
    record = store_find(store, tokens[1]);
    if (record == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    if (!record->has_palette || record->palette_count == 0) {
        printf("ERR NOPALETTE\n");
        return;
    }
    print_match(record, &target);
}

static void cmd_harmony(Store *store, char *tokens[], int count)
{
    char scheme[8];
    Photo *record;
    Color base;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_identifier(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    lower_copy(tokens[2], scheme, 8);
    if (strcmp(scheme, "comp") != 0 && strcmp(scheme, "analog") != 0 &&
        strcmp(scheme, "triad") != 0) {
        printf("ERR SCHEME\n");
        return;
    }
    record = store_find(store, tokens[1]);
    if (record == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    if (!record->has_palette || record->palette_count == 0) {
        printf("ERR NOPALETTE\n");
        return;
    }
    base.r = record->palette[0].r;
    base.g = record->palette[0].g;
    base.b = record->palette[0].b;
    print_harmony(scheme, &base);
}

static void cmd_undo(Store *store, History *history, int count)
{
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!history_rollback(history, store)) {
        printf("ERR NO_UNDO\n");
        return;
    }
    printf("OK UNDO\n");
}

static void cmd_stats(Store *store, int count)
{
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    print_stats(store);
}

static void cmd_drop(Store *store, History *history, char *tokens[], int count)
{
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_identifier(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    mutation_drop(store, history, tokens[1]);
}

static void dispatch(Store *store, History *history, char *tokens[], int count)
{
    if (ci_equal(tokens[0], "PHOTO")) {
        cmd_photo(store, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "DROP")) {
        cmd_drop(store, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "EXTRACT")) {
        cmd_extract(store, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "PALETTE")) {
        cmd_palette(store, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "MATCH")) {
        cmd_match(store, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "HARMONY")) {
        cmd_harmony(store, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "UNDO")) {
        cmd_undo(store, history, count);
        return;
    }
    if (ci_equal(tokens[0], "STATS")) {
        cmd_stats(store, count);
        return;
    }
    printf("ERR CMD\n");
}

int main(void)
{
    Store store;
    History history;
    char line[LINE_LIMIT];
    store_init(&store);
    history_init(&history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (ci_equal(tokens[0], "QUIT")) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
