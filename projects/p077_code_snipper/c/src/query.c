#include "app.h"

static const char *KW_PY[] = {"def", "return", "import", "for", "in", "if", "else", "elif",
    "while", "class", "None", "True", "False", "not", "with", NULL};
static const char *KW_JS[] = {"const", "let", "var", "function", "return", "if", "else", "for",
    "while", "class", "new", "typeof", "null", "true", "false", NULL};
static const char *KW_CPP[] = {"int", "return", "if", "else", "for", "while", "class", "struct",
    "const", "void", "using", "namespace", "std", "true", "false", "auto", NULL};
static const char *KW_C[] = {"int", "return", "if", "else", "for", "while", "struct", "const",
    "void", "char", "unsigned", "long", "static", "true", "false", NULL};
static const char *KW_GO[] = {"func", "return", "if", "else", "for", "range", "var", "const",
    "type", "struct", "package", "import", "map", "true", "false", NULL};
static const char *KW_RS[] = {"fn", "let", "mut", "return", "if", "else", "for", "while", "struct",
    "impl", "match", "use", "pub", "true", "false", NULL};
static const char *KW_JAVA[] = {"public", "private", "static", "void", "class", "int", "return",
    "if", "else", "for", "while", "new", "true", "false", NULL};
static const char *KW_SH[] = {"if", "then", "else", "fi", "for", "do", "done", "echo", "exit",
    "while", NULL};

static const char **keywords_for(const char *lang) {
    if (strcmp(lang, "py") == 0) {
        return KW_PY;
    }
    if (strcmp(lang, "js") == 0) {
        return KW_JS;
    }
    if (strcmp(lang, "cpp") == 0) {
        return KW_CPP;
    }
    if (strcmp(lang, "c") == 0) {
        return KW_C;
    }
    if (strcmp(lang, "go") == 0) {
        return KW_GO;
    }
    if (strcmp(lang, "rs") == 0) {
        return KW_RS;
    }
    if (strcmp(lang, "java") == 0) {
        return KW_JAVA;
    }
    return KW_SH;
}

