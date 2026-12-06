#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <string>
#include <vector>

struct Session {
    std::string sid;
    std::string skill;
    int minutes;
    int priority;
    int logged;
    Session();
    Session(const std::string &id, const std::string &name, int target, int weight, int done);
};

struct HistoryRecord {
    std::string op;
    std::string sid;
    int delta;
    int minutes;
    int priority;
    Session session;
    bool hasSession;
    HistoryRecord();
};

struct Command {
    std::string error;
    std::string sid;
    std::string skill;
    int minutes;
    int priority;
    int value;
    Command();
};

struct MutationResult {
    std::string error;
    std::string message;
    HistoryRecord record;
    bool hasRecord;
    MutationResult();
};

struct Store {
    std::map<std::string, Session> sessions;
    bool has(const std::string &sid) const;
    Session *get(const std::string &sid);
    void put(const Session &session);
    void drop(const std::string &sid);
    int count() const;
    std::vector<Session> ordered() const;
    std::vector<Session> forSkill(const std::string &skill) const;
    int targetTotal() const;
    int loggedTotal() const;
    int priorityTotal() const;
    std::vector<int> minutesHistogram() const;
};

namespace parser {
bool isBlank(const std::string &line);
std::vector<std::string> tokenize(const std::string &line);
bool parseBounded(const std::string &token, int low, int high, int &out);
bool validId(const std::string &token);
bool validSkill(const std::string &token);
Command parseAdd(const std::vector<std::string> &tokens);
Command parseLog(const std::vector<std::string> &tokens);
Command parseUpd(const std::vector<std::string> &tokens);
Command parseDel(const std::vector<std::string> &tokens);
Command parseQuery(const std::vector<std::string> &tokens);
Command parsePlan(const std::vector<std::string> &tokens);
Command parseRank(const std::vector<std::string> &tokens);
}

namespace mutations {
MutationResult applyAdd(Store &store, const Command &cmd);
MutationResult applyLog(Store &store, const Command &cmd);
MutationResult applyUpd(Store &store, const Command &cmd);
MutationResult applyDel(Store &store, const Command &cmd);
MutationResult dispatchMutation(Store &store, const std::string &command, const Command &cmd);
}

namespace history {
class History {
public:
    History();
    void push(const HistoryRecord &record);
    int size() const;
    bool pop(HistoryRecord &out);
    bool revertLog(Store &store, const HistoryRecord &record, std::string &sid);
    bool revertUpd(Store &store, const HistoryRecord &record, std::string &sid);
    bool revert(Store &store, const HistoryRecord &record, std::string &sid);
    std::string undo(Store &store);
private:
    std::vector<HistoryRecord> records;
};
}

namespace query {
bool matches(const Session &session, const std::string &skill, int floor);
std::vector<Session> orderRows(std::vector<Session> rows);
std::string formatRow(const Session &session);
std::vector<std::string> runQuery(Store &store, const Command &cmd);
}

namespace ranking {
int score(const Session &session);
std::vector<Session> orderByScore(std::vector<Session> sessions);
std::vector<std::string> runRank(const Store &store, int topK);
std::vector<Session> orderByPlan(std::vector<Session> sessions);
std::vector<std::string> runPlan(const Store &store, int budget);
}

namespace analytics {
struct Summary {
    int count;
    int target;
    int logged;
    int pct;
    int avgPriority;
    int median;
    Summary();
};
int lowerMedian(std::vector<int> values);
int completionPct(int target, int logged);
int averagePriority(int total, int count);
Summary summarize(const Store &store);
std::string formatStats(const Summary &summary);
}

#endif
