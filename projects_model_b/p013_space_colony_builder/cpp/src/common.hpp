#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Structure {
    std::string type;
    int level = 0;
};

struct Colony {
    std::string id;
    std::string planet;
    i64 tick = 0;
    i64 pop = 20;
    i64 credits = 220;
    i64 minerals = 120;
    i64 food = 60;
    i64 oxygen = 40;
    i64 research = 0;
    std::vector<Structure> structures;
};

struct PlanetInfo {
    i64 bonus = 0;
    i64 mineral = 0;
};

struct StructureInfo {
    i64 credits = 0;
    i64 minerals = 0;
};

struct Reply {
    Status status = Status::Ok;
    std::string code;
    std::string text;
};

struct Summary {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
};

const std::unordered_map<std::string, PlanetInfo> &planetTable();
const PlanetInfo *planetInfo(const std::string &name);
const std::unordered_map<std::string, StructureInfo> &structureTable();
const StructureInfo *structureInfo(const std::string &kind);

Colony createColony(const std::string &id, const std::string &planet);
i64 structureLevel(const Colony &colony, const std::string &kind);
i64 colonyCapacity(const Colony &colony);
i64 colonyScore(const Colony &colony);
bool invariantsHold(const Colony &colony);

std::vector<std::string> lexTokenize(const std::string &line);
std::string lexUpper(const std::string &token);
std::string lexLower(const std::string &token);
bool lexValidIdent(const std::string &token);
bool lexInteger(const std::string &token, i64 low, i64 high, i64 &value);
const std::vector<std::string> &lexCommands();

class Registry {
  public:
    void add(const Colony &colony);
    Colony *find(const std::string &id);
    bool has(const std::string &id) const;
    void replace(const Colony &colony);
    std::vector<Colony *> allItems();
    std::size_t count() const;

  private:
    std::unordered_map<std::string, Colony> items_;
};

class Journal {
  public:
    explicit Journal(std::size_t limit = 40);
    void record(const Colony &colony);
    std::optional<Colony> undo(Registry &repo, const std::string &id);
    std::size_t depth() const;

  private:
    std::deque<std::pair<std::string, Colony>> snapshots_;
    std::size_t limit_;
};

class OperationEngine {
  public:
    OperationEngine(Registry &repo, Journal &journal);
    Reply found(const std::string &id, const std::string &planet);
    Reply build(const std::string &id, const std::string &kind);
    Reply advance(const std::string &id, i64 ticks);
    Reply demolish(const std::string &id, const std::string &kind);
    Reply undo(const std::string &id);

  private:
    Registry &repo_;
    Journal &journal_;
};

std::vector<Colony *> rankColonies(const std::vector<Colony *> &colonies);
std::vector<Colony *> topColonies(const std::vector<Colony *> &colonies, std::size_t limit = 5);
std::vector<Colony *> findByScore(const std::vector<Colony *> &colonies, i64 minimum);

Summary summarize(const std::vector<i64> &scores);
std::string structureSummary(const Colony &colony);
std::string statusLine(const Colony &colony);
std::vector<std::string> rankLines(const std::vector<Colony *> &colonies);

int runCli();
} // namespace engine
#endif
