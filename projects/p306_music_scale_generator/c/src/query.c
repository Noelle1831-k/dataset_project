#include "app.h"

void expand_notes(const Scale *scale, int octaves, int *out, int *out_count) {
    int base = 60 + scale->root;
    int count = 0;
    int octave = 0;
    while (octave < octaves) {
        int shift = 12 * octave;
        for (int index = 0; index < scale->degrees; index += 1) {
            int midi = base + shift + scale->pattern[index];
            if (midi > 127) {
                continue;
            }
            if (midi < 0) {
                continue;
            }
            out[count] = midi;
            count += 1;
        }
        octave += 1;
    }
    *out_count = count;
}

void cmd_notes(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    const char *scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        printf("ERR ID\n");
        return;
    }
    int found = store_find(store, scale_id);
    if (found < 0) {
        printf("ERR NOENT\n");
        return;
    }
    long long octaves = 0;
    if (!parse_int(tokens[2], &octaves)) {
        printf("ERR ARG\n");
        return;
    }
    if (octaves < MIN_OCTAVES || octaves > MAX_OCTAVES) {
        printf("ERR ARG\n");
        return;
    }
    int notes[MAX_OCTAVES * PATTERN_MAX_DEGREES];
    int note_count = 0;
    expand_notes(&store->items[found], (int)octaves, notes, &note_count);
    char name[8];
    printf("NOTES %s %d", scale_id, note_count);
    for (int index = 0; index < note_count; index += 1) {
        note_name(notes[index], name, sizeof(name));
        printf(" %d:%s", notes[index], name);
    }
    printf("\n");
}
