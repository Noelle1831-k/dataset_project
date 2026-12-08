#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using KeyMap = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class SniperStatus { Ready, Assigned };
enum class MissionStatus { Open, Assigned, Cleared, Failed };

struct CommandError {
    std::string code;
    explicit CommandError(std::string value) : code(std::move(value)) {}
};

[[noreturn]] inline void fail(const std::string &code) { throw CommandError(code); }

struct Sniper {
    std::string id;
    int skill = 0;
    int stealth = 0;
    std::string weapon;
    SniperStatus status = SniperStatus::Ready;
    int cleared = 0;
};

struct Mission {
    std::string id;
    int threat = 0;
    int difficulty = 0;
    int reward = 0;
    MissionStatus status = MissionStatus::Open;
    std::string sniper;
    bool paired = false;
};

class Registry {
public:
    bool initialized = false;
    i64 budget = 0;
    std::unordered_map<std::string, Sniper> snipers;
    std::unordered_map<std::string, Mission> missions;

    void reset(i64 openingBudget);
    void addSniper(const Sniper &sniper);
    void addMission(const Mission &mission);
    const Sniper *findSniper(const std::string &id) const;
    Sniper *findSniper(const std::string &id);
    const Mission *findMission(const std::string &id) const;
    Mission *findMission(const std::string &id);
    std::vector<Sniper> sniperList() const;
    std::vector<Mission> missionList() const;
    std::pair<size_t, size_t> tally() const;
};

class JournalLog {
public:
    struct Rewind {
        Registry state;
        size_t history = 0;
    };
    void reset(const Registry &state);
    void commit(const Registry &state);
    size_t depth() const;
    Rewind rollback(size_t steps);
private:
    std::vector<Registry> frames_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal)
        : registry_(registry), journal_(journal) {}
    std::vector<std::string> init(const KeyMap &pairs);
    std::vector<std::string> recruit(const KeyMap &pairs);
    std::vector<std::string> mission(const KeyMap &pairs);
    std::vector<std::string> assign(const KeyMap &pairs);
    std::vector<std::string> fire(const KeyMap &pairs);
private:
    void online() const;
    void commit();
    Registry &registry_;
    JournalLog &journal_;
};

struct Selection {
    std::size_t total = 0;
    std::vector<Sniper> page;
};

std::vector<std::string> tokenize(const std::string &line);
KeyMap parseKv(const std::vector<std::string> &tokens);
i64 boundedInt(const std::string &text, i64 low, i64 high);
std::string tokenId(const std::string &text);
void checkKeys(const KeyMap &pairs, std::initializer_list<const char *> required,
               std::initializer_list<const char *> optional = {});

i64 sniperCost(int skill, int stealth, const std::string &weapon);
int shotPower(int skill, int stealth, const std::string &weapon);
int missionTarget(int threat, int difficulty);
Sniper buildSniper(const std::string &id, int skill, int stealth,
                   const std::string &weapon);
Mission buildMission(const std::string &id, int threat, int difficulty, int reward);
int powerOf(const Sniper &sniper);
int targetOf(const Mission &mission);
std::string sniperStatusText(SniperStatus status);
std::string missionStatusText(MissionStatus status);

Selection selectSnipers(const std::vector<Sniper> &snipers, const std::string &field,
                        int low, int high, bool descending, std::size_t limit);
Selection leaderboardSnipers(const std::vector<Sniper> &snipers, const std::string &field,
                             std::size_t limit);

i64 meanValue(const std::vector<int> &values);
int medianValue(const std::vector<int> &values);
int percentile(const std::vector<int> &values, int numerator, int denominator);
std::string summaryLine(const Registry &registry);
std::string renderSniper(const Sniper &sniper);
std::string renderMission(const Mission &mission);

} // namespace engine
