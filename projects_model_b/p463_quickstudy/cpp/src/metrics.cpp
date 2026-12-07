#include "common.hpp"

using namespace std;
using namespace engine;

ReportStats engine::computeReport(const vector<Summary> &records) {
    ReportStats stats;
    i64 count = static_cast<i64>(records.size());
    if (count == 0) {
        return stats;
    }
    i64 pages = 0;
    i64 minutes = 0;
    i64 total = 0;
    vector<i64> ratings;
    for (const Summary &record : records) {
        pages += record.pages;
        minutes += record.minutes;
        total += record.rating;
        ratings.push_back(record.rating);
    }
    sort(ratings.begin(), ratings.end());
    i64 middle = count / 2;
    i64 median = ratings[middle];
    if (count % 2 == 0) {
        median = (ratings[middle - 1] + ratings[middle]) / 2;
    }
    stats.count = count;
    stats.pages = pages;
    stats.minutes = minutes;
    stats.mean_rating = total / count;
    stats.median_rating = median;
    stats.min_rating = ratings.front();
    stats.max_rating = ratings.back();
    return stats;
}

string engine::formatRow(const Summary &record) {
    return "ROW id=" + record.sid + " title=" + record.title +
           " category=" + record.category +
           " pages=" + to_string(record.pages) +
           " rating=" + to_string(record.rating) +
           " minutes=" + to_string(record.minutes);
}

string engine::formatRank(size_t position, const Summary &record) {
    return "RANK " + to_string(position) + " id=" + record.sid +
           " rating=" + to_string(record.rating);
}

string engine::formatReport(const ReportStats &stats) {
    return "REPORT count=" + to_string(stats.count) +
           " pages=" + to_string(stats.pages) +
           " minutes=" + to_string(stats.minutes) +
           " mean_rating=" + to_string(stats.mean_rating) +
           " median_rating=" + to_string(stats.median_rating) +
           " min_rating=" + to_string(stats.min_rating) +
           " max_rating=" + to_string(stats.max_rating);
}
