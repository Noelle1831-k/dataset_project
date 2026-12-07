#include "common.hpp"

namespace engine {
using namespace std;

Status dom_book(const map<string, string>& args, Book& out) {
    string id;
    string title;
    string author;
    string topic;
    string pages_text;
    check(lex_require(args, "id", id));
    check(lex_id(id, 'B', out.id));
    check(lex_word(args, "title", title));
    check(lex_word(args, "author", author));
    check(lex_word_default(args, "topic", "general", topic, 32));
    check(lex_require(args, "pages", pages_text));
    i64 pages = 0;
    check(lex_int(pages_text, pages));
    check(lex_within(pages, 1, 5000));
    out.title = title;
    out.author = author;
    out.topic = topic;
    out.pages = pages;
    return Status::Ok;
}

Status dom_note(const map<string, string>& args, const Book& book, Note& out) {
    string id;
    string chapter_text;
    string text;
    string kind;
    string weight_text;
    check(lex_require(args, "id", id));
    check(lex_id(id, 'N', out.id));
    check(lex_require(args, "chapter", chapter_text));
    i64 chapter = 0;
    check(lex_int(chapter_text, chapter));
    check(lex_within(chapter, 1, book.pages));
    check(lex_word(args, "text", text, 120));
    check(lex_word_default(args, "kind", "note", kind));
    kind = ascii_lower(kind);
    if (kind != "note" && kind != "highlight") throw Status::Arg;
    check(lex_word_default(args, "weight", "3", weight_text));
    i64 weight = 0;
    check(lex_int(weight_text, weight));
    check(lex_within(weight, 1, 5));
    out.book = book.id;
    out.chapter = chapter;
    out.kind = kind;
    out.text = text;
    out.weight = weight;
    return Status::Ok;
}

i64 dom_chars(const Note& note) {
    return static_cast<i64>(note.text.size());
}
}
