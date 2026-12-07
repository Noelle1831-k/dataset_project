#include "common.hpp"

using namespace std;

namespace engine {

namespace {
const vector<string> FIELDS = {"id", "title", "author", "year",
                               "genre", "words", "rating"};
const set<string> MUTABLE = {"title", "author", "year", "genre",
                             "words", "rating"};

bool is_text_field(const string &field) {
    return field == "title" || field == "author" || field == "genre";
}

bool decode_field(const string &field, const string &value, Book &book,
                  string &error) {
    i64 low = 0;
    i64 high = 0;
    if (field == "id") {
        low = 1;
        high = 1000000;
    } else if (field == "year") {
        high = 9999;
    } else if (field == "words") {
        high = 10000000;
    } else {
        high = 10000;
    }
    i64 number = 0;
    if (!lex_decode_int(value, low, high, number, error)) {
        return false;
    }
    if (field == "id") {
        book.id = number;
    } else if (field == "year") {
        book.year = number;
    } else if (field == "words") {
        book.words = number;
    } else {
        book.rating = number;
    }
    return true;
}

size_t text_limit(const string &field) {
    if (field == "title") {
        return 48;
    }
    if (field == "author") {
        return 32;
    }
    return 20;
}
}  // namespace

bool dom_build_book(const Pairs &pairs, Book &book, string &error) {
    if (pairs.size() != FIELDS.size()) {
        error = "BAD_ARG";
        return false;
    }
    for (const string &field : FIELDS) {
        if (pairs.find(field) == pairs.end()) {
            error = "BAD_ARG";
            return false;
        }
    }
    Book built;
    for (const string &field : FIELDS) {
        const string &value = pairs.at(field);
        if (is_text_field(field)) {
            if (!lex_valid_text(value, text_limit(field))) {
                error = "BAD_ARG";
                return false;
            }
            if (field == "title") {
                built.title = value;
            } else if (field == "author") {
                built.author = value;
            } else {
                built.genre = value;
            }
        } else if (!decode_field(field, value, built, error)) {
            return false;
        }
    }
    book = built;
    return true;
}

bool dom_update_book(const Book &book, const Pairs &pairs, Book &result,
                     string &error) {
    if (pairs.find("id") == pairs.end() || pairs.size() < 2) {
        error = "BAD_ARG";
        return false;
    }
    for (const auto &entry : pairs) {
        if (entry.first != "id" && MUTABLE.find(entry.first) == MUTABLE.end()) {
            error = "BAD_ARG";
            return false;
        }
    }
    Book changed = book;
    for (const auto &entry : pairs) {
        if (entry.first == "id") {
            continue;
        }
        if (is_text_field(entry.first)) {
            if (!lex_valid_text(entry.second, text_limit(entry.first))) {
                error = "BAD_ARG";
                return false;
            }
            if (entry.first == "title") {
                changed.title = entry.second;
            } else if (entry.first == "author") {
                changed.author = entry.second;
            } else {
                changed.genre = entry.second;
            }
        } else if (!decode_field(entry.first, entry.second, changed, error)) {
            return false;
        }
    }
    result = changed;
    return true;
}

bool dom_valid_sort(const string &value) {
    const set<string> sorts = {"rating", "year", "words", "title", "id"};
    return sorts.find(value) != sorts.end();
}

bool dom_valid_order(const string &value) {
    return value == "asc" || value == "desc";
}
}  // namespace engine
