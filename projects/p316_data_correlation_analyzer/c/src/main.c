#include "app.h"

void buffer_init(Buffer *buf) {
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

void buffer_free(Buffer *buf) {
    if (buf->data != NULL) {
        free(buf->data);
    }
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

static void buffer_reserve(Buffer *buf, int extra) {
    int need = buf->len + extra + 1;
    if (need <= buf->cap) {
        return;
    }
    int next = buf->cap == 0 ? 64 : buf->cap;
    while (next < need) {
        next *= 2;
    }
    char *grown = (char *)realloc(buf->data, (size_t)next);
    if (grown == NULL) {
        return;
    }
    buf->data = grown;
    buf->cap = next;
}

void buffer_text(Buffer *buf, const char *text) {
    int length = (int)strlen(text);
    buffer_reserve(buf, length);
    if (buf->data == NULL) {
        return;
    }
    memcpy(buf->data + buf->len, text, (size_t)length);
    buf->len += length;
    buf->data[buf->len] = '\0';
}

void buffer_line(Buffer *buf, const char *text) {
    buffer_text(buf, text);
    buffer_text(buf, "\n");
}

void buffer_format(Buffer *buf, const char *fmt, ...) {
    char tmp[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(tmp, sizeof(tmp), fmt, args);
    va_end(args);
    buffer_text(buf, tmp);
}

static void emit_error(Buffer *out, const char *code) {
    buffer_format(out, "ERR %s", code);
    buffer_line(out, "");
}

void dispatch(Store *store, History *history, char **tokens, int count,
              Buffer *out) {
    char *name = tokens[0];
    normalize_command(name);
    char **args = tokens + 1;
    int argc = count - 1;
    if (strcmp(name, "VAR") == 0) {
        command_var(store, history, args, argc, out);
        return;
    }
    if (strcmp(name, "ADD") == 0) {
        command_add(store, history, args, argc, out);
        return;
    }
    if (strcmp(name, "DEL") == 0) {
        command_del(store, history, args, argc, out);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        command_undo(store, history, args, argc, out);
        return;
    }
    if (strcmp(name, "LIST") == 0) {
        query_list(store, args, argc, out);
        return;
    }
    if (strcmp(name, "RANGE") == 0) {
        query_range(store, args, argc, out);
        return;
    }
    if (strcmp(name, "RANK") == 0) {
        command_rank(store, args, argc, out);
        return;
    }
    if (strcmp(name, "CORR") == 0) {
        command_corr(store, args, argc, out);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        command_stats(store, args, argc, out);
        return;
    }
    if (strcmp(name, "MATRIX") == 0) {
        command_matrix(store, args, argc, out);
        return;
    }
    emit_error(out, "SYNTAX");
}

int run_stream(void) {
    Store store;
    History history;
    Buffer out;
    store_init(&store);
    history_init(&history);
    buffer_init(&out);
    char line[LINE_CAP];
    while (fgets(line, LINE_CAP, stdin) != NULL) {
        char *tokens[TOKEN_CAP];
        int count = tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        normalize_command(tokens[0]);
        if (count == 1 && strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count, &out);
        if (out.len > 0) {
            fwrite(out.data, 1, (size_t)out.len, stdout);
            out.len = 0;
            if (out.data != NULL) {
                out.data[0] = '\0';
            }
        }
    }
    buffer_free(&out);
    history_free(&history);
    store_free(&store);
    return 0;
}

int main(void) {
    return run_stream();
}
