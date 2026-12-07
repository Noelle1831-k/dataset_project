#include "app.h"

static void run_search(Store *state, const TokenList *tokens) {
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    char term[TOKEN_LEN];
    if (!text_field(tokens->values[1], 200, term)) {
        printf("ERR FIELD\n");
        return;
    }
    MatchList matches;
    search_matches(state, term, &matches);
    if (matches.count == 0) {
        printf("NONE\n");
        return;
    }
    sort_matches(&matches);
    for (int i = 0; i < matches.count; ++i) {
        printf("RESULT %d %d %d %s\n", matches.items[i].book.id,
               matches.items[i].relevance, matches.items[i].book.score,
               matches.items[i].book.title);
    }
}

static void run_list(Store *state, const TokenList *tokens) {
    if (tokens->count != 1 && tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int low = 0;
    int high = 2100;
    if (tokens->count == 3) {
        if (!parse_integer(tokens->values[1], &low) ||
            !parse_integer(tokens->values[2], &high)) {
            printf("ERR INT\n");
            return;
        }
        if (low < 0 || high > 2100 || low > high) {
            printf("ERR RANGE\n");
            return;
        }
    }
    BookList selected;
    year_range(state, low, high, &selected);
    if (selected.count == 0) {
        printf("NONE\n");
        return;
    }
    sort_books(&selected);
    for (int i = 0; i < selected.count; ++i) {
        printf("LIST %d %d %d %s\n", selected.items[i].id, selected.items[i].year,
               selected.items[i].score, selected.items[i].title);
    }
}

static void dispatch(Store *state, const TokenList *tokens) {
    char *out[4];
    int out_count = 0;
    const char *command = tokens->values[0];
    if (strcmp(command, "ADD") == 0) {
        add_book_command(state, tokens, out, &out_count);
    } else if (strcmp(command, "UPDATE") == 0) {
        update_book_command(state, tokens, out, &out_count);
    } else if (strcmp(command, "DEL") == 0) {
        delete_book_command(state, tokens, out, &out_count);
    } else if (strcmp(command, "SEARCH") == 0) {
        run_search(state, tokens);
    } else if (strcmp(command, "LIST") == 0) {
        run_list(state, tokens);
    } else if (strcmp(command, "READ") == 0) {
        read_book_command(state, tokens, out, &out_count);
    } else if (strcmp(command, "DROP") == 0) {
        drop_book_command(state, tokens, out, &out_count);
    } else if (strcmp(command, "UNDO") == 0) {
        undo_command(state, tokens, out, &out_count);
    } else if (strcmp(command, "STATS") == 0) {
        if (tokens->count != 1) {
            out[out_count++] = "ERR ARGS";
        } else {
            char stats[512];
            format_stats(state, stats);
            printf("%s\n", stats);
        }
    } else {
        out[out_count++] = "ERR CMD";
    }
    for (int i = 0; i < out_count; ++i) {
        if (out[i] == NULL) {
            continue;
        }
        printf("%s\n", out[i]);
        if (strncmp(out[i], "OK ", 3) == 0) {
            free(out[i]);
        }
    }
}

int main(void) {
    static Store state;
    char line[LINE_MAX_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *clean = trim_in_place(line);
        if (*clean == '\0') {
            continue;
        }
        TokenList tokens;
        if (!tokenize_line(clean, &tokens) || tokens.count == 0) {
            printf("ERR ARGS\n");
            continue;
        }
        if (strcmp(tokens.values[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, &tokens);
    }
    return 0;
}
