#include "app.h"

static void result(char *out, int cap, const char *text) {
    snprintf(out, (size_t)cap, "%s", text);
}

void mutations_create(Store *store, History *history, char *args[], int nargs,
                      char *out, int cap) {
    char genre[MAX_GENRE + 1];
    Song *song;
    if (nargs != 2) {
        result(out, cap, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        result(out, cap, "ERR ID");
        return;
    }
    if (normalize_token(args[1], genre, MAX_GENRE + 1) <= 0) {
        result(out, cap, "ERR ARGS");
        return;
    }
    if (store_find(store, args[0]) != NULL) {
        result(out, cap, "ERR EXISTS");
        return;
    }
    song = store_create(store, args[0], genre);
    if (song == NULL) {
        result(out, cap, "ERR LIMIT");
        return;
    }
    history_record(history, "CREATE", args[0], 0, "");
    snprintf(out, (size_t)cap, "OK CREATE %s %s", args[0], genre);
}

void mutations_add(Store *store, History *history, char *args[], int nargs,
                   char *out, int cap) {
    char text[MAX_TEXT];
    Song *song;
    int count;
    if (nargs < 2) {
        result(out, cap, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        result(out, cap, "ERR ID");
        return;
    }
    song = store_find(store, args[0]);
    if (song == NULL) {
        result(out, cap, "ERR NO_SONG");
        return;
    }
    count = normalize_words(&args[1], nargs - 1, text, MAX_TEXT);
    if (count == 0) {
        result(out, cap, "ERR TEXT");
        return;
    }
    if (count < 0 || song->line_count >= MAX_LINES) {
        result(out, cap, "ERR LIMIT");
        return;
    }
    int number = store_add_line(song, text);
    int words = 1;
    int index;
    for (index = 0; text[index] != '\0'; index += 1) {
        if (text[index] == ' ') {
            words += 1;
        }
    }
    history_record(history, "ADD", args[0], 0, "");
    snprintf(out, (size_t)cap, "OK ADD %s %d %d", args[0], number, words);
}

void mutations_set(Store *store, History *history, char *args[], int nargs,
                   char *out, int cap) {
    char text[MAX_TEXT];
    char old_text[MAX_TEXT];
    Song *song;
    int number = 0;
    int count;
    if (nargs < 3) {
        result(out, cap, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        result(out, cap, "ERR ID");
        return;
    }
    song = store_find(store, args[0]);
    if (song == NULL) {
        result(out, cap, "ERR NO_SONG");
        return;
    }
    if (!positive_int(args[1], &number) || number > song->line_count) {
        result(out, cap, "ERR LINE");
        return;
    }
    count = normalize_words(&args[2], nargs - 2, text, MAX_TEXT);
    if (count == 0) {
        result(out, cap, "ERR TEXT");
        return;
    }
    if (count < 0) {
        result(out, cap, "ERR LIMIT");
        return;
    }
    int index = number - 1;
    int words = 1;
    int word_index;
    for (word_index = 0; text[word_index] != '\0'; word_index += 1) {
        if (text[word_index] == ' ') {
            words += 1;
        }
    }
    snprintf(old_text, MAX_TEXT, "%s", song->lines[index]);
    store_set_line(song, index, text);
    history_record(history, "SET", args[0], index, old_text);
    snprintf(out, (size_t)cap, "OK SET %s %d %d", args[0], number, words);
}

void mutations_del(Store *store, History *history, char *args[], int nargs,
                   char *out, int cap) {
    char old_text[MAX_TEXT];
    Song *song;
    int number = 0;
    if (nargs != 2) {
        result(out, cap, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        result(out, cap, "ERR ID");
        return;
    }
    song = store_find(store, args[0]);
    if (song == NULL) {
        result(out, cap, "ERR NO_SONG");
        return;
    }
    if (!positive_int(args[1], &number) || number > song->line_count) {
        result(out, cap, "ERR LINE");
        return;
    }
    if (!store_delete_line(song, number - 1, old_text, MAX_TEXT)) {
        result(out, cap, "ERR LINE");
        return;
    }
    history_record(history, "DEL", args[0], number - 1, old_text);
    snprintf(out, (size_t)cap, "OK DEL %s %d %d", args[0], number, song->line_count);
}
