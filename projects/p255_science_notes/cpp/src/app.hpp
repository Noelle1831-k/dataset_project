#ifndef APP_HPP
#define APP_HPP
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>

struct Book {
    std::string id;
    std::string subject;
    int count;
};

struct Note {
    std::string id;
    std::string book;
    std::string tag;
    int score;
    int marked;
    std::string text;
};

struct Store {
    std::vector<Book> books;
    std::vector<Note> notes;
};

struct History {
    std::vector<Store> stack;
    int limit;
};

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
bool validKey(const std::string &text);
bool scoreArg(const std::string &text, int &value, std::string &error);
std::string textArg(const std::vector<std::string> &args, int start);

Book *findBook(Store &store, const std::string &id);
Note *findNote(Store &store, const std::string &id);
void addBook(Store &store, const std::string &id, const std::string &subject);
void addNote(Store &store, const std::string &id, const std::string &book,
             const std::string &tag, int score, const std::string &text);
void removeNote(Store &store, const std::string &id);
Store cloneStore(const Store &store);
std::string formatNote(const Note &note);

std::string createBook(Store &store, const std::vector<std::string> &args);
std::string createNote(Store &store, const std::vector<std::string> &args);
std::string updateNote(Store &store, const std::vector<std::string> &args);
std::string deleteNote(Store &store, const std::vector<std::string> &args);
std::string toggleMark(Store &store, const std::vector<std::string> &args);

void historyPush(History &history, const Store &store);
void historyDiscard(History &history);
std::string historyUndo(History &history, Store &store);

std::vector<Note> findNotes(const Store &store, const std::string &tag);
std::vector<Note> notesInBook(const Store &store, const std::string &book);
std::string renderNotes(const std::vector<Note> &notes, int limit);

int compareRank(const Note &left, const Note &right);
void insertRanked(std::vector<Note> &ranked, const Note &note);
std::vector<Note> rankNotes(const Store &store);
std::vector<Note> topNotes(const Store &store, int count);

long long scoreTotal(const Store &store);
int scoreMaximum(const Store &store);
std::string buildStats(const Store &store);
#endif
