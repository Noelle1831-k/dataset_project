#include "app.h"

static int all_digits(const char *tok) {
    int i = 0;
    if (tok[0] == '\0') {
        return 0;
    }
    for (i = 0; tok[i] != '\0'; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    return 1;
}

static void cmd_add(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char msg[MSG_MAX];
    int score = 0;
    int words = 0;
    int mark = 0;
    int flag = 0;
    if (n < 6 || n > 7) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_ident(tokens[1]) || !is_ident(tokens[2]) || !is_ident(tokens[3])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[4], 0, MAX_SCORE, &score)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[5], 1, MAX_WORDS, &words)) {
        printf("ERR ARG\n");
        return;
    }
    if (n == 7) {
        char upper[TOKEN_SIZE];
        parse_upper(tokens[6], upper);
        if (strcmp(upper, "B") == 0) {
            mark = 1;
        } else {
            flag = parse_flag(tokens[6]);
            if (flag < 0) {
                printf("ERR ARG\n");
                return;
            }
            mark = flag;
        }
    }
    add_article(st, h, tokens[1], tokens[2], tokens[3], score, words, mark, msg);
    printf("%s\n", msg);
}

static void cmd_pref(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char msg[MSG_MAX];
    char kind[TOKEN_SIZE];
    int weight = 0;
    if (n != 4) {
        printf("ERR ARG\n");
        return;
    }
    parse_upper(tokens[1], kind);
    if (strcmp(kind, "T") != 0 && strcmp(kind, "S") != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_ident(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[3], 1, MAX_WEIGHT, &weight)) {
        printf("ERR ARG\n");
        return;
    }
    set_preference(st, h, kind, tokens[2], weight, msg);
    printf("%s\n", msg);
}

