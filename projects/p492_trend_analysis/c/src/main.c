#include "app.h"

char *handle_range(Store *store, char **args, size_t nargs) {
    if (nargs != 2) {
        return text_dup("ERR ARGS");
    }
    long long lo = 0;
    enum IntStatus status = classify_int(args[0], 0, SCORE_MAX, &lo);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    long long hi = 0;
    status = classify_int(args[1], 0, SCORE_MAX, &hi);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    if (lo > hi) {
        return text_dup("ERR RANGE");
    }
    Item **rows = NULL;
    size_t count = range_scan(store, lo, hi, &rows);
    Buf out;
    buf_init(&out);
    buf_appendf(&out, "RANGE %zu", count);
    size_t idx = 0;
    while (idx < count) {
        buf_appendf(&out, "\nITEM %s %lld", rows[idx]->id, rows[idx]->score);
        idx += 1;
    }
    buf_append(&out, "\nEND");
    free(rows);
    return buf_take(&out);
}

char *handle_topn(Store *store, char **args, size_t nargs) {
    if (nargs != 1) {
        return text_dup("ERR ARGS");
    }
    long long k = 0;
    enum IntStatus status = parse_topk(args[0], &k);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    Item **rows = NULL;
    size_t count = top_rows(store, k, &rows);
    long long *ranks = dense_rank(rows, count, trend_of);
    Buf out;
    buf_init(&out);
    size_t idx = 0;
    while (idx < count) {
        if (idx > 0) {
            buf_append(&out, "\n");
        }
        buf_appendf(&out, "TOP %lld %s %lld", ranks[idx], rows[idx]->id, trend_of(rows[idx]));
        idx += 1;
    }
    if (count > 0) {
        buf_append(&out, "\n");
    }
    buf_appendf(&out, "END %zu", count);
    free(ranks);
    free(rows);
    return buf_take(&out);
}

char *handle_cat(Store *store, char **args, size_t nargs) {
    if (nargs != 1) {
        return text_dup("ERR ARGS");
    }
    if (!valid_category(args[0])) {
        return text_dup("ERR CAT");
    }
    return category_report(store, args[0]);
}

char *handle_command(Store *store, History *hist, Tokens *tokens) {
    const char *cmd = tokens->parts[0];
    char **args = tokens->parts + 1;
    size_t nargs = tokens->count - 1;
    if (strcmp(cmd, "ADD") == 0) {
        return do_add(store, hist, args, nargs);
    } else if (strcmp(cmd, "UPD") == 0) {
        return do_update(store, hist, args, nargs);
    } else if (strcmp(cmd, "VIEW") == 0) {
        return do_view(store, hist, args, nargs);
    } else if (strcmp(cmd, "DEL") == 0) {
        return do_delete(store, hist, args, nargs);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (nargs != 0) {
            return text_dup("ERR ARGS");
        }
        return undo_cmd(store, hist);
    } else if (strcmp(cmd, "TOPN") == 0) {
        return handle_topn(store, args, nargs);
    } else if (strcmp(cmd, "CAT") == 0) {
        return handle_cat(store, args, nargs);
    } else if (strcmp(cmd, "RANGE") == 0) {
        return handle_range(store, args, nargs);
    } else if (strcmp(cmd, "STATS") == 0) {
        if (nargs != 0) {
            return text_dup("ERR ARGS");
        }
        return global_report(store);
    }
    return text_dup("ERR CMD");
}

int run_stream(void) {
    Store store;
    History hist;
    store_init(&store);
    hist_init(&hist);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokens_init(&tokens);
        if (tokenize(line, &tokens)) {
            if (strcmp(tokens.parts[0], "QUIT") == 0) {
                if (tokens.count > 1) {
                    puts("ERR ARGS");
                    tokens_free(&tokens);
                    continue;
                }
                puts("BYE");
                tokens_free(&tokens);
                break;
            }
            char *reply = handle_command(&store, &hist, &tokens);
            if (reply != NULL) {
                puts(reply);
                free(reply);
            }
        }
        tokens_free(&tokens);
    }
    hist_free(&hist);
    store_free(&store);
    return 0;
}

int main(void) {
    return run_stream();
}
