#include "common.hpp"
using namespace std;
using namespace engine;

static i64 scaled_average(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total * 100 / static_cast<i64>(values.size());
}

static i64 scaled_median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle] * 100;
    return (values[middle - 1] + values[middle]) * 100 / 2;
}

static i64 nearest_rank(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    i64 rank = (percent * count + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > count) rank = count;
    return values[static_cast<size_t>(rank - 1)] * 100;
}

vector<string> engine::met_report(const Registry &registry, const Counters &counters) {
    vector<Book> books = registry.all();
    vector<i64> ratings;
    for (const Book &book : books) ratings.push_back(book.rating);
    map<string, i64> shelves = registry.shelf_counts();
    vector<string> lines;
    lines.push_back("REPORT");
    lines.push_back("books=" + to_string(books.size()));
    lines.push_back("shelves=" + to_string(shelves.size()));
    lines.push_back("mutations=" + to_string(counters.mutations));
    lines.push_back("history=" + to_string(counters.history));
    lines.push_back("rated=" + to_string(ratings.size()));
    lines.push_back("avg_rating_x100=" + to_string(scaled_average(ratings)));
    lines.push_back("median_rating_x100=" + to_string(scaled_median(ratings)));
    lines.push_back("p90_rating_x100=" + to_string(nearest_rank(ratings, 90)));
    i64 low = 0;
    for (i64 rating : ratings) {
        if (rating < 3) ++low;
    }
    lines.push_back("low_rated=" + to_string(low));
    for (const pair<const string, i64> &entry : shelves) {
        vector<i64> shelf_ratings;
        for (const Book &book : books) {
            if (book.shelf == entry.first) shelf_ratings.push_back(book.rating);
        }
        lines.push_back("SHELF name=" + entry.first + " count=" + to_string(entry.second) +
                        " avg_rating_x100=" + to_string(scaled_average(shelf_ratings)));
    }
    return lines;
}
