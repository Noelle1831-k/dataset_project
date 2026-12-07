#include "app.h"

int score_of(const Note *note) {
    int total = note->rev * 50;
    total += (int)strlen(note->body) * 2;
    total += (int)strlen(note->tag) * 5;
    total += note->vcount * 7;
    return total;
}

int rank_notes(State *st, const char *tag, Note **out, int *scores) {
    int count = collect_notes(st, tag, out);
    int i = 0;
    for (i = 0; i < count; i += 1) {
        scores[i] = score_of(out[i]);
    }
    for (i = 1; i < count; i += 1) {
        Note *key_note = out[i];
        int key_score = scores[i];
        int j = i - 1;
        while (j >= 0) {
            int lower = scores[j] < key_score;
            int tie = scores[j] == key_score && strcmp(out[j]->id, key_note->id) > 0;
            if (!lower && !tie) {
                break;
            }
            out[j + 1] = out[j];
            scores[j + 1] = scores[j];
            j -= 1;
        }
        out[j + 1] = key_note;
        scores[j + 1] = key_score;
    }
    return count;
}

void cmd_rank(State *st, char **argv, int argc) {
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(argv[0], "*") != 0 && !valid_ident(argv[0], TAG_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    int limit = 0;
    if (!parse_uint(argv[1], 1000000, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    Note *picked[MAX_NOTES];
    int scores[MAX_NOTES];
    int count = rank_notes(st, argv[0], picked, scores);
    if (limit < count) {
        count = limit;
    }
    if (count == 0) {
        printf("RANK EMPTY\n");
        return;
    }
    int i = 0;
    for (i = 0; i < count; i += 1) {
        printf("RANK %d %s %d\n", i + 1, picked[i]->id, scores[i]);
    }
    printf("RANK END %d\n", count);
}
