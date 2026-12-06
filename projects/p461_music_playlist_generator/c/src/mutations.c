#include "app.h"

static bool word_field(const char *field) {
    return strcmp(field, "title") == 0 || strcmp(field, "genre") == 0 ||
           strcmp(field, "mood") == 0;
}

static bool num_field(const char *field) {
    return strcmp(field, "energy") == 0 || strcmp(field, "dur") == 0 ||
           strcmp(field, "pop") == 0;
}

void cmd_add(Store *st, int argc, char **argv) {
    if (argc != 8) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(argv[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!valid_word(argv[2]) || !valid_word(argv[3]) || !valid_word(argv[4])) {
        printf("ERR ARGS\n");
        return;
    }
    int energy = 0;
    int dur = 0;
    int pop = 0;
    if (!int_in(argv[5], 0, 100, &energy) ||
        !int_in(argv[6], 1, 3600, &dur) ||
        !int_in(argv[7], 0, 100, &pop)) {
        printf("ERR VALUE\n");
        return;
    }
    if (store_song(st, argv[1]) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    Song song;
    memset(&song, 0, sizeof(Song));
    strcpy(song.id, argv[1]);
    strcpy(song.title, argv[2]);
    strcpy(song.genre, argv[3]);
    strcpy(song.mood, argv[4]);
    song.energy = energy;
    song.dur = dur;
    song.pop = pop;
    if (store_add_song(st, &song) == NULL) {
        printf("ERR FULL\n");
        return;
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.op = 1;
    strcpy(entry.id, argv[1]);
    hist_record(st, &entry);
    printf("OK ADD %s\n", argv[1]);
}

void cmd_upd(Store *st, int argc, char **argv) {
    if (argc != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(argv[1])) {
        printf("ERR ID\n");
        return;
    }
    Song *song = store_song(st, argv[1]);
    if (song == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    const char *field = argv[2];
    const char *raw = argv[3];
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.op = 2;
    strcpy(entry.id, argv[1]);
    strcpy(entry.field, field);
    int number = 0;
    if (word_field(field)) {
        if (!valid_word(raw)) {
            printf("ERR VALUE\n");
            return;
        }
        if (strcmp(field, "title") == 0) {
            strcpy(entry.old_word, song->title);
        } else if (strcmp(field, "genre") == 0) {
            strcpy(entry.old_word, song->genre);
        } else {
            strcpy(entry.old_word, song->mood);
        }
        store_set_word(song, field, raw);
    } else if (num_field(field)) {
        int low = 0;
        int high = 100;
        if (strcmp(field, "dur") == 0) {
            low = 1;
            high = 3600;
        }
        if (!int_in(raw, low, high, &number)) {
            printf("ERR VALUE\n");
            return;
        }
        if (strcmp(field, "energy") == 0) {
            entry.old_num = song->energy;
        } else if (strcmp(field, "dur") == 0) {
            entry.old_num = song->dur;
        } else {
            entry.old_num = song->pop;
        }
        store_set_num(song, field, number);
    } else {
        printf("ERR FIELD\n");
        return;
    }
    hist_record(st, &entry);
    printf("OK UPD %s %s\n", argv[1], field);
}

void cmd_del(Store *st, int argc, char **argv) {
    if (argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(argv[1])) {
        printf("ERR ID\n");
        return;
    }
    Song removed;
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    memset(&removed, 0, sizeof(Song));
    if (!store_remove_song(st, argv[1], &removed, entry.pl_ids, entry.pl_idx,
                           &entry.pl_n)) {
        printf("ERR NOTFOUND\n");
        return;
    }
    entry.op = 3;
    strcpy(entry.id, argv[1]);
    entry.song = removed;
    hist_record(st, &entry);
    printf("OK DEL %s\n", argv[1]);
}

void cmd_gen(Store *st, int argc, char **argv) {
    if (argc != 6) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(argv[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!valid_word(argv[2])) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(argv[3], "any") != 0 && !valid_word(argv[3])) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(argv[4], "any") != 0 && !valid_word(argv[4])) {
        printf("ERR ARGS\n");
        return;
    }
    int count = 0;
    if (!int_in(argv[5], 1, 50, &count)) {
        printf("ERR VALUE\n");
        return;
    }
    if (store_playlist(st, argv[1]) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    if (st->pl_n >= MAX_PLAYLISTS) {
        printf("ERR FULL\n");
        return;
    }
    Song pool[MAX_SONGS];
    int pool_n = 0;
    rank_songs(st, argv[3], argv[4], pool, &pool_n);
    if (pool_n == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    Playlist *playlist = store_add_playlist(st, argv[1], argv[2], argv[3], argv[4]);
    if (playlist == NULL) {
        printf("ERR FULL\n");
        return;
    }
    int chosen = 0;
    while (chosen < pool_n && chosen < count) {
        strcpy(playlist->tracks[chosen], pool[chosen].id);
        chosen += 1;
    }
    playlist->count = chosen;
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.op = 4;
    strcpy(entry.pid, argv[1]);
    hist_record(st, &entry);
    printf("OK GEN %s %d\n", argv[1], chosen);
}
