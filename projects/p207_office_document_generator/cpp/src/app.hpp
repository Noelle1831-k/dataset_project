#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <vector>

struct Block {
    std::string id;
    std::string kind;
    int units;
    std::string heading;
};

struct Doc {
    std::string id;
    std::string type;
    std::string title;
    std::string style;
    std::vector<Block> blocks;
};

struct State {
    std::vector<Doc> docs;
};

struct HistoryEntry {
    std::string label;
    std::vector<Doc> docs;
};

struct History {
    std::vector<HistoryEntry> items;
};

struct StatLine {
    int docs;
    int blocks;
    int units;
    int mean;
    int median;
    int outliers;
};

struct RankEntry {
    std::string id;
    int score;
};

namespace parser {
extern const char *ERR_SYNTAX;
extern const char *ERR_ID;
extern const char *ERR_TYPE;
extern const char *ERR_ARG;
extern const char *ERR_DUP;
extern const char *ERR_NOENT;
extern const char *ERR_LIMIT;
extern const char *ERR_STATE;
bool tokenize(const std::string &line, std::vector<std::string> &tokens);
bool parseUnits(const std::string &text, int low, int high, int &value);
bool validId(const std::string &text);
bool validTitle(const std::string &text);
bool validType(const std::string &text);
bool validKind(const std::string &text);
bool validStyle(const std::string &text);
std::string commandOf(const std::vector<std::string> &tokens);
}

namespace store {
const int MAX_DOCS = 64;
const int MAX_BLOCKS = 256;
int blockCost(const std::string &kind, int units);
int docCost(const Doc &doc);
int docScore(const Doc &doc);
int pageCapacity(const Doc &doc);
Doc *findDoc(State &state, const std::string &id);
Block *findBlock(Doc &doc, const std::string &id);
void appendDoc(State &state, const Doc &doc);
}

namespace mutations {
std::string applyDoc(State &state, const std::vector<std::string> &tokens);
std::string applyAdd(State &state, const std::vector<std::string> &tokens);
std::string applyEdit(State &state, const std::vector<std::string> &tokens);
std::string applyDel(State &state, const std::vector<std::string> &tokens);
std::string applyLayout(State &state, const std::vector<std::string> &tokens);
std::string applyVerb(const std::string &verb, State &state,
                      const std::vector<std::string> &tokens);
}

namespace history {
void push(History &history, const std::string &label, const std::vector<Doc> &snapshot);
bool undo(History &history, HistoryEntry &out);
bool isEmpty(const History &history);
size_t depth(const History &history);
void replay(State &state, const std::vector<Doc> &snapshot);
}

namespace query {
std::vector<const Doc *> docsOfType(const State &state, const std::string &type);
std::vector<int> blockCosts(const State &state);
std::vector<int> paginate(const Doc &doc);
std::string formatPage(const Doc &doc);
}

namespace ranking {
std::vector<RankEntry> rankDocs(const State &state, const std::string &type, int limit);
std::vector<std::string> formatRank(const std::vector<RankEntry> &entries);
}

namespace analytics {
StatLine summarize(const State &state);
std::string formatStats(const StatLine &stats);
}

#endif
