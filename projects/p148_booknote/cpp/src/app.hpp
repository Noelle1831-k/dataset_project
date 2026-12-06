#ifndef BOOKNOTE_APP_HPP
#define BOOKNOTE_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace bn {

const int MAX_ID_LEN = 16;
const int MAX_TOKEN_LEN = 32;
const int MAX_PAGES = 20000;
const int MAX_WORDS = 100000;
const int MAX_CHAPTER = 999;
const int MAX_BOOKS = 512;
const int MAX_NOTES = 4096;
const int MAX_HISTORY = 8192;
const int MAX_UNDO = 1000;

const int ACT_BOOK = 0;
const int ACT_NOTE = 1;
const int ACT_REVISE = 2;
const int ACT_DEL = 3;

struct Book {
    std::string bid;
    std::string title;
    std::string author;
    std::string category;
    int pages;
};

struct Note {
    std::string nid;
    std::string bid;
    std::string kind;
    std::string tag;
    int chapter;
    int words;
};

struct Action {
    int kind;
    bool hasBook;
    bool hasNote;
    Book book;
    Note note;
    int oldWords;
    std::string oldTag;
};

struct Store {
    std::vector<Book> books;
    std::vector<Note> notes;
    std::vector<Action> history;
};

std::vector<std::string> tokenize(const std::string &line);
std::string upper(const std::string &text);
bool validId(const std::string &tok);
bool validToken(const std::string &tok);
bool parseUint(const std::string &tok, int lo, int hi, int &out);
int kindWeight(const std::string &kind);
int noteScore(int chapter, const std::string &kind, int words);

int bookIndex(const Store &store, const std::string &bid);
int noteIndex(const Store &store, const std::string &nid);
bool hasBook(const Store &store, const std::string &bid);
bool hasNote(const Store &store, const std::string &nid);
void addBook(Store &store, const Book &book);
void addNote(Store &store, const Note &note);
void dropNote(Store &store, const std::string &nid);
void dropBook(Store &store, const std::string &bid);
std::vector<Note> notesOf(const Store &store, const std::string &bid);

void recordBook(Store &store, const Book &book);
void recordNote(Store &store, const Note &note);
void recordRevise(Store &store, const Note &note, int oldWords, const std::string &oldTag);
void recordDel(Store &store, const Note &note);
int undo(Store &store, int k);
int historyDepth(const Store &store);

std::vector<std::string> handleBook(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleNote(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleRevise(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleDel(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleUndo(Store &store, const std::vector<std::string> &args);

std::vector<std::string> listNotes(const Store &store, const std::string &bid);
bool matchPrefix(const std::string &tag, const std::string &prefix);
std::vector<std::string> searchNotes(const Store &store, const std::string &bid,
                                     const std::string &prefix);
int distinctTags(const std::vector<Note> &notes);
int chapterSpan(const std::vector<Note> &notes);

std::vector<std::string> rankNotes(const Store &store, const std::string &bid, int k);
std::map<std::string, int> bookTotals(const Store &store);
std::vector<std::string> topBooks(const Store &store, int k);

std::vector<std::string> statsLine(const Store &store, const std::string &bid);
int dispatch(Store &store, const std::vector<std::string> &tokens,
             std::vector<std::string> &out);

}  // namespace bn

#endif
