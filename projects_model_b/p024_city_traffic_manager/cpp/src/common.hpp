#ifndef TRAFFIC_COMMON_HPP
#define TRAFFIC_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Kind { Road, Signal, Transit };
enum class Zone { North, South, East, West };
enum class Level { Low, Medium, High, Critical };
enum class Mode { Balanced, Priority };

struct EngineError {
    std::string code;
    explicit EngineError(std::string value) : code(std::move(value)) {}
};

struct Command {
    std::string verb;
    std::map<std::string, std::string> fields;
};

namespace lex {
Command parse(const std::string &line);
i64 uintValue(const std::string &text, i64 maximum = 1000000);
std::string identifier(const std::string &text);
std::string requireField(const Command &command, const std::string &key);
void rejectExtra(const Command &command, std::initializer_list<const char *> allowed);
bool hasField(const Command &command, const std::string &key);
}

struct Asset {
    std::string ident;
    Kind kind = Kind::Road;
    Zone zone = Zone::North;
    i64 flow = 0;
    i64 capacity = 1;
};

namespace dom {
Kind kindOf(const std::string &text);
Zone zoneOf(const std::string &text);
Mode modeOf(const std::string &text);
std::string kindName(Kind kind);
std::string zoneName(Zone zone);
std::string modeName(Mode mode);
i64 utilization(const Asset &asset);
Level levelOf(i64 util);
std::string levelName(Level level);
i64 alertCutoff(Mode mode);
Asset build(const std::string &ident, Kind kind, Zone zone, i64 flow, i64 capacity);
void revise(Asset &asset, bool hasFlow, i64 flow, bool hasCapacity,
            i64 capacity, bool hasZone, Zone zone);
}

namespace reg {
class Registry {
public:
    Registry();
    void configure(i64 capacity, Mode mode);
    Asset *find(const std::string &ident);
    const Asset *find(const std::string &ident) const;
    void insert(const Asset &asset);
    bool remove(const std::string &ident, Asset *prior = nullptr);
    i64 count() const;
    std::vector<Asset> sortedAssets() const;
    std::pair<i64, i64> totals() const;
    i64 capacity() const;
    Mode mode() const;
    i64 tick() const;
    void bump();
    void rewind(i64 amount);
private:
    std::unordered_map<std::string, Asset> assets_;
    i64 capacity_ = 100;
    Mode mode_ = Mode::Balanced;
    i64 tick_ = 0;
};
}

namespace jrn {
enum class Op { Add, Update, Remove };
struct Entry {
    Op op = Op::Add;
    std::string ident;
    Asset asset{};
    bool hasAsset = false;
};
class Journal {
public:
    void clear();
    void recordAdd(const std::string &ident);
    void recordUpdate(const Asset &asset);
    void recordRemove(const Asset &asset);
    bool popLast(i64 count, std::vector<Entry> *taken);
    i64 size() const;
private:
    void append(const Entry &entry);
    std::deque<Entry> entries_;
};
}

namespace ops {
class OperationEngine {
public:
    std::vector<std::string> apply(const Command &command);
    reg::Registry &registry();
    const reg::Registry &registry() const;
    const jrn::Journal &journal() const;
private:
    std::vector<std::string> init(const Command &command);
    std::vector<std::string> add(const Command &command);
    std::vector<std::string> update(const Command &command);
    std::vector<std::string> remove(const Command &command);
    std::vector<std::string> rollback(const Command &command);
    void replay(const jrn::Entry &entry);
    reg::Registry registry_;
    jrn::Journal journal_;
};
}

namespace srch {
std::vector<std::string> filter(const reg::Registry &registry, const Command &command);
std::string assetLine(const Asset &asset);
}

namespace met {
std::vector<std::string> report(const reg::Registry &registry, const jrn::Journal &journal,
                                const Command &command);
i64 meanBps(const std::vector<i64> &values);
i64 medianBps(const std::vector<i64> &values);
}

}  // namespace engine
#endif
