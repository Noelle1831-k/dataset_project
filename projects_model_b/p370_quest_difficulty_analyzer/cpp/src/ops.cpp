#include "common.hpp"

namespace engine {
using namespace std;

static i64 countArgument(const string &raw) {
    if (raw.empty() || raw.size() > 18) throw DomainError("BAD_ARG", "integer required");
    for (char ch : raw) {
        if (ch < '0' || ch > '9') throw DomainError("BAD_ARG", "integer required");
    }
    return stoll(raw);
}

void OperationEngine::only(const Fields &fields, const vector<string> &allowed,
                           const vector<string> &required) const {
    for (const string &key : required) {
        if (!fields.count(key)) throw DomainError("BAD_ARG", "missing " + key);
    }
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw DomainError("BAD_ARG", "unknown " + entry.first);
        }
    }
}

vector<string> OperationEngine::doRegister(const Fields &fields) {
    const vector<string> allowed{"id", "tier", "enemy", "skills", "time"};
    only(fields, allowed, allowed);
    Quest quest = domBuild(fields);
    registry_.add(quest);
    journal_.record("register", nullptr, &quest);
    return {"OK REGISTERED id=" + quest.id + " score=" + to_string(quest.score()) +
            " band=" + quest.band() + " alert=" + quest.alert()};
}

vector<string> OperationEngine::doUpdate(const Fields &fields) {
    const vector<string> allowed{"id", "tier", "enemy", "skills", "time"};
    only(fields, allowed, {"id"});
    Fields changes;
    for (const string &name : {"tier", "enemy", "skills", "time"}) {
        if (fields.count(name)) changes[name] = fields.at(name);
    }
    if (changes.empty()) throw DomainError("BAD_ARG", "no update fields");
    Quest old = registry_.get(fields.at("id"));
    Quest quest = domChanged(old, changes);
    registry_.replace(quest);
    journal_.record("update", &old, &quest);
    return {"OK UPDATED id=" + quest.id + " score=" + to_string(quest.score()) +
            " band=" + quest.band() + " alert=" + quest.alert()};
}

vector<string> OperationEngine::doRemove(const Fields &fields) {
    only(fields, {"id"}, {"id"});
    Quest old = registry_.get(fields.at("id"));
    registry_.remove(fields.at("id"));
    journal_.record("remove", &old, nullptr);
    return {"OK REMOVED id=" + old.id};
}

vector<string> OperationEngine::doFilter(const Fields &fields) {
    only(fields, {"id", "tier", "min", "max", "sort", "order", "top"}, {});
    return metRenderQuests(srchFilter(registry_.all(), fields), "FILTER");
}

vector<string> OperationEngine::doLeaderboard(const Fields &fields) {
    only(fields, {"k"}, {"k"});
    i64 k = countArgument(fields.at("k"));
    if (k < 1 || k > 100) throw DomainError("RANGE", "k outside 1..100");
    return metRenderLeaderboard(srchLeaderboard(registry_.all(), k));
}

vector<string> OperationEngine::doRollback(const Fields &fields) {
    only(fields, {"n"}, {"n"});
    i64 n = countArgument(fields.at("n"));
    if (n < 1 || n > 50) throw DomainError("RANGE", "n outside 1..50");
    i64 reverted = journal_.rollback(registry_, n);
    return {"OK ROLLBACK reverted=" + to_string(reverted) +
            " remaining=" + to_string(journal_.size())};
}

vector<string> OperationEngine::execute(const string &command, const Fields &fields) {
    if (command == "REGISTER") return doRegister(fields);
    if (command == "UPDATE") return doUpdate(fields);
    if (command == "REMOVE") return doRemove(fields);
    if (command == "FILTER") return doFilter(fields);
    if (command == "LEADERBOARD") return doLeaderboard(fields);
    if (command == "ROLLBACK") return doRollback(fields);
    return {"ERR SYNTAX"};
}
} // namespace engine
