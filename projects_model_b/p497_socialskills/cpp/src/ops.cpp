#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine() : registry_(), journal_() {}

Result OperationEngine::execute(const vector<string>& parts) {
    string command = commandOf(parts);
    if (command == "EXIT" || command == "QUIT") return Result{true, {}, true};
    if (command == "REGISTER") return Result{true, handleRegister(parts), false};
    if (command == "PRACTICE") return Result{true, handlePractice(parts), false};
    if (command == "GOAL") return Result{true, handleGoal(parts), false};
    if (command == "REPORT") return Result{true, handleReport(parts), false};
    if (command == "FILTER") return Result{true, handleFilter(parts), false};
    if (command == "LEADERBOARD") return Result{true, handleLeaderboard(parts), false};
    if (command == "ROLLBACK") return Result{true, handleRollback(parts), false};
    return Result{false, {"ERR CMD"}, false};
}

vector<string> OperationEngine::handleRegister(const vector<string>& parts) {
    if (!expected(parts, 4)) return {"ERR ARG"};
    Member member;
    if (!buildMember(parts[1], parts[2], parts[3], member)) return {"ERR DOMAIN"};
    if (registry_.find(member.id) != nullptr) return {"ERR EXISTS"};
    journal_.record(registry_);
    registry_.add(member);
    return {"OK REGISTER id=" + member.id};
}

vector<string> OperationEngine::handlePractice(const vector<string>& parts) {
    if (!expected(parts, 4)) return {"ERR ARG"};
    string skill;
    if (!parseSkill(parts[2], skill)) return {"ERR DOMAIN"};
    i64 points = 0;
    if (!parseI64(parts[3], 0, 100, points)) return {"ERR ARG"};
    Member* member = registry_.find(parts[1]);
    if (member == nullptr) return {"ERR NOT_FOUND"};
    int index = skillIndex(skill);
    if (!practiceAllowed(*member, index, points)) return {"ERR LIMIT"};
    journal_.record(registry_);
    member->skills[index] += points;
    member->sessions += 1;
    return {"OK PRACTICE id=" + member->id + " skill=" + skill + " score=" +
            to_string(member->skills[index]) + " total=" + to_string(scoreTotal(*member))};
}

vector<string> OperationEngine::handleGoal(const vector<string>& parts) {
    if (!expected(parts, 4)) return {"ERR ARG"};
    string skill;
    i64 target = 0;
    if (!parseSkill(parts[2], skill) || !parseI64(parts[3], 0, 1000, target)) return {"ERR DOMAIN"};
    Member* member = registry_.find(parts[1]);
    if (member == nullptr) return {"ERR NOT_FOUND"};
    if (!goalAllowed(target)) return {"ERR RANGE"};
    journal_.record(registry_);
    member->goals[skillIndex(skill)] = target;
    return {"OK GOAL id=" + member->id + " skill=" + skill + " target=" + to_string(target)};
}

vector<string> OperationEngine::handleReport(const vector<string>& parts) {
    if (!expected(parts, 2)) return {"ERR ARG"};
    const Member* member = registry_.find(parts[1]);
    return member == nullptr ? vector<string>{"ERR NOT_FOUND"} : reportLines(*member);
}

vector<string> OperationEngine::handleFilter(const vector<string>& parts) {
    if (!expected(parts, 4)) return {"ERR ARG"};
    string skill;
    i64 low = 0;
    i64 high = 0;
    if (!parseSkill(parts[1], skill) || !parseI64(parts[2], 0, 1000, low) ||
        !parseI64(parts[3], 0, 1000, high)) return {"ERR DOMAIN"};
    if (low > high) return {"ERR RANGE"};
    return formatFilter(skill, registry_.values(), low, high);
}

vector<string> OperationEngine::handleLeaderboard(const vector<string>& parts) {
    if (!expected(parts, 3)) return {"ERR ARG"};
    string skill;
    i64 limit = 0;
    if (!parseSkill(parts[1], skill) || !parseI64(parts[2], 1, 100, limit)) return {"ERR DOMAIN"};
    return formatLeaderboard(skill, registry_.values(), limit);
}

vector<string> OperationEngine::handleRollback(const vector<string>& parts) {
    if (!expected(parts, 2)) return {"ERR ARG"};
    i64 count = 0;
    if (!parseI64(parts[1], 0, 1000, count)) return {"ERR ARG"};
    RollResult result = journal_.rollback(registry_, count);
    return {"OK ROLLBACK applied=" + to_string(result.applied) + " depth=" + to_string(result.depth)};
}
