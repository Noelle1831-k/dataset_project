#include "app.hpp"

using namespace std;

string format_book(const Book& book) {
    return "BOOK " + book.id + "|" + book.title + "|" + book.author + "|" +
           to_string(book.year) + "|" + to_string(book.rating) + "|" +
           to_string(book.pages) + "|" + tag_str(book) + "|" +
           to_string(score_book(book));
}

int median_pages(vector<int> pages) {
    if (pages.empty()) {
        return 0;
    }
    sort(pages.begin(), pages.end());
    int size = static_cast<int>(pages.size());
    int middle = size / 2;
    if (size % 2 == 1) {
        return pages[static_cast<size_t>(middle)];
    }
    return (pages[static_cast<size_t>(middle - 1)] + pages[static_cast<size_t>(middle)]) / 2;
}

string top_tag(const vector<Book>& books) {
    map<string, int> counts;
    for (size_t index = 0; index < books.size(); index += 1) {
        for (size_t tagIndex = 0; tagIndex < books[index].tags.size(); tagIndex += 1) {
            string tag = books[index].tags[tagIndex];
            counts[tag] += 1;
        }
    }
    string best = "-";
    int bestCount = 0;
    map<string, int>::iterator walk = counts.begin();
    while (walk != counts.end()) {
        if (walk->second > bestCount) {
            bestCount = walk->second;
            best = walk->first;
        }
        ++walk;
    }
    return best;
}

Stats compute_stats(const vector<Book>& books) {
    Stats stats;
    stats.count = static_cast<int>(books.size());
    stats.total_pages = 0;
    stats.avg_rating = 0;
    stats.median_pages = 0;
    stats.min_year = 0;
    stats.max_year = 0;
    stats.top_tag = "-";
    if (books.empty()) {
        return stats;
    }
    vector<int> pages;
    int ratingSum = 0;
    int minYear = books[0].year;
    int maxYear = books[0].year;
    for (size_t index = 0; index < books.size(); index += 1) {
        const Book& book = books[index];
        stats.total_pages += book.pages;
        ratingSum += book.rating;
        pages.push_back(book.pages);
        if (book.year < minYear) {
            minYear = book.year;
        }
        if (book.year > maxYear) {
            maxYear = book.year;
        }
    }
    stats.avg_rating = ratingSum / static_cast<int>(books.size());
    stats.median_pages = median_pages(pages);
    stats.min_year = minYear;
    stats.max_year = maxYear;
    stats.top_tag = top_tag(books);
    return stats;
}

string format_stats(const Stats& stats) {
    return "STATS " + to_string(stats.count) + "|" + to_string(stats.total_pages) + "|" +
           to_string(stats.avg_rating) + "|" + to_string(stats.median_pages) + "|" +
           to_string(stats.min_year) + "|" + to_string(stats.max_year) + "|" +
           stats.top_tag;
}
