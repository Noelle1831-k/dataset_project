#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::dom_has(const map<string, string> &fields, const string &key) {
    return fields.find(key) != fields.end();
}

static BookResult fail(const string &error) {
    BookResult result;
    result.error = error;
    return result;
}

static bool check_text(const map<string, string> &fields, const string &key,
                       size_t limit, string &out) {
    map<string, string>::const_iterator found = fields.find(key);
    if (found == fields.end() || !lex_valid_word(found->second, limit)) {
        return false;
    }
    out = found->second;
    return true;
}

BookResult engine::dom_build_book(const map<string, string> &fields) {
    const vector<string> required = {"id", "title", "author", "year", "shelf", "rating"};
    for (const string &key : required) {
        if (!dom_has(fields, key)) {
            return fail("ERR ARG");
        }
    }
    for (const pair<const string, string> &entry : fields) {
        if (find(required.begin(), required.end(), entry.first) == required.end() &&
            entry.first != "note") {
            return fail("ERR ARG");
        }
    }
    Book book;
    if (!check_text(fields, "id", MAX_ID, book.id)) return fail("ERR ARG");
    if (!check_text(fields, "title", MAX_TEXT, book.title)) return fail("ERR ARG");
    if (!check_text(fields, "author", MAX_TEXT, book.author)) return fail("ERR ARG");
    if (!check_text(fields, "shelf", MAX_SHELF, book.shelf)) return fail("ERR ARG");
    map<string, string>::const_iterator note = fields.find("note");
    book.note = note == fields.end() ? "-" : note->second;
    if (!lex_valid_word(book.note, MAX_NOTE)) return fail("ERR ARG");
    NumResult year = lex_parse_int(fields.at("year"), MIN_YEAR, MAX_YEAR);
    if (!year.ok) return fail(year.error);
    NumResult rating = lex_parse_int(fields.at("rating"), MIN_RATING, MAX_RATING);
    if (!rating.ok) return fail(rating.error);
    book.year = year.value;
    book.rating = rating.value;
    BookResult result;
    result.ok = true;
    result.book = book;
    return result;
}

BookResult engine::dom_build_update(const Book &book,
                                    const map<string, string> &fields) {
    for (const pair<const string, string> &entry : fields) {
        if (entry.first != "id" && entry.first != "rating" &&
            entry.first != "shelf" && entry.first != "note") {
            return fail("ERR ARG");
        }
    }
    if (!dom_has(fields, "rating") && !dom_has(fields, "shelf") && !dom_has(fields, "note")) {
        return fail("ERR ARG");
    }
    Book changed = book;
    if (dom_has(fields, "rating")) {
        NumResult rating = lex_parse_int(fields.at("rating"), MIN_RATING, MAX_RATING);
        if (!rating.ok) return fail(rating.error);
        changed.rating = rating.value;
    }
    if (dom_has(fields, "shelf")) {
        const string &shelf = fields.at("shelf");
        if (!lex_valid_word(shelf, MAX_SHELF)) return fail("ERR ARG");
        changed.shelf = shelf;
    }
    if (dom_has(fields, "note")) {
        const string &note = fields.at("note");
        if (!lex_valid_word(note, MAX_NOTE)) return fail("ERR ARG");
        changed.note = note;
    }
    BookResult result;
    result.ok = true;
    result.book = changed;
    return result;
}
