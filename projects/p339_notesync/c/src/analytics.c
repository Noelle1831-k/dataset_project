#include "app.h"

int mean_rev(State *st) {
    int total = 0;
    int count = 0;
    int i = 0;
    while (i < MAX_NOTES) {
        if (st->notes[i].used) {
            total += st->notes[i].rev;
            count += 1;
        }
        i += 1;
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

int median_rev(State *st) {
    int values[MAX_NOTES];
    int count = 0;
    int i = 0;
    while (i < MAX_NOTES) {
        if (st->notes[i].used) {
            values[count] = st->notes[i].rev;
            count += 1;
        }
        i += 1;
    }
    if (count == 0) {
        return 0;
    }
    for (i = 1; i < count; i += 1) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    return values[(count - 1) / 2];
}

void dominant_tag(State *st, char *out, int out_size) {
    char best[TAG_LEN + 1];
    int best_count = 0;
    snprintf(best, sizeof(best), "-");
    int i = 0;
    while (i < MAX_NOTES) {
        if (!st->notes[i].used) {
            i += 1;
            continue;
        }
        const char *tag = st->notes[i].tag;
        int count = 0;
        int j = 0;
        while (j < MAX_NOTES) {
            if (st->notes[j].used && strcmp(st->notes[j].tag, tag) == 0) {
                count += 1;
            }
            j += 1;
        }
        if (count > best_count || (count == best_count && strcmp(tag, best) < 0)) {
            snprintf(best, sizeof(best), "%s", tag);
            best_count = count;
        }
        i += 1;
    }
    snprintf(out, (size_t)out_size, "%s", best);
}

int total_revs(State *st) {
    int total = 0;
    int i = 0;
    while (i < MAX_NOTES) {
        if (st->notes[i].used) {
            total += st->notes[i].rev;
        }
        i += 1;
    }
    return total;
}

void cmd_stats(State *st, char **argv, int argc) {
    char best[TAG_LEN + 1];
    (void)argv;
    if (argc != 0) {
        printf("ERR ARG\n");
        return;
    }
    dominant_tag(st, best, TAG_LEN + 1);
    printf("STATS notes %d\n", st->note_count);
    printf("STATS revs %d\n", total_revs(st));
    printf("STATS meanrev %d\n", mean_rev(st));
    printf("STATS medrev %d\n", median_rev(st));
    printf("STATS tag %s\n", best);
    printf("STATS devices %d\n", st->device_count);
    printf("STATS synced %d\n", st->c_synced);
    printf("STATS END\n");
}
