#include "app.h"

static void copy_text(char *dest, int cap, const char *source) {
    int index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        dest[index] = source[index];
        index++;
    }
    dest[index] = '\0';
}

void do_load(Store *store, History *history, char **args, int argc) {
    Song song;
    int words;
    if (argc != 3) {
        out_err("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_err("ID");
        return;
    }
    if (store_get(store, args[0]) != NULL) {
        out_err("DUP");
        return;
    }
    if (strlen(args[1]) > MAX_TITLE) {
        out_err("ARGS");
        return;
    }
    words = parse_lyrics(args[2], &song);
    if (words == 0) {
        out_err("EMPTY");
        return;
    }
    if (words < 0) {
        out_err("RANGE");
        return;
    }
    if (store_size(store) >= MAX_SONGS) {
        out_err("RANGE");
        return;
    }
    history_push(history, store);
    copy_text(song.id, MAX_ID + 1, args[0]);
    copy_text(song.title, MAX_TITLE + 1, args[1]);
    store_put(store, &song);
    printf("OK LOAD %s %d\n", args[0], words);
}

void do_append(Store *store, History *history, char **args, int argc) {
    Song extra;
    Song *song;
    int added;
    int index;
    if (argc != 2) {
        out_err("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_err("ID");
        return;
    }
    song = store_get(store, args[0]);
    if (song == NULL) {
        out_err("NOTFOUND");
        return;
    }
    added = parse_lyrics(args[1], &extra);
    if (added == 0) {
        out_err("EMPTY");
        return;
    }
    if (added < 0) {
        out_err("RANGE");
        return;
    }
    if (song->nwords + added > MAX_WORDS) {
        out_err("RANGE");
        return;
    }
    history_push(history, store);
    for (index = 0; index < added; index++) {
        strcpy(song->words[song->nwords + index], extra.words[index]);
    }
    for (index = 0; index < extra.nlines; index++) {
        song->line_end[song->nlines] = song->nwords + extra.line_end[index];
        song->nlines++;
    }
    song->nwords += added;
    printf("OK APPEND %s %d\n", args[0], song->nwords);
}

void do_update(Store *store, History *history, char **args, int argc) {
    Song next;
    Song *song;
    int words;
    if (argc != 3) {
        out_err("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_err("ID");
        return;
    }
    if (strlen(args[1]) > MAX_TITLE) {
        out_err("ARGS");
        return;
    }
    song = store_get(store, args[0]);
    if (song == NULL) {
        out_err("NOTFOUND");
        return;
    }
    words = parse_lyrics(args[2], &next);
    if (words == 0) {
        out_err("EMPTY");
        return;
    }
    if (words < 0) {
        out_err("RANGE");
        return;
    }
    history_push(history, store);
    song->nwords = next.nwords;
    song->nlines = next.nlines;
    memcpy(song->words, next.words, sizeof(song->words));
    memcpy(song->line_end, next.line_end, sizeof(song->line_end));
    copy_text(song->title, MAX_TITLE + 1, args[1]);
    printf("OK UPDATE %s %d\n", args[0], words);
}

void do_delete(Store *store, History *history, char **args, int argc) {
    if (argc != 1) {
        out_err("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_err("ID");
        return;
    }
    if (store_get(store, args[0]) == NULL) {
        out_err("NOTFOUND");
        return;
    }
    history_push(history, store);
    store_remove(store, args[0]);
    printf("OK DEL %s\n", args[0]);
}
