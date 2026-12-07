#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace app {

const int MAX_ID_LEN = 24;
const int MAX_AGENT_LEN = 16;
const int MAX_SUBJECT_LEN = 40;
const int MAX_TICKETS = 200;
const int MAX_HISTORY = 64;
const int STATE_COUNT = 4;

struct Ticket {
    std::string tid;
    int priority;
    int minutes;
    std::string agent;
    std::string subject;
    std::string state;
    int escalated;
    Ticket() : priority(0), minutes(0), state("OPEN"), escalated(0) {}
};

struct Store {
    std::vector<Ticket> items;
    size_t capacity;
    int seq;
    int commands;
};

struct History {
    std::vector<std::vector<Ticket> > frames;
    size_t limit;
};

struct Outcome {
    bool ok;
    std::vector<std::string> lines;
    Outcome() : ok(false) {}
};

const char *stateAt(int index);
bool tokenize(const std::string &line, std::vector<std::string> &tokens);
bool parseInteger(const std::string &text, int low, int high, int &out);
bool validCode(const std::string &text, int maxLen);
bool validState(const std::string &text);
bool parsePriority(const std::string &text, int &out);
bool parseMinutes(const std::string &text, int &out);
bool parseK(const std::string &text, int &out);
std::string makeSubject(const std::vector<std::string> &tokens, size_t from);
Outcome makeFail(const std::string &code);
Outcome makeOk(const std::string &line);

void storeInit(Store &store, size_t capacity);
size_t storeCount(const Store &store);
Ticket *storeFind(Store &store, const std::string &tid);
bool storeAdd(Store &store, const Ticket &item);
int storeRemoveState(Store &store, const std::string &state);
std::vector<Ticket> storeSnapshot(const Store &store);
void storeRestore(Store &store, const std::vector<Ticket> &snapshot);

void historyInit(History &hist, size_t limit);
void historyRecord(History &hist, const std::vector<Ticket> &snapshot);
bool historyUndo(History &hist, std::vector<Ticket> &snapshot);
size_t historySize(const History &hist);

Outcome createTicket(Store &store, const std::vector<std::string> &args);
Outcome updateTicket(Store &store, const std::vector<std::string> &args);
Outcome assignTicket(Store &store, const std::vector<std::string> &args);
Outcome escalateTicket(Store &store, const std::vector<std::string> &args);
Outcome purgeTickets(Store &store, const std::vector<std::string> &args);

int score(const Ticket &item);
bool rankLess(const Ticket &left, const Ticket &right);
std::vector<Ticket> sortItems(const std::vector<Ticket> &items);
Outcome runTop(Store &store, const std::vector<std::string> &args);

std::vector<Ticket> selectItems(const std::vector<Ticket> &items,
                                const std::string &state,
                                const std::string &agent,
                                bool hasAgent);
std::string formatDetail(const Ticket &item);
Outcome runQuery(Store &store, const std::vector<std::string> &args);

int meanMinutes(const std::vector<Ticket> &items);
int medianMinutes(const std::vector<Ticket> &items);
std::vector<std::string> buildStats(const Store &store);

int runMain();

}  // namespace app

#endif
