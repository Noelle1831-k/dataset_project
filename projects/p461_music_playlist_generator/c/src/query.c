#include "app.h"

void song_line(const Song *song) {
    printf("SONG %s %s %s %s %d %d %d %d\n", song->id, song->title, song->genre,
           song->mood, song->energy, song->dur, song->pop, song_score(song));
}

void cmd_list(Store *st, int argc, char **argv) {
    if (argc != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(argv[1], "any") != 0 && !valid_word(argv[1])) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(argv[2], "any") != 0 && !valid_word(argv[2])) {
        printf("ERR ARGS\n");
        return;
    }
    int low = 0;
    int high = 0;
    if (!int_in(argv[3], 0, 100, &low) || !int_in(argv[4], 0, 100, &high)) {
        printf("ERR VALUE\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    Song found[MAX_SONGS];
    int found_n = 0;
    for (int i = 0; i < st->song_n; i += 1) {
        Song *song = &st->songs[i];
        if (strcmp(argv[1], "any") != 0 && strcmp(song->genre, argv[1]) != 0) {
            continue;
        }
        if (strcmp(argv[2], "any") != 0 && strcmp(song->mood, argv[2]) != 0) {
            continue;
        }
        if (song->energy < low || song->energy > high) {
            continue;
        }
        found[found_n] = *song;
        found_n += 1;
    }
    for (int i = 1; i < found_n; i += 1) {
        Song current = found[i];
        int probe = i - 1;
        while (probe >= 0 && strcmp(found[probe].id, current.id) > 0) {
            found[probe + 1] = found[probe];
            probe -= 1;
        }
        found[probe + 1] = current;
    }
    printf("LIST %d\n", found_n);
    for (int i = 0; i < found_n; i += 1) {
        song_line(&found[i]);
    }
    printf("END\n");
}

void cmd_show(Store *st, int argc, char **argv) {
    if (argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    Playlist *playlist = store_playlist(st, argv[1]);
    if (playlist == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    printf("PLAYLIST %s %s %d\n", playlist->id, playlist->name, playlist->count);
    int rank = 1;
    for (int i = 0; i < playlist->count; i += 1) {
        Song *song = store_song(st, playlist->tracks[i]);
        if (song == NULL) {
            continue;
        }
        printf("TRACK %d %s %s %s %s %d %d %d %d\n", rank, song->id, song->title,
               song->genre, song->mood, song->energy, song->dur, song->pop,
               song_score(song));
        rank += 1;
    }
    printf("END\n");
}
