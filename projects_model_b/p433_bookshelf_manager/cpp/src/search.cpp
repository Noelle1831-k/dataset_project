#include "common.hpp"
using namespace std;
using namespace engine;

static LineResult fail(const string &error) {
    LineResult result;
    result.error = error;
    return result;
}

static bool permits(const vector<string> &allowed, const string &key) {
    return find(allowed.begin(), allowed.end(), key) != allowed.end();
}

string engine::srch_format_book(const Book &book) {
    return "BOOK id=" + book.id + " title=" + book.title + " author=" + book.author +
           " year=" + to_string(book.year) + " shelf=" + book.shelf +
           " rating=" + to_string(book.rating) + " note=" + book.note;
}

LineResult engine::srch_filter(const vector<Book> &books,
                               const map<string, string> &fields) {
    const vector<string> allowed = {"shelf", "rating_min", "year_min", "year_max",
                                    "sort", "order", "limit"};
    for (const pair<const string, string> &entry : fields) {
        if (!permits(allowed, entry.first)) return fail("ERR ARG");
    }
    map<string, string>::const_iterator shelf_it = fields.find("shelf");
    string shelf = shelf_it == fields.end() ? "" : shelf_it->second;
    if (shelf_it != fields.end() && !lex_valid_word(shelf, MAX_SHELF)) return fail("ERR ARG");
    NumResult rating = lex_parse_int(fields.count("rating_min") ? fields.at("rating_min") : "0",
                                     MIN_RATING, MAX_RATING);
    if (!rating.ok) return fail(rating.error);
    NumResult low = lex_parse_int(fields.count("year_min") ? fields.at("year_min") : "1000",
                                  MIN_YEAR, MAX_YEAR);
    if (!low.ok) return fail(low.error);
    NumResult high = lex_parse_int(fields.count("year_max") ? fields.at("year_max") : "2100",
                                   MIN_YEAR, MAX_YEAR);
    if (!high.ok) return fail(high.error);
    if (low.value > high.value) return fail("ERR RANGE");
    string sort_key = fields.count("sort") ? fields.at("sort") : "id";
    const vector<string> sort_names = {"rating", "year", "title", "id"};
    if (!permits(sort_names, sort_key)) return fail("ERR ARG");
    string order = fields.count("order") ? fields.at("order") : "asc";
    if (order != "asc" && order != "desc") return fail("ERR ARG");
    NumResult limit = lex_parse_int(fields.count("limit") ? fields.at("limit") : "100", 1, 100);
    if (!limit.ok) return fail(limit.error);

    vector<Book> selected;
    for (const Book &book : books) {
        bool shelf_ok = shelf_it == fields.end() || book.shelf == shelf;
        if (shelf_ok && book.rating >= rating.value && book.year >= low.value &&
            book.year <= high.value) {
            selected.push_back(book);
        }
    }
    stable_sort(selected.begin(), selected.end(), [](const Book &left, const Book &right) {
        return left.id < right.id;
    });
    bool descending = order == "desc";
    if (sort_key == "rating") {
        stable_sort(selected.begin(), selected.end(), [descending](const Book &left, const Book &right) {
            if (left.rating != right.rating) return descending ? left.rating > right.rating
                                                               : left.rating < right.rating;
            return false;
        });
    } else if (sort_key == "year") {
        stable_sort(selected.begin(), selected.end(), [descending](const Book &left, const Book &right) {
            if (left.year != right.year) return descending ? left.year > right.year
                                                           : left.year < right.year;
            return false;
        });
    } else if (sort_key == "title") {
        stable_sort(selected.begin(), selected.end(), [descending](const Book &left, const Book &right) {
            if (left.title != right.title) return descending ? left.title > right.title
                                                             : left.title < right.title;
            return false;
        });
    } else if (descending) {
        stable_sort(selected.begin(), selected.end(), [](const Book &left, const Book &right) {
            return left.id > right.id;
        });
    }
    if (static_cast<i64>(selected.size()) > limit.value) {
        selected.resize(static_cast<size_t>(limit.value));
    }
    LineResult result;
    result.ok = true;
    for (const Book &book : selected) result.lines.push_back(srch_format_book(book));
    return result;
}

LineResult engine::srch_leaderboard(const vector<Book> &books,
                                    const map<string, string> &fields) {
    const vector<string> allowed = {"k", "shelf"};
    for (const pair<const string, string> &entry : fields) {
        if (!permits(allowed, entry.first)) return fail("ERR ARG");
    }
    NumResult k = lex_parse_int(fields.count("k") ? fields.at("k") : "10", 1, 50);
    if (!k.ok) return fail(k.error);
    map<string, string>::const_iterator shelf_it = fields.find("shelf");
    if (shelf_it != fields.end() && !lex_valid_word(shelf_it->second, MAX_SHELF)) {
        return fail("ERR ARG");
    }
    vector<Book> pool;
    for (const Book &book : books) {
        if (shelf_it == fields.end() || book.shelf == shelf_it->second) pool.push_back(book);
    }
    stable_sort(pool.begin(), pool.end(), [](const Book &left, const Book &right) {
        if (left.rating != right.rating) return left.rating > right.rating;
        if (left.year != right.year) return left.year > right.year;
        return left.id < right.id;
    });
    LineResult result;
    result.ok = true;
    i64 shown = min<i64>(k.value, static_cast<i64>(pool.size()));
    for (i64 index = 0; index < shown; ++index) {
        const Book &book = pool[static_cast<size_t>(index)];
        result.lines.push_back("RANK " + to_string(index + 1) + " id=" + book.id +
                               " rating=" + to_string(book.rating) + " year=" +
                               to_string(book.year) + " shelf=" + book.shelf +
                               " title=" + book.title);
    }
    return result;
}
