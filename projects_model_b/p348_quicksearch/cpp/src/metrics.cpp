#include "common.hpp"

using namespace std;

namespace engine {

namespace {
i64 lower_median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

i64 percentile(vector<i64> values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    i64 rank = (percent * static_cast<i64>(values.size()) + 99) / 100;
    return values[static_cast<size_t>(max<i64>(0, rank - 1))];
}
}  // namespace

Stats met_evaluate(const vector<Book> &books) {
    Stats stats;
    stats.count = static_cast<i64>(books.size());
    if (books.empty()) {
        return stats;
    }
    i64 total = 0;
    i64 maximum = books.front().rating;
    i64 minimum = books.front().rating;
    vector<i64> years;
    vector<i64> words;
    for (const Book &book : books) {
        total += book.rating;
        maximum = max(maximum, book.rating);
        minimum = min(minimum, book.rating);
        years.push_back(book.year);
        words.push_back(book.words);
    }
    stats.mean_rating = total / stats.count;
    stats.median_year = lower_median(years);
    stats.p90_words = percentile(words, 90);
    stats.spread = maximum - minimum;
    return stats;
}

string met_render_book(const Book &book, i64 score) {
    return "RESULT " + to_string(book.id) + " " + to_string(score) + " " +
           book.title + " " + book.author + " " + to_string(book.year) + " " +
           book.genre + " " + to_string(book.words) + " " +
           to_string(book.rating);
}

string met_render_stats(const Stats &stats) {
    return "STATS count=" + to_string(stats.count) + " mean_rating=" +
           to_string(stats.mean_rating) + " median_year=" +
           to_string(stats.median_year) + " p90_words=" +
           to_string(stats.p90_words) + " spread=" + to_string(stats.spread);
}

string met_render_header(const string &kind, i64 count) {
    return kind + " " + to_string(count);
}
}  // namespace engine
