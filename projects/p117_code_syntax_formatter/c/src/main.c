#include "app.h"

static int blank_text(const char *s) {
    char tmp[TEXT_CAP];
    trim_copy(s, tmp);
    return tmp[0] == '\0';
}

static void upper_copy(const char *src, char *dst) {
    int i = 0;
    while (src[i] != '\0') {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

static int fields(const char *tail, char **out, int count) {
    char rest[TEXT_CAP];
    char token[TOKEN_CAP];
    char next[TEXT_CAP];
    strcpy(rest, tail);
    for (int i = 0; i < count; i += 1) {
        take_token(rest, token, next);
        strcpy(out[i], token);
        strcpy(rest, next);
    }
    return blank_text(rest);
}

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void cmd_define(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char sid[TOKEN_CAP];
    char tail[TEXT_CAP];
    char f0[TOKEN_CAP];
    char f1[TOKEN_CAP];
    char f2[TEXT_CAP];
    char *argv[3] = {f0, f1, f2};
    char code[32];
    long long indent = 0;
    long long maxwidth = 0;
    split_args(line, cmd, sid, tail);
    if (sid[0] == '\0') {
        emit_error("SYNTAX");
        return;
    }
    if (!fields(tail, argv, 3)) {
        emit_error("SYNTAX");
        return;
    }
    if (!parse_int(f0, &indent) || !parse_int(f1, &maxwidth)) {
        emit_error("SYNTAX");
        return;
    }
    if (!define_style(e, sid, (int)indent, (int)maxwidth, f2, code)) {
        emit_error(code);
        return;
    }
    printf("OK DEFINE %s %lld %lld %s\n", sid, indent, maxwidth, f2);
}

static void cmd_load(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char bid[TOKEN_CAP];
    char tail[TEXT_CAP];
    char f0[TOKEN_CAP];
    char f1[TOKEN_CAP];
    char *argv[2] = {f0, f1};
    char code[32];
    split_args(line, cmd, bid, tail);
    if (bid[0] == '\0') {
        emit_error("SYNTAX");
        return;
    }
    if (!fields(tail, argv, 2)) {
        emit_error("SYNTAX");
        return;
    }
    if (!load_buffer(e, bid, f0, f1, code)) {
        emit_error(code);
        return;
    }
    printf("OK LOAD %s %s %s\n", bid, f0, f1);
}

static void cmd_append(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char bid[TOKEN_CAP];
    char text[TEXT_CAP];
    char code[32];
    long long count = 0;
    split_args(line, cmd, bid, text);
    if (bid[0] == '\0') {
        emit_error("SYNTAX");
        return;
    }
    if (!append_line(e, bid, text, code, &count)) {
        emit_error(code);
        return;
    }
    printf("OK APPEND %s %lld\n", bid, count);
}

static void cmd_format(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char bid[TOKEN_CAP];
    char rest[TEXT_CAP];
    char code[32];
    long long count = 0;
    long long chars = 0;
    split_args(line, cmd, bid, rest);
    if (!blank_text(rest)) {
        emit_error("SYNTAX");
        return;
    }
    if (!format_buffer(e, bid, code, &count, &chars)) {
        emit_error(code);
        return;
    }
    printf("OK FORMAT %s %lld %lld\n", bid, count, chars);
}

static void cmd_check(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char bid[TOKEN_CAP];
    char rest[TEXT_CAP];
    Issue found[MAX_LINES * 5];
    Buffer *b = NULL;
    Style *st = NULL;
    int count = 0;
    split_args(line, cmd, bid, rest);
    if (!blank_text(rest)) {
        emit_error("SYNTAX");
        return;
    }
    b = get_buffer(e, bid);
    if (b == NULL) {
        emit_error("NO_BUF");
        return;
    }
    st = style_of(e, b);
    if (st == NULL) {
        emit_error("NO_STYLE");
        return;
    }
    find_issues(b, st, found, &count);
    printf("CHECK %s %d\n", bid, count);
    for (int i = 0; i < count; i += 1) {
        printf("ISSUE %d %s\n", found[i].line, found[i].code);
    }
}

static void cmd_undo(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char bid[TOKEN_CAP];
    char tail[TEXT_CAP];
    char f0[TOKEN_CAP];
    char *argv[1] = {f0};
    char code[32];
    long long n = 1;
    long long rev = 0;
    long long count = 0;
    split_args(line, cmd, bid, tail);
    if (bid[0] == '\0') {
        emit_error("SYNTAX");
        return;
    }
    if (!blank_text(tail)) {
        if (!fields(tail, argv, 1) || !parse_int(f0, &n)) {
            emit_error("SYNTAX");
            return;
        }
    }
    if (!undo_buffer(e, bid, n, code, &rev, &count)) {
        emit_error(code);
        return;
    }
    printf("OK UNDO %s %lld %lld\n", bid, rev, count);
}

static void cmd_list(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char lang[TOKEN_CAP];
    char tail[TEXT_CAP];
    char f0[TOKEN_CAP];
    char f1[TOKEN_CAP];
    char *argv[2] = {f0, f1};
    Buffer *buffers[MAX_BUFFERS];
    Row rows[MAX_BUFFERS];
    long long k = 0;
    int count = 0;
    int picked = 0;
    split_args(line, cmd, lang, tail);
    if (lang[0] == '\0') {
        emit_error("SYNTAX");
        return;
    }
    if (!fields(tail, argv, 2)) {
        emit_error("SYNTAX");
        return;
    }
    if (!parse_int(f1, &k) || k < 1 || k > 1000) {
        emit_error("RANGE");
        return;
    }
    if (!valid_filter(lang)) {
        emit_error("BAD_LANG");
        return;
    }
    if (!valid_key(f0)) {
        emit_error("BAD_KEY");
        return;
    }
    select_lang(e, lang, buffers, &count);
    build_rows(e, buffers, count, rows);
    picked = count;
    top_rows(rows, &picked, f0, k);
    printf("LIST %d\n", picked);
    for (int i = 0; i < picked; i += 1) {
        Buffer *b = rows[i].buf;
        printf("BUF %s %s %s %lld %lld %lld\n", b->bid, b->lang, b->sid,
               rows[i].lines, rows[i].chars, rows[i].issues);
    }
}

static void cmd_stats(Engine *e, const char *line) {
    char cmd[TOKEN_CAP];
    char rest[TEXT_CAP];
    Stats st;
    split_head(line, cmd, rest);
    if (!blank_text(rest)) {
        emit_error("SYNTAX");
        return;
    }
    compute_stats(e, &st);
    printf("STATS %lld %lld %lld %lld %lld %lld %lld\n", st.buffers, st.styles,
           st.lines, st.chars, st.mean, st.median, st.biggest);
}

static void dispatch(Engine *e, const char *line) {
    char head[TOKEN_CAP];
    char rest[TEXT_CAP];
    char cmd[TOKEN_CAP];
    split_head(line, head, rest);
    upper_copy(head, cmd);
    if (strcmp(cmd, "DEFINE") == 0) {
        cmd_define(e, line);
    } else if (strcmp(cmd, "LOAD") == 0) {
        cmd_load(e, line);
    } else if (strcmp(cmd, "APPEND") == 0) {
        cmd_append(e, line);
    } else if (strcmp(cmd, "FORMAT") == 0) {
        cmd_format(e, line);
    } else if (strcmp(cmd, "CHECK") == 0) {
        cmd_check(e, line);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(e, line);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(e, line);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(e, line);
    } else {
        emit_error("UNKNOWN_CMD");
    }
}

int main(void) {
    Engine engine;
    char line[TEXT_CAP * 2];
    memset(&engine, 0, sizeof(engine));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int len = (int)strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len -= 1;
        } else if (len == (int)sizeof(line) - 1) {
            int ch = 0;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
                continue;
            }
        }
        if (len > 0 && line[len - 1] == '\r') {
            line[len - 1] = '\0';
        }
        if (blank_text(line)) {
            continue;
        }
        char quit[TEXT_CAP];
        trim_copy(line, quit);
        if (strcmp(quit, "QUIT") == 0) {
            break;
        }
        dispatch(&engine, line);
    }
    return 0;
}
