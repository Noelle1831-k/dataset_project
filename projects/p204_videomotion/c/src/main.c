#include "app.h"

static void print_query(Store *store, int low, int high) {
    Event selected[MAX_EVENTS];
    int count = query_range(store, low, high, selected);
    printf("OK QUERY %d\n", count);
    int index = 0;
    while (index < count) {
        Event *event = &selected[index];
        printf("E %d %d %d %d\n", event->ident, event->start, event->end, event->score);
        index += 1;
    }
}

static void print_rank(Store *store, int limit) {
    Event selected[MAX_EVENTS];
    int count = ranking_top(store, limit, selected);
    printf("OK RANK %d\n", count);
    int index = 0;
    while (index < count) {
        printf("R %d %d\n", selected[index].ident, selected[index].score);
        index += 1;
    }
}

static void handle_command(char *items[], int count, Store *store, Mutations *mutations) {
    Event request;
    if (strcmp(items[0], "ADD") == 0) {
        if (count != 5) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_event_args(items, count, &request)) {
            printf("ERR ARG\n");
            return;
        }
        if (!mutations_add(mutations, request.ident, request.start, request.end, request.score)) {
            printf("ERR DUP_ID\n");
            return;
        }
        printf("OK ADD %d\n", request.ident);
        return;
    }
    if (strcmp(items[0], "UPDATE") == 0) {
        if (count != 5) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_event_args(items, count, &request)) {
            printf("ERR ARG\n");
            return;
        }
        if (!mutations_update(mutations, request.ident, request.start, request.end, request.score)) {
            printf("ERR NOT_FOUND\n");
            return;
        }
        printf("OK UPDATE %d\n", request.ident);
        return;
    }
    if (strcmp(items[0], "DELETE") == 0) {
        int ident = 0;
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_int(items[1], 1, MAX_ID, &ident)) {
            printf("ERR ARG\n");
            return;
        }
        if (!mutations_delete(mutations, ident)) {
            printf("ERR NOT_FOUND\n");
            return;
        }
        printf("OK DELETE %d\n", ident);
        return;
    }
    if (strcmp(items[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        int ident = mutations_undo(mutations);
        if (ident == 0) {
            printf("ERR NO_UNDO\n");
            return;
        }
        printf("OK UNDO %d\n", ident);
        return;
    }
    if (strcmp(items[0], "QUERY") == 0) {
        int low = 0;
        int high = 0;
        if (count != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_int(items[1], 0, MAX_TIME, &low) ||
            !parse_int(items[2], 0, MAX_TIME, &high)) {
            printf("ERR ARG\n");
            return;
        }
        if (low >= high) {
            printf("ERR ARG\n");
            return;
        }
        print_query(store, low, high);
        return;
    }
    if (strcmp(items[0], "RANK") == 0) {
        int limit = 0;
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_int(items[1], 1, 1000000, &limit)) {
            printf("ERR ARG\n");
            return;
        }
        print_rank(store, limit);
        return;
    }
    if (strcmp(items[0], "STATS") == 0) {
        Summary summary;
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        analytics_summarize(store, &summary);
        printf("OK STATS %d %d %d %d %d\n", summary.count, summary.total_duration,
               summary.coverage, summary.mean_score, summary.median_score);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static Store store;
    static History history;
    Mutations mutations;
    char line[512];
    store_init(&store);
    history_init(&history);
    mutations_init(&mutations, &store, &history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        if (strcmp(line, "QUIT") == 0) {
            break;
        }
        char *items[MAX_TOKENS];
        int count = split_line(line, items, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        handle_command(items, count, &store, &mutations);
    }
    return 0;
}
