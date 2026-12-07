#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_ID = 12;
const int MAX_BODY = 64;
const int MAX_TOKENS = 8;
const int PRINT_BASE = 32;
const int PRINT_SPAN = 95;

enum UndoKind { KIND_BOOK = 1, KIND_ADD = 2, KIND_EDIT = 3, KIND_DEL = 4 };

struct Book {
    std::string bid;
    std::string name;
    int seq;
};

struct Note {
    std::string nid;
    std::string book;
    int prio;
    std::string body;
    int rev;
    int seq;
    bool deleted;
    int size() const { return (int)body.size(); }
};

struct UndoRec {
    int kind;
    std::string nid;
    std::string bid;
    int oldPrio;
    int oldRev;
    std::string oldBody;
};

struct Vault {
    std::vector<Book> books;
    std::vector<Note> notes;
    std::vector<UndoRec> undoStack;
    int bookSeq = 0;
    int noteSeq = 0;
};

/* parser.cpp */
int splitTokens(const std::string &line, std::vector<std::string> &out);
bool validId(const std::string &tok);
bool validText(const std::string &tok);
bool parseBounded(const std::string &tok, int lo, int hi, int &value);
bool parsePrio(const std::string &tok, int &value);
bool parseRank(const std::string &tok, int &value);
std::string lowerAscii(const std::string &text);
bool contains(const std::string &haystack, const std::string &needle);

/* store.cpp */
int noteKey(const std::string &bid, const std::string &nid);
std::string scramble(const std::string &plain, const std::string &bid, const std::string &nid);
std::string unscramble(const std::string &cipher, const std::string &bid, const std::string &nid);
Book *findBook(Vault &vault, const std::string &bid);
Note *findNote(Vault &vault, const std::string &nid);
void addBook(Vault &vault, const std::string &bid, const std::string &name);
Note *addNote(Vault &vault, const std::string &nid, const std::string &bid, int prio,
              const std::string &plain);
int dropBook(Vault &vault, const std::string &bid);
std::vector<Note *> activeNotes(Vault &vault);
int activeCount(Vault &vault);
int bookActiveCount(Vault &vault, const std::string &bid);
int seqOfBook(Vault &vault, const std::string &bid);

/* mutations.cpp */
std::string opBook(Vault &vault, const std::vector<std::string> &tokens);
std::string opAdd(Vault &vault, const std::vector<std::string> &tokens);
std::string opEdit(Vault &vault, const std::vector<std::string> &tokens);
std::string opDel(Vault &vault, const std::vector<std::string> &tokens);

/* history.cpp */
void recordUndo(Vault &vault, int kind, const std::string &nid, const std::string &bid,
                int oldPrio, int oldRev, const std::string &oldBody);
void pruneUndo(Vault &vault);
std::string undoLast(Vault &vault);

/* query.cpp */
bool noteMatches(Vault &vault, const Note &note, const std::string &bid,
                 const std::string &token);
std::vector<Note *> collectHits(Vault &vault, const std::string &bid, const std::string &token);
std::vector<std::string> opFind(Vault &vault, const std::vector<std::string> &tokens);

/* ranking.cpp */
int noteScore(Vault &vault, const Note &note);
void sortNotes(Vault &vault, std::vector<Note *> &items);
std::string formatRow(Vault &vault, const Note &note);
std::vector<std::string> opRank(Vault &vault, const std::vector<std::string> &tokens);

/* analytics.cpp */
std::string meanPrio(int total, int count);
std::string medianPrio(std::vector<int> values);
std::string topBook(Vault &vault, int &count);
std::vector<std::string> opStats(Vault &vault, const std::vector<std::string> &tokens);
