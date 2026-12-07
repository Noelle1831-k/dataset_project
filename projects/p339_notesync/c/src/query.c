#include "app.h"

int tag_match(const Note *note, const char *tag) {
    if (strcmp(tag, "*") == 0) {
        return 1;
    }
    return strcmp(note->tag, tag) == 0;
}

int collect_notes(State *st, const char *tag, Note **out) {
    int count = 0;
    int i = 0;
    while (i < MAX_NOTES) {
        if (st->notes[i].used && tag_match(&st->notes[i], tag)) {
            out[count] = &st->notes[i];
            count += 1;
        }
        i += 1;
    }
    for (i = 1; i < count; i += 1) {
        Note *key = out[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out[j]->id, key->id) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    return count;
}

int collect_pending(State *st, int cursor, Note **out) {
    int count = 0;
    int i = 0;
    while (i < MAX_NOTES) {
        if (st->notes[i].used && st->notes[i].mod_seq > cursor) {
            out[count] = &st->notes[i];
            count += 1;
        }
        i += 1;
    }
    for (i = 1; i < count; i += 1) {
        Note *key = out[i];
        int j = i - 1;
        while (j >= 0) {
            int after = out[j]->mod_seq > key->mod_seq;
            int tie = out[j]->mod_seq == key->mod_seq && strcmp(out[j]->id, key->id) > 0;
            if (!after && !tie) {
                break;
            }
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    return count;
}
