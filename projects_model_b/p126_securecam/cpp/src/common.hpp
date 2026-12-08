#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Lines = std::vector<std::string>;

inline const std::string STATUS_ONLINE = "ONLINE";
inline const std::string STATUS_OFFLINE = "OFFLINE";
inline const std::string STATUS_TAMPERED = "TAMPERED";
inline const i64 MAX_RISK = 1000;
inline const i64 ALERT_LEVEL = 100;

struct Camera {
    std::string cid;
    std::string zone;
    int priority = 1;
    std::string status = STATUS_ONLINE;
    i64 load = 0;
    i64 events = 0;
    i64 alerts = 0;
};

struct Snapshot {
    std::map<std::string, Camera> cameras;
    i64 totalEvents = 0;
    i64 totalAlerts = 0;
};

struct StateCounts {
    i64 online = 0;
    i64 offline = 0;
    i64 tampered = 0;
};

struct Registry {
    std::map<std::string, Camera> cameras;
    i64 totalEvents = 0;
    i64 totalAlerts = 0;

    Camera *find(const std::string &cid);
    const Camera *find(const std::string &cid) const;
    void add(const Camera &camera);
    bool remove(const std::string &cid);
    std::size_t size() const;
    std::vector<Camera> values() const;
    StateCounts stateCounts() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
};

struct JournalEntry {
    std::string action;
    Snapshot state;
};

class JournalLog {
  public:
    void record(const std::string &action, const Snapshot &snapshot);
    std::size_t depth() const;
    bool canRollback(int steps) const;
    int rollback(Registry &registry, int steps);
    std::string lastAction() const;

  private:
    std::deque<JournalEntry> entries_;
    static constexpr std::size_t HISTORY_LIMIT = 200;
};

namespace lex {
std::vector<std::string> tokenize(const std::string &line);
std::string upperAscii(const std::string &text);
bool parseInteger(const std::string &token, i64 &value);
bool cleanId(const std::string &token, std::string &value);
bool cleanZone(const std::string &token, std::string &value);
bool commandParts(const std::string &line, std::string &command,
                  std::vector<std::string> &args);

struct PairResult {
    bool ok = true;
    std::string error;
    std::map<std::string, std::string> pairs;
};

PairResult parsePairs(const std::vector<std::string> &tokens,
                      const std::vector<std::string> &allowed);
} // namespace lex

namespace dom {
Camera buildCamera(const std::string &cid, const std::string &zone, int priority);
i64 cameraRisk(const Camera &camera);
std::string normalizeStatus(const std::string &token);
std::string normalizeKind(const std::string &token);
i64 eventDelta(i64 severity, const std::string &kind);
bool isHighRisk(const Camera &camera);
} // namespace dom

namespace srch {
bool cameraMatches(const Camera &camera, const bool hasZone,
                   const std::string &zone, const bool hasStatus,
                   const std::string &status, i64 minRisk);
bool comesBefore(const Camera &left, const Camera &right,
                 const std::string &mode);
std::vector<Camera> selectCameras(const std::vector<Camera> &cameras,
                                  bool hasZone, const std::string &zone,
                                  bool hasStatus, const std::string &status,
                                  i64 minRisk, const std::string &mode,
                                  int top);
} // namespace srch

namespace met {
i64 meanScore(const std::vector<i64> &values);
i64 medianScore(const std::vector<i64> &values);
i64 percentileNearest(const std::vector<i64> &values, i64 percentile);
std::string renderCamera(const Camera &camera);
std::string buildReport(const Registry &registry);
} // namespace met

class OperationEngine {
  public:
    OperationEngine() = default;
    Lines dispatch(const std::string &command,
                   const std::vector<std::string> &args);

  private:
    Lines registerCamera(const std::vector<std::string> &args);
    Lines updateCamera(const std::vector<std::string> &args);
    Lines recordEvent(const std::vector<std::string> &args);
    Lines removeCamera(const std::vector<std::string> &args);
    Lines filterCameras(const std::vector<std::string> &args);
    Lines report(const std::vector<std::string> &args);
    Lines rollback(const std::vector<std::string> &args);

    Registry registry_;
    JournalLog journal_;
};

} // namespace engine
