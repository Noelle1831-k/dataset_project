#ifndef P387_COMMON_HPP
#define P387_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Range, Limit, Syntax, Duplicate, NoHistory, Unknown };

constexpr i64 kWidthMin = 1;
constexpr i64 kWidthMax = 20000;
constexpr i64 kExposureMin = 0;
constexpr i64 kExposureMax = 10000;
constexpr i64 kRotationMin = -180;
constexpr i64 kRotationMax = 180;
constexpr i64 kOverlapMin = 0;
constexpr i64 kOverlapMax = 100;
constexpr i64 kTintMin = -100;
constexpr i64 kTintMax = 100;
constexpr int kMaxFrames = 64;
constexpr int kMaxProjects = 64;
constexpr int kMaxPlanFrames = 8;

struct Frame {
    std::string id;
    i64 width = 0;
    i64 height = 0;
    i64 exposure = 5000;
    i64 rotation = 0;
    i64 overlap = 20;
    i64 tint = 0;
};

struct Project {
    std::string id;
    std::string band;
    std::string mode;
    i64 width = 0;
    i64 height = 0;
    i64 pixels = 0;
    i64 quality = 0;
    std::string grade;
    std::vector<std::string> frameIds;
};

struct Arg {
    std::string key;
    std::string value;
};

using Args = std::vector<Arg>;

struct Parsed {
    Status error = Status::Ok;
    std::string command;
    Args args;
};

struct Snapshot {
    std::vector<Frame> frames;
    std::vector<Project> projects;
};

std::string toLower(const std::string& text);
std::string statusCode(Status status);
std::vector<std::string> splitTokens(const std::string& line);
std::vector<std::string> splitList(const std::string& text);
bool validKey(const std::string& key);
bool validTag(const std::string& tag);
Status parseInteger(const std::string& text, i64& value);
const Arg* findArg(const Args& args, const std::string& key);
Status readInt(const Args& args, const std::string& key, bool required, i64 fallback, i64& value);
Parsed parseLine(const std::string& line);

bool inRange(i64 value, i64 low, i64 high);
i64 clampValue(i64 value, i64 low, i64 high);
i64 floorDiv(i64 value, i64 divisor);
std::string gradeFor(i64 quality);
i64 modeFactor(const std::string& mode);
std::string modeBand(const std::string& mode);
bool validMode(const std::string& mode);

class Registry {
  public:
    int frameCount() const;
    int projectCount() const;
    Frame* findFrame(const std::string& id);
    const Frame* findFrame(const std::string& id) const;
    Project* findProject(const std::string& id);
    const Project* findProject(const std::string& id) const;
    Status addFrame(const Frame& frame);
    Status removeFrame(const std::string& id);
    Status addProject(const Project& project);
    const std::vector<Frame>& frames() const;
    const std::vector<Project>& projects() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);

  private:
    std::vector<Frame> frames_;
    std::vector<Project> projects_;
};

class JournalLog {
  public:
    explicit JournalLog(Registry& registry);
    int depth() const;
    void record();
    Status rollback(i64 steps);
    std::string describe(i64 steps) const;

  private:
    Registry& registry_;
    std::vector<Snapshot> entries_;
    i64 replays_ = 0;
};

Status dispatch(const std::string& command, const Args& args, Registry& registry, std::string& line);
bool isField(const std::string& name);
i64 fieldValue(const Frame& frame, const std::string& name);
std::vector<Frame> filterFrames(const Registry& registry, const std::string& field, i64 low,
                                i64 high, const std::string& sortField, bool descending, i64 limit);
std::vector<Project> ranking(const std::vector<Project>& projects);
int rankOf(const std::vector<Project>& projects, const std::string& id);
const Project* bestProject(const std::vector<Project>& projects);
Status report(const Args& args, const Registry& registry, std::string& line);

} // namespace engine

#endif
