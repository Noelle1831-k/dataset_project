#include "app.h"

static int ci_equal(const char *left, const char *right) {
    int index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (tolower((unsigned char)left[index]) !=
            tolower((unsigned char)right[index])) {
            return 0;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

static void handle_undo(Store *store, History *history, int nraw) {
    if (nraw != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!history_can_undo(history)) {
        printf("ERR EMPTY\n");
        return;
    }
    history_undo(history, store);
    printf("OK UNDO\n");
}

static void handle_query(Store *store, char **raw, int nraw) {
    int prio_min = 0;
    int dl_max = 0;
    int matched = 0;
    if (nraw != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_uint(raw[0], &prio_min) || !parse_uint(raw[1], &dl_max)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(prio_min, 0, 100)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(dl_max, 0, MAX_DEADLINE)) {
        printf("ERR ARG\n");
        return;
    }
    matched = query_filter(store, prio_min, dl_max);
    printf("QUERY count=%d\n", matched);
}

static void handle_list(Store *store, int nraw) {
    int count = 0;
    if (nraw != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    count = query_list(store);
    printf("LIST count=%d\n", count);
}

static void handle_rank(Store *store, char **raw, int nraw) {
    int k = 0;
    int emitted = 0;
    if (nraw != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_uint(raw[0], &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(k, 1, MAX_ID)) {
        printf("ERR ARG\n");
        return;
    }
    emitted = rank_top(store, k);
    printf("RANK count=%d\n", emitted);
}

static void handle_plan(Store *store, char **raw, int nraw) {
    int now = 0;
    int makespan = 0;
    int late = 0;
    int count = 0;
    if (nraw != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_uint(raw[0], &now)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(now, 0, 100000000)) {
        printf("ERR ARG\n");
        return;
    }
    count = plan_run(store, now, &makespan, &late);
    if (count < 0) {
        printf("ERR CYCLE\n");
        return;
    }
    printf("PLAN count=%d makespan=%d late=%d\n", count, makespan, late);
}

static void handle_stats(Store *store, int nraw) {
    if (nraw != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    analytics_stats(store);
}

static void dispatch(Store *store, History *history, char **tokens, int ntokens) {
    char **raw = tokens + 1;
    int nraw = ntokens - 1;
    if (ci_equal(tokens[0], "ADD")) {
        printf("%s\n", mut_add(store, history, raw, nraw));
        return;
    }
    if (ci_equal(tokens[0], "UPD")) {
        printf("%s\n", mut_update(store, history, raw, nraw));
        return;
    }
    if (ci_equal(tokens[0], "DEL")) {
        printf("%s\n", mut_delete(store, history, raw, nraw));
        return;
    }
    if (ci_equal(tokens[0], "UNDO")) {
        handle_undo(store, history, nraw);
        return;
    }
    if (ci_equal(tokens[0], "PLAN")) {
        handle_plan(store, raw, nraw);
        return;
    }
    if (ci_equal(tokens[0], "RANK")) {
        handle_rank(store, raw, nraw);
        return;
    }
    if (ci_equal(tokens[0], "QUERY")) {
        handle_query(store, raw, nraw);
        return;
    }
    if (ci_equal(tokens[0], "STATS")) {
        handle_stats(store, nraw);
        return;
    }
    if (ci_equal(tokens[0], "LIST")) {
        handle_list(store, nraw);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    char line[8192];
    char *tokens[MAX_TOKENS];
    Store *store = (Store *)calloc(1, sizeof(Store));
    History *history = (History *)calloc(1, sizeof(History));
    if (store == NULL || history == NULL) {
        free(store);
        free(history);
        return 0;
    }
    store_init(store);
    history_init(history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int ntokens = tok_split(line, tokens, MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        if (ntokens == 1 && ci_equal(tokens[0], "QUIT")) {
            break;
        }
        dispatch(store, history, tokens, ntokens);
    }
    free(store);
    free(history);
    return 0;
}
