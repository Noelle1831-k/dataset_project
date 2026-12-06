#include "app.h"

static Store g_store;
static History g_hist;
static char g_list_rows[CAPACITY][ROW_MAX];
static char g_fmt_rows[FMT_MAX_LINES][FMT_LINE_MAX];
static char g_report_rows[16][ROW_MAX];

static void cmd_add(const char *line) {
    char fields[8][TOKEN_MAX];
    char rest[REST_MAX];
    int got = take_fields(line, 5, fields, rest, REST_MAX);
    if (got < 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(fields[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!valid_lang(fields[2])) {
        printf("ERR LANG\n");
        return;
    }
    int lines = 0;
    const char *err = mut_add(&g_store, &g_hist, fields[1], fields[2], fields[3],
                              fields[4], rest, &lines);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    printf("OK ADD %s %d\n", fields[1], lines);
}

static void cmd_update(const char *line) {
    char fields[8][TOKEN_MAX];
    char rest[REST_MAX];
    int got = take_fields(line, 3, fields, rest, REST_MAX);
    if (got < 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(fields[1])) {
        printf("ERR ID\n");
        return;
    }
    char field_out[16];
    const char *err = mut_update(&g_store, &g_hist, fields[1], fields[2], rest, field_out);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    printf("OK UPDATE %s %s\n", fields[1], field_out);
}

static void cmd_del(const char *line) {
    char tokens[8][TOKEN_MAX];
    int count = split_tokens(line, tokens, 8);
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    const char *err = mut_delete(&g_store, &g_hist, tokens[1]);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    printf("OK DEL %s\n", tokens[1]);
}

static void cmd_undo(const char *line) {
    char tokens[8][TOKEN_MAX];
    int count = split_tokens(line, tokens, 8);
    int amount = 1;
    if (count > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (count == 2 && !parse_int(tokens[1], 1, 256, &amount)) {
        printf("ERR ARG\n");
        return;
    }
    int applied = history_undo(&g_store, &g_hist, amount);
    printf("OK UNDO %d %d\n", applied, history_size(&g_hist));
}

static void cmd_list(const char *line) {
    char tokens[8][TOKEN_MAX];
    int count = split_tokens(line, tokens, 8);
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(tokens[1], "*") != 0 && !valid_lang(tokens[1])) {
        printf("ERR LANG\n");
        return;
    }
    int rows = 0;
    query_list(&g_store, tokens[1], g_list_rows, &rows);
    printf("OK LIST %d\n", rows);
    for (int i = 0; i < rows; i++) {
        printf("%s\n", g_list_rows[i]);
    }
}

static void cmd_search(const char *line) {
    char fields[8][TOKEN_MAX];
    char rest[REST_MAX];
    int got = take_fields(line, 1, fields, rest, REST_MAX);
    if (got < 1 || rest[0] == '\0') {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strlen(rest) > 40) {
        printf("ERR ARG\n");
        return;
    }
    for (const char *p = rest; *p; p++) {
        if ((int)*p < 32 || (int)*p > 126) {
            printf("ERR ARG\n");
            return;
        }
    }
    int rows = 0;
    query_search(&g_store, rest, g_list_rows, &rows);
    printf("OK SEARCH %d\n", rows);
    for (int i = 0; i < rows; i++) {
        printf("%s\n", g_list_rows[i]);
    }
}

static void cmd_stats(const char *line) {
    char tokens[8][TOKEN_MAX];
    int count = split_tokens(line, tokens, 8);
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int rows = 0;
    report_rows(&g_store, g_report_rows, &rows);
    printf("OK STATS\n");
    for (int i = 0; i < rows; i++) {
        printf("%s\n", g_report_rows[i]);
    }
}

static void cmd_rank(const char *line) {
    char tokens[8][TOKEN_MAX];
    int count = split_tokens(line, tokens, 8);
    int k = 0;
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(tokens[1], 1, 512, &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(tokens[2], "lines") != 0 && strcmp(tokens[2], "tags") != 0 &&
        strcmp(tokens[2], "score") != 0) {
        printf("ERR ARG\n");
        return;
    }
    int rows = 0;
    rank_rows(&g_store, k, tokens[2], g_list_rows, &rows);
    printf("OK RANK %d\n", rows);
    for (int i = 0; i < rows; i++) {
        printf("%s\n", g_list_rows[i]);
    }
}

static void cmd_fmt(const char *line) {
    char tokens[8][TOKEN_MAX];
    int count = split_tokens(line, tokens, 8);
    int width = 0;
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    Snippet *snippet = store_get(&g_store, tokens[1]);
    if (snippet == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    if (!parse_int(tokens[2], 0, 200, &width)) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(tokens[3], "plain") != 0 && strcmp(tokens[3], "hl") != 0) {
        printf("ERR ARG\n");
        return;
    }
    int rows = 0;
    query_format(snippet, width, tokens[3], g_fmt_rows, &rows);
    printf("OK FMT %s %d\n", tokens[1], rows);
    for (int i = 0; i < rows; i++) {
        printf("%d|%s\n", i + 1, g_fmt_rows[i]);
    }
}

static void dispatch(const char *line) {
    char tokens[8][TOKEN_MAX];
    int count = split_tokens(line, tokens, 1);
    if (count == 0) {
        return;
    }
    if (strieq(tokens[0], "ADD")) {
        cmd_add(line);
    } else if (strieq(tokens[0], "UPDATE")) {
        cmd_update(line);
    } else if (strieq(tokens[0], "DEL")) {
        cmd_del(line);
    } else if (strieq(tokens[0], "UNDO")) {
        cmd_undo(line);
    } else if (strieq(tokens[0], "LIST")) {
        cmd_list(line);
    } else if (strieq(tokens[0], "SEARCH")) {
        cmd_search(line);
    } else if (strieq(tokens[0], "STATS")) {
        cmd_stats(line);
    } else if (strieq(tokens[0], "RANK")) {
        cmd_rank(line);
    } else if (strieq(tokens[0], "FMT")) {
        cmd_fmt(line);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    store_init(&g_store);
    history_init(&g_hist);
    char buffer[16384];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *line = buffer;
        while (*line != '\0' && is_space_ch(*line)) {
            line++;
        }
        char *end = line + strlen(line);
        while (end > line && is_space_ch(end[-1])) {
            end--;
        }
        *end = '\0';
        if (*line == '\0') {
            continue;
        }
        char tokens[8][TOKEN_MAX];
        int count = split_tokens(line, tokens, 1);
        if (count > 0 && strieq(tokens[0], "QUIT")) {
            break;
        }
        dispatch(line);
    }
    return 0;
}
