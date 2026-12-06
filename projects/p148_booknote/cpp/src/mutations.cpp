#include "app.hpp"

namespace bn {

std::vector<std::string> handleBook(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0])) {
        return {"ERR BAD_ID"};
    }
    if (!validToken(args[1]) || !validToken(args[2])) {
        return {"ERR BAD_TOKEN"};
    }
    int pages = 0;
    if (!parseUint(args[3], 1, MAX_PAGES, pages)) {
        return {"ERR BAD_NUM"};
    }
    if (!validToken(args[4])) {
        return {"ERR BAD_TOKEN"};
    }
    if (hasBook(store, args[0])) {
        return {"ERR DUP_ID"};
    }
    if (store.books.size() >= static_cast<std::size_t>(MAX_BOOKS)) {
        return {"ERR CAP_FULL"};
    }
    Book book;
    book.bid = args[0];
    book.title = args[1];
    book.author = args[2];
    book.pages = pages;
    book.category = args[4];
    addBook(store, book);
    recordBook(store, book);
    return {"OK BOOK " + book.bid + " " + std::to_string(pages)};
}

std::vector<std::string> handleNote(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0]) || !validId(args[1])) {
        return {"ERR BAD_ID"};
    }
    int chapter = 0;
    if (!parseUint(args[2], 1, MAX_CHAPTER, chapter)) {
        return {"ERR BAD_NUM"};
    }
    if (kindWeight(args[3]) < 0) {
        return {"ERR BAD_KIND"};
    }
    int words = 0;
    if (!parseUint(args[4], 0, MAX_WORDS, words)) {
        return {"ERR BAD_NUM"};
    }
    if (!validToken(args[5])) {
        return {"ERR BAD_TOKEN"};
    }
    if (!hasBook(store, args[1])) {
        return {"ERR NO_BOOK"};
    }
    if (hasNote(store, args[0])) {
        return {"ERR DUP_NOTE"};
    }
    if (store.notes.size() >= static_cast<std::size_t>(MAX_NOTES)) {
        return {"ERR CAP_FULL"};
    }
    Note note;
    note.nid = args[0];
    note.bid = args[1];
    note.chapter = chapter;
    note.kind = args[3];
    note.words = words;
    note.tag = args[5];
    addNote(store, note);
    recordNote(store, note);
    int score = noteScore(chapter, note.kind, words);
    return {"OK NOTE " + note.nid + " " + std::to_string(score)};
}

std::vector<std::string> handleRevise(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0])) {
        return {"ERR BAD_ID"};
    }
    int words = 0;
    if (!parseUint(args[1], 0, MAX_WORDS, words)) {
        return {"ERR BAD_NUM"};
    }
    if (!validToken(args[2])) {
        return {"ERR BAD_TOKEN"};
    }
    int at = noteIndex(store, args[0]);
    if (at < 0) {
        return {"ERR NO_NOTE"};
    }
    Note &note = store.notes[at];
    int oldWords = note.words;
    std::string oldTag = note.tag;
    note.words = words;
    note.tag = args[2];
    recordRevise(store, note, oldWords, oldTag);
    int score = noteScore(note.chapter, note.kind, words);
    return {"OK REVISE " + note.nid + " " + std::to_string(score)};
}

std::vector<std::string> handleDel(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG_COUNT"};
    }
    if (!validId(args[0])) {
        return {"ERR BAD_ID"};
    }
    int at = noteIndex(store, args[0]);
    if (at < 0) {
        return {"ERR NO_NOTE"};
    }
    Note note = store.notes[at];
    recordDel(store, note);
    dropNote(store, note.nid);
    return {"OK DEL " + note.nid};
}

std::vector<std::string> handleUndo(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG_COUNT"};
    }
    int k = 0;
    if (!parseUint(args[0], 1, MAX_UNDO, k)) {
        return {"ERR BAD_NUM"};
    }
    int restored = undo(store, k);
    return {"OK UNDO " + std::to_string(k) + " " + std::to_string(restored)};
}

}  // namespace bn
