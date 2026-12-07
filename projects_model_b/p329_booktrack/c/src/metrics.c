#include "common.h"

static int met_compare_i64(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b;
}

void met_user_stats(Registry *registry, const char *user, UserStats *stats)
{
    Profile *profile;
    int64_t ordered[MAX_ENTRIES];
    int count = 0;
    int i;
    memset(stats, 0, sizeof(*stats));
    profile = reg_find_profile(registry, user);
    if (profile == NULL) {
        return;
    }
    for (i = 0; i < MAX_ENTRIES; ++i) {
        Entry *entry = &registry->entries[i];
        if (!entry->used || strcmp(entry->user, user) != 0) {
            continue;
        }
        stats->pages += entry->pages;
        stats->total += entry->total;
        ordered[count++] = entry->pages;
        if (entry->status == 2) {
            stats->read += 1;
        } else if (entry->status == 1) {
            stats->reading += 1;
        } else {
            stats->want += 1;
        }
    }
    stats->books = count;
    stats->pct = stats->total > 0 ? (stats->pages * 100) / stats->total : 0;
    stats->goal_pct = (stats->pages * 100) / profile->goal;
    stats->mean = stats->books > 0 ? stats->pages / stats->books : 0;
    if (count > 0) {
        int middle;
        qsort(ordered, (size_t)count, sizeof(int64_t), met_compare_i64);
        middle = count / 2;
        if (count % 2 == 1) {
            stats->median = ordered[middle];
        } else {
            stats->median = (ordered[middle - 1] + ordered[middle]) / 2;
        }
    }
    stats->score = stats->pages * 100 + stats->read * 20 + stats->goal_pct;
}

void met_render_user(char *out, size_t cap, const char *user,
                     const UserStats *stats)
{
    snprintf(out, cap,
             "OK REPORT user=%s books=%" PRId64 " read=%" PRId64
             " reading=%" PRId64 " want=%" PRId64 " pages=%" PRId64
             " total=%" PRId64 " pct=%" PRId64 " goal_pct=%" PRId64
             " mean=%" PRId64 " median=%" PRId64 " score=%" PRId64,
             user, stats->books, stats->read, stats->reading, stats->want,
             stats->pages, stats->total, stats->pct, stats->goal_pct,
             stats->mean, stats->median, stats->score);
}

void met_render_row(char *out, size_t cap, const Entry *entry)
{
    snprintf(out, cap,
             "ROW book=%s title=%s state=%s progress=%" PRId64 "/%" PRId64
             " pct=%" PRId64, entry->book, entry->title,
             dom_status_name(entry->status), entry->pages, entry->total,
             dom_entry_pct(entry));
}

void met_render_rank(char *out, size_t cap, int64_t rank, const RankRow *row)
{
    snprintf(out, cap,
             "RANK rank=%" PRId64 " user=%s books=%" PRId64 " pages=%" PRId64
             " read=%" PRId64 " score=%" PRId64, rank, row->profile->user,
             row->stats.books, row->stats.pages, row->stats.read,
             row->stats.score);
}
