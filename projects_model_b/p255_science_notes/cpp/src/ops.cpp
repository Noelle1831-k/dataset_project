#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> OperationEngine::create(const Args& args) {
    allow_keys(args, {"book", "subject", "title"});
    Book book = make_book(require_arg(args, "book"), require_arg(args, "subject"),
                          require_arg(args, "title"));
    if (repo.find_book(book.book) != nullptr) throw Fault{Status::Duplicate};
    journal.record(repo);
    repo.add_book(book);
    ++rev;
    return {"OK BOOK book=" + book.book + " subject=" + book.subject +
            " title=" + book.title + " rev=" + to_string(rev)};
}

vector<string> OperationEngine::note(const Args& args) {
    allow_keys(args, {"nid", "book", "kind", "words", "tags", "bookmark", "highlight"});
    const string nid = token_arg(args, "nid", nullopt);
    const string book_id = token_arg(args, "book", nullopt);
    if (repo.find_book(book_id) == nullptr) throw Fault{Status::NotFound};
    if (repo.find_note(nid) != nullptr) throw Fault{Status::Duplicate};
    const string kind = require_arg(args, "kind");
    if (find(kinds().begin(), kinds().end(), kind) == kinds().end()) {
        throw Fault{Status::BadArg};
    }
    const i64 words = int_arg(args, "words", nullopt, 0, MAX_WORDS);
    const vector<string> tags = parse_tags(args.count("tags") ? args.at("tags") : "-");
    const int bookmark = static_cast<int>(int_arg(args, "bookmark", 0, 0, 1));
    const int highlight = static_cast<int>(int_arg(args, "highlight", 0, 0, 1));
    Note item = make_note(nid, book_id, kind, words, tags, bookmark, highlight);
    journal.record(repo);
    repo.add_note(item);
    ++rev;
    return {"OK NOTE nid=" + item.nid + " book=" + item.book + " kind=" + item.kind +
            " words=" + to_string(item.words) + " rev=" + to_string(rev)};
}

vector<string> OperationEngine::update(const Args& args) {
    allow_keys(args, {"nid", "words", "tags", "bookmark", "highlight"});
    const string nid = token_arg(args, "nid", nullopt);
    Note* old = repo.find_note(nid);
    if (old == nullptr) throw Fault{Status::NotFound};
    if (!args.count("words") && !args.count("tags") && !args.count("bookmark") &&
        !args.count("highlight")) {
        throw Fault{Status::BadArg};
    }
    const i64 words = int_arg(args, "words", old->words, 0, MAX_WORDS);
    const vector<string> tags = args.count("tags") ? parse_tags(args.at("tags")) : old->tags;
    const int bookmark = static_cast<int>(int_arg(args, "bookmark", old->bookmark, 0, 1));
    const int highlight = static_cast<int>(int_arg(args, "highlight", old->highlight, 0, 1));
    Note item = make_note(nid, old->book, old->kind, words, tags, bookmark, highlight);
    journal.record(repo);
    repo.add_note(item);
    ++rev;
    return {"OK UPDATE nid=" + item.nid + " words=" + to_string(item.words) +
            " bookmark=" + to_string(item.bookmark) + " highlight=" + to_string(item.highlight) +
            " rev=" + to_string(rev)};
}

vector<string> OperationEngine::remove(const Args& args) {
    allow_keys(args, {"nid"});
    const string nid = token_arg(args, "nid", nullopt);
    if (repo.find_note(nid) == nullptr) throw Fault{Status::NotFound};
    journal.record(repo);
    repo.remove_note(nid);
    ++rev;
    return {"OK REMOVE nid=" + nid + " rev=" + to_string(rev)};
}

vector<string> OperationEngine::rollback(const Args& args) {
    allow_keys(args, {"steps"});
    const i64 steps = int_arg(args, "steps", nullopt, 0, 100000);
    const size_t reverted = journal.rollback(repo, static_cast<size_t>(steps));
    ++rev;
    return {"OK ROLLBACK reverted=" + to_string(reverted) + " rev=" + to_string(rev)};
}
