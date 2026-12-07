#include "common.hpp"

using namespace std;

namespace engine {

namespace {
bool decode_optional(const Pairs &pairs, const string &key, i64 low, i64 high,
                     bool &present, i64 &value, string &error) {
    auto found = pairs.find(key);
    if (found == pairs.end()) {
        return true;
    }
    present = true;
    return lex_decode_int(found->second, low, high, value, error);
}

bool compare_books(const Book &left, const Book &right, const string &field,
                   const string &order) {
    if (field == "title") {
        const string left_value = lex_lower(left.title);
        const string right_value = lex_lower(right.title);
        if (left_value != right_value) {
            if (order == "desc") {
                return left_value > right_value;
            }
            return left_value < right_value;
        }
    } else {
        i64 left_value = 0;
        i64 right_value = 0;
        if (field == "rating") {
            left_value = left.rating;
            right_value = right.rating;
        } else if (field == "year") {
            left_value = left.year;
            right_value = right.year;
        } else if (field == "words") {
            left_value = left.words;
            right_value = right.words;
        } else {
            left_value = left.id;
            right_value = right.id;
        }
        if (left_value != right_value) {
            if (order == "desc") {
                return left_value > right_value;
            }
            return left_value < right_value;
        }
    }
    return left.id < right.id;
}
}  // namespace

bool srch_parse_search(const Pairs &pairs, SearchSpec &spec, string &error) {
    const set<string> allowed = {"query", "limit"};
    for (const auto &entry : pairs) {
        if (allowed.find(entry.first) == allowed.end()) {
            error = "BAD_ARG";
            return false;
        }
    }
    auto query = pairs.find("query");
    if (query == pairs.end() || !lex_valid_text(query->second, 48)) {
        error = "BAD_ARG";
        return false;
    }
    spec.query = lex_lower(query->second);
    string limit_text = "5";
    auto limit = pairs.find("limit");
    if (limit != pairs.end()) {
        limit_text = limit->second;
    }
    if (!lex_decode_int(limit_text, 1, 50, spec.limit, error)) {
        return false;
    }
    return true;
}

vector<RankedBook> srch_search(const vector<Book> &books, const string &query,
                               i64 limit) {
    vector<RankedBook> hits;
    for (const Book &book : books) {
        const string title = lex_lower(book.title);
        const string author = lex_lower(book.author);
        const string genre = lex_lower(book.genre);
        i64 score = 0;
        if (title.find(query) != string::npos) {
            score += 1000;
        }
        if (author.find(query) != string::npos) {
            score += 500;
        }
        if (genre.find(query) != string::npos) {
            score += 300;
        }
        if (query == title) {
            score += 200;
        }
        if (score > 0) {
            hits.push_back(RankedBook{book, score});
        }
    }
    sort(hits.begin(), hits.end(), [](const RankedBook &left, const RankedBook &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.book.rating != right.book.rating) {
            return left.book.rating > right.book.rating;
        }
        return left.book.id < right.book.id;
    });
    if (static_cast<size_t>(limit) < hits.size()) {
        hits.resize(static_cast<size_t>(limit));
    }
    return hits;
}

bool srch_parse_filter(const Pairs &pairs, FilterSpec &spec, string &error) {
    const set<string> allowed = {"genre", "year_min", "year_max", "min_words",
                                 "max_words", "min_rating", "sort", "order", "limit"};
    for (const auto &entry : pairs) {
        if (allowed.find(entry.first) == allowed.end()) {
            error = "BAD_ARG";
            return false;
        }
    }
    auto genre = pairs.find("genre");
    if (genre != pairs.end()) {
        if (!lex_valid_text(genre->second, 20)) {
            error = "BAD_ARG";
            return false;
        }
        spec.has_genre = true;
        spec.genre = lex_lower(genre->second);
    }
    if (!decode_optional(pairs, "year_min", 0, 9999, spec.has_year_min,
                         spec.year_min, error) ||
        !decode_optional(pairs, "year_max", 0, 9999, spec.has_year_max,
                         spec.year_max, error) ||
        !decode_optional(pairs, "min_words", 0, 10000000, spec.has_min_words,
                         spec.min_words, error) ||
        !decode_optional(pairs, "max_words", 0, 10000000, spec.has_max_words,
                         spec.max_words, error) ||
        !decode_optional(pairs, "min_rating", 0, 10000, spec.has_min_rating,
                         spec.min_rating, error)) {
        return false;
    }
    auto sort_key = pairs.find("sort");
    if (sort_key != pairs.end()) {
        if (!dom_valid_sort(sort_key->second)) {
            error = "BAD_ARG";
            return false;
        }
        spec.sort = sort_key->second;
    }
    auto order = pairs.find("order");
    if (order != pairs.end()) {
        if (!dom_valid_order(order->second)) {
            error = "BAD_ARG";
            return false;
        }
        spec.order = order->second;
    }
    string limit_text = "20";
    auto limit = pairs.find("limit");
    if (limit != pairs.end()) {
        limit_text = limit->second;
    }
    if (!lex_decode_int(limit_text, 1, 100, spec.limit, error)) {
        return false;
    }
    if (spec.has_year_min && spec.has_year_max && spec.year_min > spec.year_max) {
        error = "RANGE";
        return false;
    }
    if (spec.has_min_words && spec.has_max_words && spec.min_words > spec.max_words) {
        error = "RANGE";
        return false;
    }
    return true;
}

vector<Book> srch_filter(const vector<Book> &books, const FilterSpec &spec) {
    vector<Book> selected;
    for (const Book &book : books) {
        if (spec.has_genre && lex_lower(book.genre) != spec.genre) {
            continue;
        }
        if (spec.has_year_min && book.year < spec.year_min) {
            continue;
        }
        if (spec.has_year_max && book.year > spec.year_max) {
            continue;
        }
        if (spec.has_min_words && book.words < spec.min_words) {
            continue;
        }
        if (spec.has_max_words && book.words > spec.max_words) {
            continue;
        }
        if (spec.has_min_rating && book.rating < spec.min_rating) {
            continue;
        }
        selected.push_back(book);
    }
    sort(selected.begin(), selected.end(), [&spec](const Book &left, const Book &right) {
        return compare_books(left, right, spec.sort, spec.order);
    });
    if (static_cast<size_t>(spec.limit) < selected.size()) {
        selected.resize(static_cast<size_t>(spec.limit));
    }
    return selected;
}
}  // namespace engine
