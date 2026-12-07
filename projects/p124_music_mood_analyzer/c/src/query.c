#include "app.h"

static const char *MOOD_NAMES[7] = {
    "euphoric", "energetic", "happy", "calm", "melancholic", "mellow", "tense"
};

int resolve_mood(const char *text, char *out) {
    char candidate[MAX_TOKEN_LEN];
    int index = 0;
    while (text[index] != '\0' && index < MAX_TOKEN_LEN - 1) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            candidate[index] = (char)(ch + 32);
        } else {
            candidate[index] = ch;
        }
        index += 1;
    }
    candidate[index] = '\0';
    int slot = 0;
    while (slot < 7) {
        if (strcmp(candidate, MOOD_NAMES[slot]) == 0) {
            strncpy(out, MOOD_NAMES[slot], 15);
            out[15] = '\0';
            return 1;
        }
        slot += 1;
    }
    return 0;
}

void format_show(const Track *track, char *out) {
    snprintf(out, 160, "OK SHOW %s %d %d %d %d %s %d", track->id, track->tempo,
             track->energy, track->valence, track->acoustic, track->mood, track->score);
}

int filter_by_mood(const Track *in, int n, const char *mood, Track *out) {
    int kept = 0;
    int index = 0;
    while (index < n) {
        if (strcmp(in[index].mood, mood) == 0) {
            out[kept] = in[index];
            kept += 1;
        }
        index += 1;
    }
    return kept;
}

int count_mood(const Track *tracks, int n, const char *mood) {
    int total = 0;
    int index = 0;
    while (index < n) {
        if (strcmp(tracks[index].mood, mood) == 0) {
            total += 1;
        }
        index += 1;
    }
    return total;
}
