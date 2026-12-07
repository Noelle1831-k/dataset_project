#include "app.h"

void record_simple(Store *state, const char *kind, int book_id) {
    if (state->history_count >= HISTORY_CAP) {
        return;
    }
    Action *action = &state->history[state->history_count];
    snprintf(action->kind, sizeof(action->kind), "%s", kind);
    action->book_id = book_id;
    action->was_read = false;
    state->history_count += 1;
}

void record_book(Store *state, const char *kind, const Book *book, bool was_read) {
    if (state->history_count >= HISTORY_CAP) {
        return;
    }
    Action *action = &state->history[state->history_count];
    snprintf(action->kind, sizeof(action->kind), "%s", kind);
    action->book = *book;
    action->book_id = book->id;
    action->was_read = was_read;
    state->history_count += 1;
}

int undo_actions(Store *state, int count) {
    int done = 0;
    while (done < count && state->history_count > 0) {
        state->history_count -= 1;
        Action action = state->history[state->history_count];
        if (strcmp(action.kind, "ADD") == 0) {
            int index = find_index(state, action.book_id);
            if (index >= 0) {
                remove_index(state, index);
            }
        } else if (strcmp(action.kind, "UPDATE") == 0) {
            int index = find_index(state, action.book.id);
            if (index >= 0) {
                state->books[index] = action.book;
            }
        } else if (strcmp(action.kind, "DEL") == 0) {
            add_book(state, &action.book);
            if (action.was_read) {
                add_reading(state, action.book.id);
            }
        } else if (strcmp(action.kind, "READ") == 0) {
            remove_reading(state, action.book_id);
        } else if (strcmp(action.kind, "DROP") == 0) {
            add_reading(state, action.book_id);
        }
        done += 1;
    }
    return done;
}

void undo_command(Store *state, const TokenList *tokens, char **out, int *out_count) {
    if (tokens->count != 1 && tokens->count != 2) {
        out[(*out_count)++] = "ERR ARGS";
        return;
    }
    int count = 1;
    if (tokens->count == 2) {
        if (!parse_integer(tokens->values[1], &count)) {
            out[(*out_count)++] = "ERR INT";
            return;
        }
        if (count < 1 || count > 100) {
            out[(*out_count)++] = "ERR RANGE";
            return;
        }
    }
    if (state->history_count == 0) {
        out[(*out_count)++] = "ERR NO_UNDO";
        return;
    }
    int done = undo_actions(state, count);
    char *line = malloc(32);
    if (line != NULL) {
        snprintf(line, 32, "OK UNDO %d", done);
    }
    out[(*out_count)++] = line;
}
