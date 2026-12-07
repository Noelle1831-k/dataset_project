#include "app.h"

void mean_prio(int total, int count, char *dst, size_t cap) {
    if (count == 0) {
        snprintf(dst, cap, "-");
        return;
    }
    snprintf(dst, cap, "%d", total / count);
}

void median_prio(int *values, int count, char *dst, size_t cap) {
    if (count == 0) {
        snprintf(dst, cap, "-");
        return;
    }
    int i = 1;
    while (i < count) {
        int moving = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > moving) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = moving;
        i += 1;
    }
    snprintf(dst, cap, "%d", values[(count - 1) / 2]);
}

int top_book(Vault *vault, char *dst, size_t cap) {
    int best = -1;
    int best_count = 0;
    for (int i = 0; i < vault->book_count; i += 1) {
        int count = book_active_count(vault, vault->books[i].id);
        if (count > best_count) {
            best = i;
            best_count = count;
        } else if (count == best_count && count > 0 &&
                   strcmp(vault->books[i].id, vault->books[best].id) < 0) {
            best = i;
        }
    }
    if (best < 0) {
        snprintf(dst, cap, "-");
    } else {
        snprintf(dst, cap, "%s", vault->books[best].id);
    }
    return best_count;
}

int op_stats(Vault *vault, char toks[][MAX_TOK], int n) {
    int prios[MAX_NOTES];
    char mean[16];
    char median[16];
    char book[MAX_ID];
    (void)toks;
    if (n != 1) {
        printf("ERR ARG\n");
        return 0;
    }
    int active = 0;
    int total_prio = 0;
    int total_bytes = 0;
    int longest = 0;
    for (int i = 0; i < vault->note_count; i += 1) {
        Note *note = &vault->notes[i];
        if (note->deleted) {
            continue;
        }
        prios[active] = note->prio;
        total_prio += note->prio;
        int size = note_size(note);
        total_bytes += size;
        if (size > longest) {
            longest = size;
        }
        active += 1;
    }
    int deleted = vault->note_count - active;
    mean_prio(total_prio, active, mean, sizeof(mean));
    median_prio(prios, active, median, sizeof(median));
    int top_count = top_book(vault, book, sizeof(book));
    printf("STATS %d %d %d %d %s %s %d %d %s %d\n", vault->book_count, active, deleted,
           total_prio, mean, median, longest, total_bytes, book, top_count);
    return 0;
}