static void cmd_drop(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char msg[MSG_MAX];
    char kind[TOKEN_SIZE];
    if (n != 3) {
        printf("ERR ARG\n");
        return;
    }
    parse_upper(tokens[1], kind);
    if (strcmp(kind, "T") != 0 && strcmp(kind, "S") != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_ident(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    drop_preference(st, h, kind, tokens[2], msg);
    printf("%s\n", msg);
}

static void cmd_update(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char msg[MSG_MAX];
    int score = 0;
    int words = 0;
    if (n != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_ident(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[2], 0, MAX_SCORE, &score)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[3], 1, MAX_WORDS, &words)) {
        printf("ERR ARG\n");
        return;
    }
    update_article(st, h, tokens[1], score, words, msg);
    printf("%s\n", msg);
}

static void cmd_del(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char msg[MSG_MAX];
    if (n != 2 || !is_ident(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    delete_article(st, h, tokens[1], msg);
    printf("%s\n", msg);
}

static void cmd_undo(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char msg[MSG_MAX];
    int steps = 1;
    if (n < 1 || n > 2) {
        printf("ERR ARG\n");
        return;
    }
    if (n == 2 && !parse_uint(tokens[1], 1, MAX_WORDS, &steps)) {
        printf("ERR ARG\n");
        return;
    }
    if (!history_can_undo(h)) {
        printf("ERR EMPTY\n");
        return;
    }
    undo_steps(st, h, steps, msg);
    printf("%s\n", msg);
}

static void cmd_top(Store *st, char tokens[][TOKEN_SIZE], int n) {
    Article *picked[MAX_ARTICLES];
    char line[OUT_LINE_MAX];
    int k = 0;
    int count = 0;
    int i = 0;
    if (n != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!all_digits(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[1], 0, 1000000000, &k) || k < 1 || k > 100) {
        printf("ERR RANGE\n");
        return;
    }
    count = top_k(st, k, picked, MAX_ARTICLES);
    printf("OK TOP %d\n", k);
    for (i = 0; i < count; i += 1) {
        snprintf(line, OUT_LINE_MAX, "%d %s %d", i + 1, picked[i]->aid,
                 relevance(st, picked[i]));
        printf("%s\n", line);
    }
    printf("END\n");
}

static void cmd_list(Store *st, char tokens[][TOKEN_SIZE], int n) {
    Row rows[MAX_ARTICLES];
    char topic[FIELD_MAX];
    char source[FIELD_MAX];
    const char *topic_ptr = NULL;
    const char *source_ptr = NULL;
    int count = 0;
    int i = 0;
    if (n < 1 || n > 3) {
        printf("ERR ARG\n");
        return;
    }
    if (n >= 2 && strcmp(tokens[1], "*") != 0) {
        if (!is_ident(tokens[1])) {
            printf("ERR ARG\n");
            return;
        }
        copy_str(topic, tokens[1], FIELD_MAX);
        topic_ptr = topic;
    }
    if (n == 3 && strcmp(tokens[2], "*") != 0) {
        if (!is_ident(tokens[2])) {
            printf("ERR ARG\n");
            return;
        }
        copy_str(source, tokens[2], FIELD_MAX);
        source_ptr = source;
    }
    count = list_rows(st, topic_ptr, source_ptr, rows, MAX_ARTICLES);
    printf("OK LIST %d\n", count);
    for (i = 0; i < count; i += 1) {
        printf("%s %d\n", rows[i].id, rows[i].rel);
    }
    printf("END\n");
}

static void cmd_get(Store *st, char tokens[][TOKEN_SIZE], int n) {
    Article *art = NULL;
    char detail[8][OUT_LINE_MAX];
    int count = 0;
    int i = 0;
    if (n != 2 || !is_ident(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    art = find_by_id(st, tokens[1]);
    if (art == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    printf("OK GET %s\n", art->aid);
    count = detail_lines(st, art, detail, 8);
    for (i = 0; i < count; i += 1) {
        printf("%s\n", detail[i]);
    }
    printf("END\n");
}

static void cmd_book(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char msg[MSG_MAX];
    int flag = 0;
    if (n != 3 || !is_ident(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    flag = parse_flag(tokens[2]);
    if (flag < 0) {
        printf("ERR ARG\n");
        return;
    }
    set_bookmark(st, h, tokens[1], flag, msg);
    printf("%s\n", msg);
}

static void cmd_stats(Store *st, int n) {
    char rows[6][OUT_LINE_MAX];
    int count = 0;
    int i = 0;
    if (n != 1) {
        printf("ERR ARG\n");
        return;
    }
    printf("OK STATS\n");
    count = format_stats(st, rows, 6);
    for (i = 0; i < count; i += 1) {
        printf("%s\n", rows[i]);
    }
    printf("END\n");
}

static void dispatch(Store *st, History *h, char tokens[][TOKEN_SIZE], int n) {
    char cmd[TOKEN_SIZE];
    parse_upper(tokens[0], cmd);
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(st, h, tokens, n);
        return;
    }
    if (strcmp(cmd, "PREF") == 0) {
        cmd_pref(st, h, tokens, n);
        return;
    }
    if (strcmp(cmd, "DROP") == 0) {
        cmd_drop(st, h, tokens, n);
        return;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        cmd_update(st, h, tokens, n);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_del(st, h, tokens, n);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(st, h, tokens, n);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        cmd_top(st, tokens, n);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        cmd_list(st, tokens, n);
        return;
    }
    if (strcmp(cmd, "GET") == 0) {
        cmd_get(st, tokens, n);
        return;
    }
    if (strcmp(cmd, "BOOK") == 0) {
        cmd_book(st, h, tokens, n);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(st, n);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static Store st;
    static History hist;
    char line[LINE_MAX];
    char tokens[TOK_MAX][TOKEN_SIZE];
    char head[TOKEN_SIZE];
    store_init(&st);
    history_init(&hist);
    while (fgets(line, LINE_MAX, stdin) != NULL) {
        int n = split_line(line, tokens, TOK_MAX);
        if (n == 0) {
            continue;
        }
        parse_upper(tokens[0], head);
        if (strcmp(head, "QUIT") == 0 || strcmp(head, "EOF") == 0) {
            break;
        }
        dispatch(&st, &hist, tokens, n);
    }
    return 0;
}
