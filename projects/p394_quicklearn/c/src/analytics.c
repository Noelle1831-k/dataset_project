#include "app.h"

static int int_compare(const void *a, const void *b) {
    int va = *(const int *)a;
    int vb = *(const int *)b;
    if (va < vb) {
        return -1;
    }
    if (va > vb) {
        return 1;
    }
    return 0;
}

static int name_compare(const void *a, const void *b) {
    const char *sa = (const char *)a;
    const char *sb = (const char *)b;
    return strcmp(sa, sb);
}

void cmd_stats(Store *store, char *tokens[], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int total_count = store_count(store);
    int minutes = 0;
    int scores = 0;
    int buckets[5] = {0, 0, 0, 0, 0};
    int i = 0;
    while (i < total_count) {
        const Card *card = &store->cards[i];
        minutes += card->minutes;
        scores += card->score;
        if (card->difficulty >= 1 && card->difficulty <= 5) {
            buckets[card->difficulty - 1] += 1;
        }
        i += 1;
    }
    int mean = 0;
    if (total_count > 0) {
        mean = scores / total_count;
    }
    int median = 0;
    if (total_count > 0) {
        int *vals = (int *)malloc(sizeof(int) * (size_t)total_count);
        if (vals != NULL) {
            i = 0;
            while (i < total_count) {
                vals[i] = store->cards[i].score;
                i += 1;
            }
            qsort(vals, (size_t)total_count, sizeof(int), int_compare);
            median = vals[(total_count - 1) / 2];
            free(vals);
        }
    }
    printf("STATS %d %d %d %d\n", total_count, minutes, mean, median);
    printf("DIFF %d %d %d %d %d\n", buckets[0], buckets[1], buckets[2],
           buckets[3], buckets[4]);
    char *names = NULL;
    if (total_count > 0) {
        names = (char *)malloc((size_t)(ID_MAX + 1) * (size_t)total_count);
    }
    int j = 0;
    while (j < total_count && names != NULL) {
        char *slot = names + (size_t)j * (ID_MAX + 1);
        copy_str(slot, ID_MAX + 1, store->cards[j].category);
        j += 1;
    }
    int distinct = 0;
    if (names != NULL) {
        qsort(names, (size_t)total_count, ID_MAX + 1, name_compare);
        j = 0;
        while (j < total_count) {
            if (j == 0 || strcmp(names + (size_t)j * (ID_MAX + 1),
                                 names + (size_t)(j - 1) * (ID_MAX + 1)) != 0) {
                distinct += 1;
            }
            j += 1;
        }
    }
    printf("CATS %d\n", distinct);
    j = 0;
    while (j < total_count && names != NULL) {
        char *slot = names + (size_t)j * (ID_MAX + 1);
        if (j > 0 && strcmp(slot, names + (size_t)(j - 1) * (ID_MAX + 1)) == 0) {
            j += 1;
            continue;
        }
        int members = 0;
        int mins = 0;
        i = 0;
        while (i < total_count) {
            if (strcmp(store->cards[i].category, slot) == 0) {
                members += 1;
                mins += store->cards[i].minutes;
            }
            i += 1;
        }
        printf("CAT %s %d %d\n", slot, members, mins);
        j += 1;
    }
    if (names != NULL) {
        free(names);
    }
}
