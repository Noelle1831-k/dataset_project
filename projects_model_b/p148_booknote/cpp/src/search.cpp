#include "common.hpp"

namespace engine {
namespace srch {
using namespace std;

vector<string> search_notes(const Registry& registry, const map<string, string>& args) {
    reject_unknown(args, {"book", "chapter_min", "chapter_max", "kind", "q", "sort", "order", "limit"});
    string kind;
    if (has_arg(args, "kind")) {
        check(lex_word(args, "kind", kind));
        kind = ascii_lower(kind);
    }
    if (!kind.empty() && kind != "note" && kind != "highlight") throw Status::Arg;
    string sort = "id";
    if (has_arg(args, "sort")) {
        check(lex_word(args, "sort", sort));
        sort = ascii_lower(sort);
    }
    if (sort != "id" && sort != "chapter" && sort != "chars" && sort != "weight") throw Status::Arg;
    string order = "asc";
    if (has_arg(args, "order")) {
        check(lex_word(args, "order", order));
        order = ascii_lower(order);
    }
    if (order != "asc" && order != "desc") throw Status::Arg;
    string text = "100";
    if (has_arg(args, "limit")) check(lex_require(args, "limit", text));
    i64 limit = 0;
    check(lex_int(text, limit));
    check(lex_within(limit, 1, 100));
    i64 low = 0;
    i64 high = 5000;
    if (has_arg(args, "chapter_min")) {
        check(lex_require(args, "chapter_min", text));
        check(lex_int(text, low));
    }
    if (has_arg(args, "chapter_max")) {
        check(lex_require(args, "chapter_max", text));
        check(lex_int(text, high));
    }
    if (low < 0 || high < 0 || low > high) throw Status::Range;
    string query;
    if (has_arg(args, "q")) check(lex_word(args, "q", query, 64));
    query = ascii_lower(query);
    string book_filter;
    if (has_arg(args, "book")) {
        check(lex_id(args.at("book"), 'B', book_filter));
        const Book* found = nullptr;
        for (const Book& book : registry.books) {
            if (book.id == book_filter) found = &book;
        }
        if (found == nullptr) throw Status::NotFound;
    }
    vector<Note> matches;
    for (const Note& note : registry.notes) {
        if (!book_filter.empty() && note.book != book_filter) continue;
        if (!kind.empty() && note.kind != kind) continue;
        if (low != 0 && note.chapter < low) continue;
        if (note.chapter > high) continue;
        if (!query.empty() && ascii_lower(note.text).find(query) == string::npos) continue;
        matches.push_back(note);
    }
    bool descending = order == "desc";
    std::sort(matches.begin(), matches.end(), [&](const Note& left, const Note& right) {
        i64 comparison = 0;
        if (sort == "id") comparison = left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
        else if (sort == "chapter") comparison = left.chapter < right.chapter ? -1 : (left.chapter > right.chapter ? 1 : 0);
        else if (sort == "chars") comparison = left.text.size() < right.text.size() ? -1 : (left.text.size() > right.text.size() ? 1 : 0);
        else comparison = left.weight < right.weight ? -1 : (left.weight > right.weight ? 1 : 0);
        if (descending) comparison = -comparison;
        if (comparison != 0) return comparison < 0;
        return left.id < right.id;
    });
    size_t shown = min(matches.size(), static_cast<size_t>(limit));
    vector<string> lines;
    lines.push_back("SEARCH count=" + to_string(matches.size()) + " shown=" + to_string(shown));
    for (size_t i = 0; i < shown; ++i) {
        const Note& note = matches[i];
        lines.push_back("SNOTE id=" + note.id + " book=" + note.book + " chapter=" +
                        to_string(note.chapter) + " kind=" + note.kind + " chars=" +
                        to_string(dom_chars(note)) + " weight=" + to_string(note.weight));
    }
    return lines;
}
}
}
