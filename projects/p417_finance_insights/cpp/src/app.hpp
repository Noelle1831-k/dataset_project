#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

struct ParseError {
    std::string code;
    explicit ParseError(const std::string &text) : code(text) {}
};

struct Tx {
    int id;
    char type;
    long long amount;
    std::string category;
    int date;
};

class LedgerStore {
public:
    std::vector<Tx> items;
    Tx *find(int ident);
    bool insert(const Tx &item);
    bool replace(const Tx &item);
    bool remove(int ident, Tx &removed);
    void restore(const Tx &item);
    std::vector<Tx> ordered() const;
    int count() const;
};

class ActionEntry {
public:
    std::string kind;
    int id;
    bool has_before;
    Tx before;
    ActionEntry();
};

class ActionHistory {
public:
    std::vector<ActionEntry> actions;
    void recordAdd(int ident);
    void recordChange(const std::string &kind, const Tx &before);
    bool undo(ActionEntry &entry);
    int depth() const;
};

bool allDigits(const std::string &text);
bool isLeap(int year);
int daysInMonth(int year, int month);
int parseId(const std::string &text);
char parseType(const std::string &text);
long long parseAmount(const std::string &text);
std::string parseCategory(const std::string &text);
int parseDate(const std::string &text);
char parseFilterType(const std::string &text);
std::string parseFilterCategory(const std::string &text);
long long parsePositive(const std::string &text, const std::string &code);

std::string addTransaction(LedgerStore &store, ActionHistory &history, const Tx &item);
std::string updateTransaction(LedgerStore &store, ActionHistory &history, const Tx &item);
std::string deleteTransaction(LedgerStore &store, ActionHistory &history, int ident);
bool applyUndo(LedgerStore &store, ActionHistory &history, ActionEntry &entry);

bool matches(const Tx &item, char typeFilter, const std::string &category,
             int startDate, int endDate);
std::vector<Tx> orderedSelection(const LedgerStore &store, char typeFilter,
                                 const std::string &category, int startDate,
                                 int endDate);
int countSelection(const LedgerStore &store, char typeFilter,
                   const std::string &category, int startDate, int endDate);

struct CatStat {
    std::string category;
    long long income;
    long long expense;
    long long net;
    int count;
};

std::vector<CatStat> buildCategories(const LedgerStore &store);
void sortCategories(std::vector<CatStat> &rows);
std::vector<CatStat> topCategories(const LedgerStore &store, long long limit);

struct Summary {
    long long income;
    long long expense;
    long long net;
    int count;
    long long avgExpense;
    long long medianExpense;
};

long long computeMedian(std::vector<long long> values);
Summary summarize(const LedgerStore &store);
std::string formatSummary(const Summary &summary);

#endif
