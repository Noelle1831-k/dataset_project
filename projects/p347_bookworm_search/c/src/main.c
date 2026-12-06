#include "app.h"

static Store g_lib;
static History g_hist;
static Book g_hits[MAX_BOOKS];
static Book g_ranked[MAX_BOOKS];

static void print_line(const char *text) {
    printf("%s\n", text);
}

static void handle_search(Store *lib, const char *rest) {
    FieldList fields;
    QueryParse parsed;
    int count = 0;
    int index = 0;
    if (!split_fields(rest, 2, &fields)) {
        print_line(ERR_ARG_COUNT);
        return;
    }
    lower_inplace(fields.items[0]);
    parsed = parse_query(fields.items[0], fields.items[1]);
    if (!parsed.ok) {
        print_line(parsed.error);
        return;
    }
    count = search_books(lib, fields.items[0], parsed.text, g_hits);
    rank_books(g_hits, count);
    printf("RESULT %d\n", count);
    while (index < count) {
        char line[512];
        format_book(&g_hits[index], line, sizeof(line));
        print_line(line);
        index += 1;
    }
}

static void handle_top(Store *lib, const char *rest) {
    FieldList fields;
    ParsedInt parsed;
    char tag[MAX_TAG_LEN + 1];
    int picked = 0;
    int index = 0;
    if (rest[0] == '\0') {
        print_line(ERR_ARG_COUNT);
        return;
    }
    if (strchr(rest, '|') != NULL) {
        if (!split_fields(rest, 2, &fields)) {
            print_line(ERR_ARG_COUNT);
            return;
        }
    } else {
        fields.count = 1;
        safe_copy(fields.items[0], MAX_FIELD_LEN, rest);
        trim_inplace(fields.items[0]);
    }
    parsed = parse_int(fields.items[0], 0, 100);
    if (parsed.code == BAD_RANGE) {
        print_line(ERR_BAD_RANGE);
        return;
    }
    if (parsed.code != OK) {
        print_line(ERR_BAD_VALUE);
        return;
    }
    tag[0] = '\0';
    if (fields.count == 2) {
        safe_copy(tag, sizeof(tag), fields.items[1]);
        trim_inplace(tag);
        lower_inplace(tag);
        if (!valid_tag(tag)) {
            print_line(ERR_BAD_VALUE);
            return;
        }
    }
    picked = select_tag(lib, tag, g_hits);
    if (picked < 0) {
        print_line(ERR_BAD_VALUE);
        return;
    }
    picked = top_books(g_hits, picked, parsed.value, g_ranked);
    printf("RANK %d\n", picked);
    while (index < picked) {
        printf("RANK %d|%s|%d\n", index + 1, g_ranked[index].id, score_book(&g_ranked[index]));
        index += 1;
    }
}

static void handle_stats(Store *lib, const char *rest) {
    char tag[MAX_TAG_LEN + 1];
    char line[256];
    Stats stats;
    int count = 0;
    if (rest[0] == '\0') {
        store_copy_all(lib, g_hits);
        count = store_count(lib);
    } else {
        safe_copy(tag, sizeof(tag), rest);
        trim_inplace(tag);
        lower_inplace(tag);
        if (!valid_tag(tag)) {
            print_line(ERR_BAD_VALUE);
            return;
        }
        count = filter_by_tag(lib, tag, g_hits);
    }
    stats = compute_stats(g_hits, count);
    format_stats(&stats, line, sizeof(line));
    print_line(line);
}

static void dispatch(Store *lib, History *hist, const char *line, int *quit) {
    Token token;
    MutationResult result;
    token = tokenize_line(line);
    if (!token.ok) {
        return;
    }
    if (strcmp(token.command, "QUIT") == 0) {
        *quit = 1;
        return;
    }
    if (strcmp(token.command, "ADD") == 0) {
        result = add_book(lib, hist, token.rest);
        print_line(result.message);
    } else if (strcmp(token.command, "UPDATE") == 0) {
        result = update_book(lib, hist, token.rest);
        print_line(result.message);
    } else if (strcmp(token.command, "DEL") == 0) {
        result = delete_book(lib, hist, token.rest);
        print_line(result.message);
    } else if (strcmp(token.command, "UNDO") == 0) {
        if (token.rest[0] != '\0') {
            print_line(ERR_ARG_COUNT);
            return;
        }
        result = perform_undo(lib, hist);
        print_line(result.message);
    } else if (strcmp(token.command, "SEARCH") == 0) {
        handle_search(lib, token.rest);
    } else if (strcmp(token.command, "TOP") == 0) {
        handle_top(lib, token.rest);
    } else if (strcmp(token.command, "STATS") == 0) {
        handle_stats(lib, token.rest);
    } else {
        print_line(ERR_SYNTAX);
    }
}

int main(void) {
    char line[MAX_LINE_LEN];
    store_init(&g_lib);
    history_init(&g_hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int quit = 0;
        dispatch(&g_lib, &g_hist, line, &quit);
        if (quit) {
            break;
        }
    }
    return 0;
}
