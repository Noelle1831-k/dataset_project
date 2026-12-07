#include "app.h"

void create_book(Store *store, char **args, int argc, char *out, size_t cap) {
    if (argc != 2) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (!valid_key(args[0]) || !valid_key(args[1])) {
        snprintf(out, cap, "ERR BAD_KEY");
        return;
    }
    if (find_book(store, args[0]) != NULL) {
        snprintf(out, cap, "ERR DUP_BOOK");
        return;
    }
    if (!add_book(store, args[0], args[1])) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    snprintf(out, cap, "OK BOOK %s", args[0]);
}

void create_note(Store *store, char **args, int argc, char *out, size_t cap) {
    if (argc < 5) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (!valid_key(args[0]) || !valid_key(args[1]) || !valid_key(args[2])) {
        snprintf(out, cap, "ERR BAD_KEY");
        return;
    }
    int score = 0;
    const char *error = score_arg(args[3], &score);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    if (find_book(store, args[1]) == NULL) {
        snprintf(out, cap, "ERR NO_BOOK");
        return;
    }
    if (find_note(store, args[0]) != NULL) {
        snprintf(out, cap, "ERR DUP_NOTE");
        return;
    }
    char text[TEXT_LEN];
    text_arg(args, argc, 4, text, TEXT_LEN);
    if (!add_note(store, args[0], args[1], args[2], score, text)) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    snprintf(out, cap, "OK ADD %s", args[0]);
}

void update_note(Store *store, char **args, int argc, char *out, size_t cap) {
    if (argc < 4) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    Note *note = find_note(store, args[0]);
    if (note == NULL) {
        snprintf(out, cap, "ERR NO_NOTE");
        return;
    }
    if (!valid_key(args[2])) {
        snprintf(out, cap, "ERR BAD_KEY");
        return;
    }
    int score = 0;
    const char *error = score_arg(args[1], &score);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    note->score = score;
    snprintf(note->tag, KEY_LEN, "%s", args[2]);
    text_arg(args, argc, 3, note->text, TEXT_LEN);
    snprintf(out, cap, "OK UPD %s", note->id);
}

void delete_note(Store *store, char **args, int argc, char *out, size_t cap) {
    if (argc != 1) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (find_note(store, args[0]) == NULL) {
        snprintf(out, cap, "ERR NO_NOTE");
        return;
    }
    remove_note(store, args[0]);
    snprintf(out, cap, "OK DEL %s", args[0]);
}

void toggle_mark(Store *store, char **args, int argc, char *out, size_t cap) {
    if (argc != 1) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    Note *note = find_note(store, args[0]);
    if (note == NULL) {
        snprintf(out, cap, "ERR NO_NOTE");
        return;
    }
    note->marked = 1 - note->marked;
    snprintf(out, cap, "OK MARK %s %d", note->id, note->marked);
}
