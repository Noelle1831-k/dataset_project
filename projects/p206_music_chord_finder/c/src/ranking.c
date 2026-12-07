#include "app.h"

static int template_tones(const char *quality, int *tones) {
    if (strcmp(quality, "maj") == 0) {
        tones[0] = 0; tones[1] = 4; tones[2] = 7;
        return 3;
    }
    if (strcmp(quality, "min") == 0) {
        tones[0] = 0; tones[1] = 3; tones[2] = 7;
        return 3;
    }
    if (strcmp(quality, "dim") == 0) {
        tones[0] = 0; tones[1] = 3; tones[2] = 6;
        return 3;
    }
    if (strcmp(quality, "aug") == 0) {
        tones[0] = 0; tones[1] = 4; tones[2] = 8;
        return 3;
    }
    if (strcmp(quality, "sus4") == 0) {
        tones[0] = 0; tones[1] = 5; tones[2] = 7;
        return 3;
    }
    if (strcmp(quality, "dom7") == 0) {
        tones[0] = 0; tones[1] = 4; tones[2] = 7; tones[3] = 10;
        return 4;
    }
    if (strcmp(quality, "min7") == 0) {
        tones[0] = 0; tones[1] = 3; tones[2] = 7; tones[3] = 10;
        return 4;
    }
    tones[0] = 0; tones[1] = 4; tones[2] = 7; tones[3] = 11;
    return 4;
}

Candidate score_candidate(int root, const char *quality,
    const int *pitches, int pitch_count, int key) {
    int tones[4] = {0, 0, 0, 0};
    int tone_count = template_tones(quality, tones);
    int absolute[4] = {0, 0, 0, 0};
    for (int i = 0; i < tone_count; ++i) {
        absolute[i] = (root + tones[i]) % 12;
    }
    int matched = 0;
    for (int i = 0; i < pitch_count; ++i) {
        for (int j = 0; j < tone_count; ++j) {
            if (pitches[i] == absolute[j]) {
                matched += 1;
                break;
            }
        }
    }
    int missing = tone_count - matched;
    int extra = pitch_count - matched;
    Candidate row;
    row.root = root;
    snprintf(row.quality, sizeof(row.quality), "%s", quality);
    row.score = matched * 100 - missing * 35 - extra * 20;
    row.matched = matched;
    row.missing = missing;
    if (root == key) {
        row.score += 30;
    } else if (root == (key + 7) % 12) {
        row.score += 12;
    }
    return row;
}

static int distance_to_key(int root, int key) {
    return root >= key ? root - key : key - root;
}

static bool candidate_better(const Candidate *a, const Candidate *b, int key) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->missing != b->missing) {
        return a->missing < b->missing;
    }
    int da = distance_to_key(a->root, key);
    int db = distance_to_key(b->root, key);
    if (da != db) {
        return da < db;
    }
    if (a->root != b->root) {
        return a->root < b->root;
    }
    return quality_index(a->quality) < quality_index(b->quality);
}

int rank_candidates(const int *pitches, int pitch_count, int key, Candidate *rows) {
    int count = 0;
    for (int root = 0; root < 12; ++root) {
        for (int q = 0; q < 8; ++q) {
            const char *quality = "";
            if (q == 0) { quality = "maj"; }
            if (q == 1) { quality = "min"; }
            if (q == 2) { quality = "dim"; }
            if (q == 3) { quality = "aug"; }
            if (q == 4) { quality = "sus4"; }
            if (q == 5) { quality = "dom7"; }
            if (q == 6) { quality = "min7"; }
            if (q == 7) { quality = "maj7"; }
            rows[count] = score_candidate(root, quality, pitches, pitch_count, key);
            count += 1;
        }
    }
    for (int i = 1; i < count; ++i) {
        Candidate current = rows[i];
        int j = i - 1;
        while (j >= 0 && candidate_better(&current, &rows[j], key)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = current;
    }
    return count;
}

static bool row_before(const ChordRow *a, const ChordRow *b) {
    if (a->start != b->start) {
        return a->start < b->start;
    }
    if (a->chord.root != b->chord.root) {
        return a->chord.root < b->chord.root;
    }
    int qa = quality_index(a->chord.quality);
    int qb = quality_index(b->chord.quality);
    if (qa != qb) {
        return qa < qb;
    }
    return a->position < b->position;
}

int ordered_chords(const Song *song, ChordRow *rows) {
    for (int i = 0; i < song->chord_count; ++i) {
        rows[i].position = i + 1;
        rows[i].start = chord_start(song, i + 1);
        rows[i].chord = song->chords[i];
    }
    for (int i = 1; i < song->chord_count; ++i) {
        ChordRow current = rows[i];
        int j = i - 1;
        while (j >= 0 && row_before(&current, &rows[j])) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = current;
    }
    return song->chord_count;
}

void cmd_detect(Store *store, char **args, int argc, char *out, size_t outsz) {
    if (argc != 2) {
        snprintf(out, outsz, "ERR ARGS");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, outsz, "ERR ID");
        return;
    }
    int pitches[6];
    int pitch_count = parse_pitch_classes(args[1], pitches);
    if (pitch_count < 0) {
        snprintf(out, outsz, "ERR PCS");
        return;
    }
    Song *song = find_song(store, args[0]);
    if (song == NULL) {
        snprintf(out, outsz, "ERR NO_SONG");
        return;
    }
    Candidate rows[96];
    int count = rank_candidates(pitches, pitch_count, song->key, rows);
    (void)count;
    size_t used = 0;
    out[0] = '\0';
    for (int i = 0; i < 3; ++i) {
        int written = snprintf(out + used, outsz - used, "%s %d %s %d %d\n",
            i == 0 ? "BEST" : "ALT", rows[i].root, rows[i].quality,
            rows[i].score, rows[i].matched);
        if (written < 0 || (size_t)written >= outsz - used) {
            break;
        }
        used += (size_t)written;
    }
    snprintf(out + used, outsz - used, "DETECT_END");
}