static int is_keyword(const char *lang, const char *word) {
    const char **table = keywords_for(lang);
    for (int i = 0; table[i] != NULL; i++) {
        if (strcmp(table[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

static int contains_ci(const char *hay, const char *needle) {
    size_t hn = strlen(hay);
    size_t nn = strlen(needle);
    if (nn > hn) {
        return 0;
    }
    for (size_t i = 0; i + nn <= hn; i++) {
        size_t j = 0;
        while (j < nn) {
            if (ascii_lower((unsigned char)hay[i + j]) != ascii_lower((unsigned char)needle[j])) {
                break;
            }
            j++;
        }
        if (j == nn) {
            return 1;
        }
    }
    return 0;
}

void query_list(Store *store, const char *lang, char rows[][ROW_MAX], int *count) {
    char ids[CAPACITY][MAX_ID_LEN + 1];
    int total = 0;
    *count = 0;
    store_sorted_ids(store, ids, &total);
    for (int k = 0; k < total; k++) {
        Snippet *snippet = store_get(store, ids[k]);
        if (strcmp(lang, "*") != 0 && strcmp(snippet->lang, lang) != 0) {
            continue;
        }
        char tag_text[ROW_MAX];
        int used = 0;
        tag_text[0] = '\0';
        if (snippet->tag_count == 0) {
            strcpy(tag_text, "-");
        }
        for (int t = 0; t < snippet->tag_count; t++) {
            used += snprintf(tag_text + used, (size_t)(ROW_MAX - used), "%s%s",
                              t == 0 ? "" : ",", snippet->tags[t]);
        }
        char title[MAX_TITLE_LEN + 1];
        render_title(snippet->title, title);
        snprintf(rows[*count], ROW_MAX, "%s|%s|%d|%s|%s", snippet->id, snippet->lang,
                 snippet_line_count(snippet), tag_text, title);
        (*count)++;
    }
}

void query_search(Store *store, const char *term, char rows[][ROW_MAX], int *count) {
    char ids[CAPACITY][MAX_ID_LEN + 1];
    int total = 0;
    *count = 0;
    store_sorted_ids(store, ids, &total);
    for (int k = 0; k < total; k++) {
        Snippet *snippet = store_get(store, ids[k]);
        char title[MAX_TITLE_LEN + 1];
        render_title(snippet->title, title);
        int hit = contains_ci(title, term);
        for (int t = 0; t < snippet->tag_count && !hit; t++) {
            hit = contains_ci(snippet->tags[t], term);
        }
        for (int b = 0; b < snippet->body_count && !hit; b++) {
            hit = contains_ci(snippet->body[b], term);
        }
        if (hit) {
            snprintf(rows[*count], ROW_MAX, "%s|%s|%s", snippet->id, snippet->lang, title);
            (*count)++;
        }
    }
}

void expand_tabs(const char *line, char *out) {
    int col = 0;
    int used = 0;
    for (const char *p = line; *p; p++) {
        if (*p == '\t') {
            int pad = 4 - (col % 4);
            for (int i = 0; i < pad; i++) {
                out[used++] = ' ';
            }
            col += pad;
        } else {
            out[used++] = *p;
            col++;
        }
    }
    out[used] = '\0';
}

static void push_row(char rows[][FMT_LINE_MAX], int *count, const char *text) {
    if (*count >= FMT_MAX_LINES) {
        return;
    }
    strcpy(rows[*count], text);
    (*count)++;
}

static void trim_right(char *text) {
    size_t len = strlen(text);
    while (len > 0 && text[len - 1] == ' ') {
        len--;
        text[len] = '\0';
    }
}

static void wrap_line(const char *line, int width, char rows[][FMT_LINE_MAX], int *count) {
    if (width <= 0 || (int)strlen(line) <= width) {
        push_row(rows, count, line);
        return;
    }
    int lead = 0;
    while (line[lead] == ' ') {
        lead++;
    }
    char cont[FMT_LINE_MAX];
    int pad = lead + 4;
    for (int i = 0; i < pad; i++) {
        cont[i] = ' ';
    }
    cont[pad] = '\0';
    char rest[FMT_LINE_MAX];
    strcpy(rest, line);
    while ((int)strlen(rest) > width) {
        int len = (int)strlen(rest);
        int cut = -1;
        int from = width < len - 1 ? width : len - 1;
        for (int i = from; i >= 0; i--) {
            if (rest[i] == ' ') {
                cut = i;
                break;
            }
        }
        if (cut < 1) {
            cut = width;
        }
        char head[FMT_LINE_MAX];
        memcpy(head, rest, (size_t)cut);
        head[cut] = '\0';
        trim_right(head);
        char tail[FMT_LINE_MAX];
        int at = cut;
        while (rest[at] == ' ') {
            at++;
        }
        strcpy(tail, rest + at);
        if (tail[0] == '\0') {
            if (head[0] != '\0') {
                push_row(rows, count, head);
            }
            rest[0] = '\0';
            break;
        }
        if (head[0] == '\0') {
            strcpy(rest, tail);
            continue;
        }
        push_row(rows, count, head);
        snprintf(rest, FMT_LINE_MAX, "%s%s", cont, tail);
    }
    trim_right(rest);
    if (rest[0] != '\0') {
        push_row(rows, count, rest);
    }
}

void highlight_line(const char *line, const char *lang, char *out) {
    const char *comment = (strcmp(lang, "py") == 0 || strcmp(lang, "sh") == 0) ? "#" : "//";
    int n = (int)strlen(line);
    int i = 0;
    int used = 0;
    while (i < n) {
        char ch = line[i];
        if (comment[0] == '#' && ch == '#') {
            memcpy(out + used, "{#", 2);
            used += 2;
            memcpy(out + used, line + i, (size_t)(n - i));
            used += n - i;
            memcpy(out + used, "#}", 2);
            used += 2;
            break;
        }
        if (comment[0] == '/' && ch == '/' && i + 1 < n && line[i + 1] == '/') {
            memcpy(out + used, "{#", 2);
            used += 2;
            memcpy(out + used, line + i, (size_t)(n - i));
            used += n - i;
            memcpy(out + used, "#}", 2);
            used += 2;
            break;
        }
        if (ch == '"' || ch == '\'') {
            int j = -1;
            for (int k = i + 1; k < n; k++) {
                if (line[k] == ch) {
                    j = k;
                    break;
                }
            }
            if (j < 0) {
                j = n - 1;
            }
            memcpy(out + used, "<<", 2);
            used += 2;
            memcpy(out + used, line + i, (size_t)(j - i + 1));
            used += j - i + 1;
            memcpy(out + used, ">>", 2);
            used += 2;
            i = j + 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            int j = i;
            while (j < n && ((line[j] >= '0' && line[j] <= '9') || line[j] == '.')) {
                j++;
            }
            memcpy(out + used, "((", 2);
            used += 2;
            memcpy(out + used, line + i, (size_t)(j - i));
            used += j - i;
            memcpy(out + used, "))", 2);
            used += 2;
            i = j;
            continue;
        }
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_') {
            int j = i;
            while (j < n) {
                char c = line[j];
                if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                    (c >= '0' && c <= '9') || c == '_') {
                    j++;
                } else {
                    break;
                }
            }
            char word[MAX_BODY_LINE_LEN + 1];
            int span = j - i;
            if (span > MAX_BODY_LINE_LEN) {
                span = MAX_BODY_LINE_LEN;
            }
            memcpy(word, line + i, (size_t)span);
            word[span] = '\0';
            if (span == j - i && is_keyword(lang, word)) {
                memcpy(out + used, "[[", 2);
                used += 2;
                memcpy(out + used, word, (size_t)span);
                used += span;
                memcpy(out + used, "]]", 2);
                used += 2;
            } else {
                memcpy(out + used, line + i, (size_t)(j - i));
                used += j - i;
            }
            i = j;
            continue;
        }
        out[used++] = ch;
        i++;
    }
    out[used] = '\0';
}

void query_format(const Snippet *snippet, int width, const char *mode,
                  char rows[][FMT_LINE_MAX], int *count) {
    *count = 0;
    int blank_run = 0;
    for (int b = 0; b < snippet->body_count; b++) {
        char expanded[FMT_LINE_MAX];
        expand_tabs(snippet->body[b], expanded);
        trim_right(expanded);
        if (expanded[0] == '\0') {
            blank_run++;
            if (blank_run > 1) {
                continue;
            }
        } else {
            blank_run = 0;
        }
        wrap_line(expanded, width, rows, count);
    }
    while (*count > 0) {
        int last = *count - 1;
        int blank = 1;
        for (int i = 0; rows[last][i]; i++) {
            if (rows[last][i] != ' ') {
                blank = 0;
                break;
            }
        }
        if (!blank) {
            break;
        }
        (*count)--;
    }
    if (strcmp(mode, "hl") == 0) {
        for (int i = 0; i < *count; i++) {
            char marked[FMT_LINE_MAX];
            highlight_line(rows[i], snippet->lang, marked);
            strcpy(rows[i], marked);
        }
    }
}
