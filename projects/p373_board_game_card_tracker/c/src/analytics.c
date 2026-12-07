#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void print_stats(const State *state) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    int quantities[MAX_CARDS];
    char folder_names[MAX_CARDS][FOLDER_LEN];
    int folder_totals[MAX_CARDS];
    int folder_count = 0;
    char tag_names[MAX_CARDS * MAX_TAGS][TAG_LEN];
    int tag_count = 0;
    stats.cards = state->card_count;
    for (int index = 0; index < state->card_count; index += 1) {
        const Card *card = &state->cards[index];
        stats.qty += card->qty;
        stats.value += card_value(card);
        if (card->qty >= 2) {
            stats.available += 1;
        }
        quantities[index] = card->qty;
        for (int cond = 0; cond < 6; cond += 1) {
            if (strcmp(card->cond, condition_name(cond)) == 0) {
                stats.cond_counts[cond] += 1;
                break;
            }
        }
        int found_folder = -1;
        for (int pos = 0; pos < folder_count; pos += 1) {
            if (strcmp(folder_names[pos], card->folder) == 0) {
                found_folder = pos;
                break;
            }
        }
        if (found_folder < 0) {
            copy_string(folder_names[folder_count], FOLDER_LEN, card->folder);
            folder_totals[folder_count] = card->qty;
            folder_count += 1;
        } else {
            folder_totals[found_folder] += card->qty;
        }
        for (int tag = 0; tag < card->tag_count; tag += 1) {
            int found_tag = 0;
            for (int pos = 0; pos < tag_count; pos += 1) {
                if (strcmp(tag_names[pos], card->tags[tag]) == 0) {
                    found_tag = 1;
                    break;
                }
            }
            if (!found_tag) {
                copy_string(tag_names[tag_count], TAG_LEN, card->tags[tag]);
                tag_count += 1;
            }
        }
    }
    if (stats.cards > 0) {
        stats.avg_value = stats.value / stats.cards;
        qsort(quantities, (size_t)stats.cards, sizeof(int), compare_ints);
        if (stats.cards % 2 == 1) {
            stats.median_qty = quantities[stats.cards / 2];
        } else {
            stats.median_qty = (quantities[stats.cards / 2 - 1] +
                                quantities[stats.cards / 2]) / 2;
        }
    }
    if (folder_count > 0) {
        copy_string(stats.folder, FOLDER_LEN, folder_names[0]);
        stats.folder_qty = folder_totals[0];
        for (int pos = 1; pos < folder_count; pos += 1) {
            if (folder_totals[pos] > stats.folder_qty ||
                (folder_totals[pos] == stats.folder_qty &&
                 strcmp(folder_names[pos], stats.folder) < 0)) {
                copy_string(stats.folder, FOLDER_LEN, folder_names[pos]);
                stats.folder_qty = folder_totals[pos];
            }
        }
    } else {
        copy_string(stats.folder, FOLDER_LEN, "-");
    }
    stats.tags = tag_count;
    stats.undo = state->history_count;
    printf("STATS cards=%d qty=%lld value=%lld available=%d avg_value=%lld "
           "median_qty=%d top_folder=%s:%d tags=%d undo=%d\n",
           stats.cards, stats.qty, stats.value, stats.available,
           stats.avg_value, stats.median_qty, stats.folder,
           stats.folder_qty, stats.tags, stats.undo);
    printf("COND");
    for (int index = 0; index < 6; index += 1) {
        printf(" %s=%d", condition_name(index), stats.cond_counts[index]);
    }
    printf("\n");
}
