#include "common.h"

ReportStats met_compute(const Summary *records, int count)
{
    ReportStats stats;
    memset(&stats, 0, sizeof(stats));
    if (count <= 0) {
        return stats;
    }
    int64_t pages = 0;
    int64_t minutes = 0;
    int64_t total = 0;
    int64_t ratings[QS_REG_CAP];
    for (int i = 0; i < count; i++) {
        pages += records[i].pages;
        minutes += records[i].minutes;
        total += records[i].rating;
        ratings[i] = records[i].rating;
    }
    for (int i = 1; i < count; i++) {
        int64_t key = ratings[i];
        int j = i - 1;
        while (j >= 0 && ratings[j] > key) {
            ratings[j + 1] = ratings[j];
            j--;
        }
        ratings[j + 1] = key;
    }
    int middle = count / 2;
    int64_t median = ratings[middle];
    if (count % 2 == 0) {
        median = (ratings[middle - 1] + ratings[middle]) / 2;
    }
    stats.count = count;
    stats.pages = pages;
    stats.minutes = minutes;
    stats.mean_rating = total / count;
    stats.median_rating = median;
    stats.min_rating = ratings[0];
    stats.max_rating = ratings[count - 1];
    return stats;
}

void met_row_text(const Summary *record, char *out, size_t cap)
{
    snprintf(out, cap,
             "ROW id=%s title=%s category=%s pages=%" PRId64
             " rating=%" PRId64 " minutes=%" PRId64,
             record->sid, record->title, record->category,
             record->pages, record->rating, record->minutes);
}

void met_rank_text(int position, const Summary *record, char *out, size_t cap)
{
    snprintf(out, cap, "RANK %d id=%s rating=%" PRId64,
             position, record->sid, record->rating);
}

void met_report_text(const ReportStats *stats, char *out, size_t cap)
{
    snprintf(out, cap,
             "REPORT count=%" PRId64 " pages=%" PRId64
             " minutes=%" PRId64 " mean_rating=%" PRId64
             " median_rating=%" PRId64 " min_rating=%" PRId64
             " max_rating=%" PRId64,
             stats->count, stats->pages, stats->minutes,
             stats->mean_rating, stats->median_rating,
             stats->min_rating, stats->max_rating);
}
