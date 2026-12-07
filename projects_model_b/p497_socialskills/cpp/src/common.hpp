#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
inline const std::array<std::string, 4> kSkills = {
    "COMMUNICATION", "EMPATHY", "LISTENING", "RESILIENCE"
};

struct Member {
    std::string id;
    std::string name;
    std::string track;
    std::array<i64, 4> skills{0, 0, 0, 0};
    std::array<i64, 4> goals{0, 0, 0, 0};
    i64 sessions = 0;
};

struct Registry {
    std::map<std::string, Member> members;
    bool add(const Member& member);
    Member* find(const std::string& id);
    const Member* find(const std::string& id) const;
    std::vector<Member> values() const;
    std::map<std::string, Member> snapshot() const;
    void restore(const std::map<std::string, Member>& frame);
    std::pair<i64, i64> totals() const;
    std::size_t size() const;
};

struct RollResult { i64 applied; i64 depth; };

struct Journal {
    explicit Journal(i64 capacity = 1200) : limit(capacity) {}
    std::vector<std::map<std::string, Member>> frames;
    i64 limit;
    void record(const Registry& registry);
    RollResult rollback(Registry& registry, i64 requested);
    std::size_t depth() const;
};

struct Result {
    bool ok;
    std::vector<std::string> lines;
    bool stop;
};

class OperationEngine {
public:
    OperationEngine();
    Result execute(const std::vector<std::string>& parts);
private:
    Registry registry_;
    Journal journal_;
    std::vector<std::string> handleRegister(const std::vector<std::string>& parts);
    std::vector<std::string> handlePractice(const std::vector<std::string>& parts);
    std::vector<std::string> handleGoal(const std::vector<std::string>& parts);
    std::vector<std::string> handleReport(const std::vector<std::string>& parts);
    std::vector<std::string> handleFilter(const std::vector<std::string>& parts);
    std::vector<std::string> handleLeaderboard(const std::vector<std::string>& parts);
    std::vector<std::string> handleRollback(const std::vector<std::string>& parts);
};

std::vector<std::string> tokenize(const std::string& line);
std::string commandOf(const std::vector<std::string>& parts);
bool expected(const std::vector<std::string>& parts, std::size_t count);
bool parseI64(const std::string& token, i64 low, i64 high, i64& value);
bool parseWord(const std::string& token);
bool parseSkill(const std::string& token, std::string& skill);
bool parseTrack(const std::string& token, std::string& track);
bool buildMember(const std::string& id, const std::string& name, const std::string& track, Member& member);
int skillIndex(const std::string& skill);
i64 scoreTotal(const Member& member);
bool practiceAllowed(const Member& member, int index, i64 points);
bool goalAllowed(i64 target);
bool goalAchieved(const Member& member, int index);
std::vector<Member> ranked(const std::vector<Member>& members, const std::string& skill);
std::vector<std::string> formatFilter(const std::string& skill, const std::vector<Member>& members, i64 low, i64 high);
std::vector<std::string> formatLeaderboard(const std::string& skill, const std::vector<Member>& members, i64 limit);
std::vector<std::string> reportLines(const Member& member);
}  // namespace engine
