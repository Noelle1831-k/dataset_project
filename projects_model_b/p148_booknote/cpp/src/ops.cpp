#include "common.hpp"

namespace engine {
using namespace std;

namespace {
bool any_field(const map<string, string>& args, initializer_list<string> fields) {
    for (const string& field : fields) {
        if (args.count(field)) return true;
    }
    return false;
}
const initializer_list<string> BOOK_FIELDS{"title", "author", "topic", "pages"};
const initializer_list<string> NOTE_FIELDS{"text", "chapter", "kind", "weight"};
}

OperationEngine::OperationEngine(Registry& registry_ref, Journal& journal_ref)
    : registry(registry_ref), journal(journal_ref) {}

void OperationEngine::reserve() {
    if (journal.full()) throw Status::Range;
}

vector<string> OperationEngine::register_book(const map<string, string>& args) {
    reject_unknown(args, {"id", "title", "author", "pages", "topic"});
    Book book;
    check(dom_book(args, book));
    if (registry.find_book(book.id) != nullptr) throw Status::Exists;
    reserve();
    journal.record("book_add", &book, nullptr);
    registry.add_book(book);
    return {"OK REGISTER id=" + book.id + " pages=" + to_string(book.pages)};
}

vector<string> OperationEngine::add_note(const map<string, string>& args) {
    reject_unknown(args, {"id", "book", "chapter", "text", "kind", "weight"});
    string book_text;
    check(lex_require(args, "book", book_text));
    string book_id;
    check(lex_id(book_text, 'B', book_id));
    Book* book = registry.find_book(book_id);
    if (book == nullptr) throw Status::NoBook;
    Note note;
    check(dom_note(args, *book, note));
    if (registry.find_note(note.id) != nullptr) throw Status::Exists;
    reserve();
    journal.record("note_add", nullptr, &note);
    registry.add_note(note);
    return {"OK NOTE id=" + note.id + " book=" + note.book + " chapter=" +
            to_string(note.chapter) + " chars=" + to_string(dom_chars(note)) +
            " weight=" + to_string(note.weight)};
}

vector<string> OperationEngine::update_book(const string& id, const map<string, string>& args) {
    reject_unknown(args, {"id", "title", "author", "topic", "pages"});
    if (any_field(args, NOTE_FIELDS)) throw Status::Arg;
    if (!any_field(args, BOOK_FIELDS)) throw Status::Arg;
    Book* old = registry.find_book(id);
    if (old == nullptr) throw Status::NotFound;
    Book next = *old;
    string value;
    if (has_arg(args, "title")) {
        check(lex_word(args, "title", value));
        next.title = value;
    }
    if (has_arg(args, "author")) {
        check(lex_word(args, "author", value));
        next.author = value;
    }
    if (has_arg(args, "topic")) {
        check(lex_word(args, "topic", value, 32));
        next.topic = value;
    }
    if (has_arg(args, "pages")) {
        check(lex_require(args, "pages", value));
        i64 pages = 0;
        check(lex_int(value, pages));
        check(lex_within(pages, 1, 5000));
        next.pages = pages;
    }
    if (next.pages < registry.max_chapter(id)) throw Status::Range;
    reserve();
    journal.record("book_update", old, nullptr);
    registry.replace_book(next);
    return {"OK UPDATE id=" + id + " kind=book"};
}

vector<string> OperationEngine::update_note(const string& id, const map<string, string>& args) {
    reject_unknown(args, {"id", "text", "chapter", "kind", "weight"});
    if (any_field(args, BOOK_FIELDS)) throw Status::Arg;
    if (!any_field(args, NOTE_FIELDS)) throw Status::Arg;
    Note* old = registry.find_note(id);
    if (old == nullptr) throw Status::NotFound;
    Book* book = registry.find_book(old->book);
    if (book == nullptr) throw Status::NoBook;
    Note next = *old;
    string value;
    if (has_arg(args, "text")) {
        check(lex_word(args, "text", value, 120));
        next.text = value;
    }
    if (has_arg(args, "chapter")) {
        check(lex_require(args, "chapter", value));
        i64 chapter = 0;
        check(lex_int(value, chapter));
        check(lex_within(chapter, 1, book->pages));
        next.chapter = chapter;
    }
    if (has_arg(args, "kind")) {
        check(lex_word(args, "kind", value));
        next.kind = ascii_lower(value);
        if (next.kind != "note" && next.kind != "highlight") throw Status::Arg;
    }
    if (has_arg(args, "weight")) {
        check(lex_require(args, "weight", value));
        i64 weight = 0;
        check(lex_int(value, weight));
        check(lex_within(weight, 1, 5));
        next.weight = weight;
    }
    reserve();
    journal.record("note_update", nullptr, old);
    registry.replace_note(next);
    return {"OK UPDATE id=" + id + " kind=note"};
}

vector<string> OperationEngine::update(const map<string, string>& args) {
    string raw_id;
    check(lex_require(args, "id", raw_id));
    if (raw_id[0] == 'B') {
        string id;
        check(lex_id(raw_id, 'B', id));
        return update_book(id, args);
    }
    if (raw_id[0] == 'N') {
        string id;
        check(lex_id(raw_id, 'N', id));
        return update_note(id, args);
    }
    throw Status::Arg;
}

vector<string> OperationEngine::remove_book(const string& id) {
    Book* book = registry.find_book(id);
    if (book == nullptr) throw Status::NotFound;
    if (!registry.notes_for(id).empty()) throw Status::HasNotes;
    reserve();
    journal.record("book_remove", book, nullptr);
    registry.drop_book(id);
    return {"OK REMOVE id=" + id + " kind=book"};
}

vector<string> OperationEngine::remove_note(const string& id) {
    Note* note = registry.find_note(id);
    if (note == nullptr) throw Status::NotFound;
    reserve();
    journal.record("note_remove", nullptr, note);
    registry.drop_note(id);
    return {"OK REMOVE id=" + id + " kind=note"};
}

vector<string> OperationEngine::remove(const map<string, string>& args) {
    reject_unknown(args, {"id"});
    string raw_id;
    check(lex_require(args, "id", raw_id));
    if (raw_id[0] == 'B') {
        string id;
        check(lex_id(raw_id, 'B', id));
        return remove_book(id);
    }
    if (raw_id[0] == 'N') {
        string id;
        check(lex_id(raw_id, 'N', id));
        return remove_note(id);
    }
    throw Status::Arg;
}

vector<string> OperationEngine::rollback(const map<string, string>& args) {
    reject_unknown(args, {"steps"});
    string steps_text = "1";
    if (has_arg(args, "steps")) check(lex_require(args, "steps", steps_text));
    i64 steps = 0;
    check(lex_int(steps_text, steps));
    check(lex_within(steps, 1, 100));
    i64 depth = journal.depth();
    if (depth == 0) throw Status::EmptyJournal;
    if (steps > depth) throw Status::Range;
    journal.replay(registry, steps);
    Counts counts = registry.counts();
    return {"OK ROLLBACK steps=" + to_string(steps) + " depth=" + to_string(journal.depth()) +
            " books=" + to_string(counts.books) + " notes=" + to_string(counts.notes)};
}
}
