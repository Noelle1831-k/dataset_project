#include "app.h"

int song_score(const Song *song) {
    return song->energy * 3 + song->pop * 2 + song->dur / 60;
}

bool outranks(const Song *left, const Song *right) {
    int left_score = song_score(left);
    int right_score = song_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->pop != right->pop) {
        return left->pop > right->pop;
    }
    return strcmp(left->id, right->id) < 0;
}

bool song_matches(const Song *song, const char *mood, const char *genre) {
    if (strcmp(mood, "any") != 0 && strcmp(song->mood, mood) != 0) {
        return false;
    }
    if (strcmp(genre, "any") != 0 && strcmp(song->genre, genre) != 0) {
        return false;
    }
    return true;
}

void rank_songs(Store *st, const char *mood, const char *genre,
                Song *out, int *out_n) {
    int n = 0;
    for (int i = 0; i < st->song_n; i += 1) {
        if (song_matches(&st->songs[i], mood, genre)) {
            out[n] = st->songs[i];
            n += 1;
        }
    }
    *out_n = n;
    int index = 1;
    while (index < n) {
        Song current = out[index];
        int probe = index - 1;
        while (probe >= 0 && outranks(&current, &out[probe])) {
            out[probe + 1] = out[probe];
            probe -= 1;
        }
        out[probe + 1] = current;
        index += 1;
    }
}
