#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<string> Engine::commit(const DanceClass& item) {
  version += 1;
  journal.push(registry.snapshot());
  vector<string> lines;
  lines.push_back(" score=" + to_string(item.score()) + " status=" + item.status());
  if (item.status() == "HOT") {
    lines.push_back("ALERT id=" + item.cid + " status=HOT");
  }
  return lines;
}

vector<string> Engine::registerClass(const vector<string>& args) {
  const string& cid = args[0];
  string style = upperAscii(args[1]);
  if (!validId(cid)) {
    return {"ERR ARG_TYPE"};
  }
  if (registry.contains(cid)) {
    return {"ERR DUP_ID"};
  }
  if (!styleOk(style)) {
    return {"ERR ARG_RANGE"};
  }
  i64 level = 0;
  string code;
  if (!parseInteger(args[2], 1, 5, level, code)) {
    return {"ERR " + code};
  }
  i64 fee = 0;
  if (!parseInteger(args[3], 0, 1000000, fee, code)) {
    return {"ERR " + code};
  }
  if (registry.count() >= MAX_CLASSES) {
    return {"ERR CAPACITY"};
  }
  DanceClass item = makeClass(cid, style, level, fee);
  registry.insert(item);
  vector<string> tail = commit(item);
  vector<string> lines;
  lines.push_back("OK REGISTER id=" + cid + tail[0]);
  for (size_t i = 1; i < tail.size(); ++i) {
    lines.push_back(tail[i]);
  }
  return lines;
}

vector<string> Engine::update(const vector<string>& args) {
  DanceClass* item = registry.find(args[0]);
  string field = upperAscii(args[1]);
  if (item == nullptr) {
    return {"ERR NOT_FOUND"};
  }
  if (!fieldOk(field)) {
    return {"ERR BAD_FIELD"};
  }
  Bounds bounds = boundsFor(field);
  i64 value = 0;
  string code;
  if (!parseInteger(args[2], bounds.low, bounds.high, value, code)) {
    return {"ERR " + code};
  }
  if (field == "LEVEL") {
    item->level = value;
  } else if (field == "FEE") {
    item->fee = value;
  } else if (field == "ENROLLED") {
    item->enrolled = value;
  } else {
    item->rating = value;
  }
  vector<string> tail = commit(*item);
  vector<string> lines;
  lines.push_back("OK UPDATE id=" + args[0] + " field=" + field +
                  " value=" + to_string(value) + tail[0]);
  for (size_t i = 1; i < tail.size(); ++i) {
    lines.push_back(tail[i]);
  }
  return lines;
}

vector<string> Engine::removeClass(const vector<string>& args) {
  DanceClass dropped;
  if (!registry.remove(args[0], dropped)) {
    return {"ERR NOT_FOUND"};
  }
  version += 1;
  journal.push(registry.snapshot());
  return {"OK REMOVE id=" + args[0] + " remaining=" + to_string(registry.count())};
}

vector<string> Engine::rollback(const vector<string>& args) {
  i64 steps = 0;
  string code;
  if (!parseInteger(args[0], 1, 1000000, steps, code)) {
    return {"ERR " + code};
  }
  map<string, DanceClass> snap;
  if (!journal.rewind(steps, snap)) {
    return {"ERR NO_HISTORY"};
  }
  registry.restore(snap);
  return {"OK ROLLBACK steps=" + to_string(steps) +
          " remaining=" + to_string(registry.count())};
}

vector<string> Engine::filterCmd(const vector<string>& args) {
  string style = upperAscii(args[0]);
  if (style != "*" && !styleOk(style)) {
    return {"ERR ARG_RANGE"};
  }
  i64 minLevel = 0;
  string code;
  if (!parseInteger(args[1], 0, 5, minLevel, code)) {
    return {"ERR " + code};
  }
  i64 maxFee = 0;
  if (!parseInteger(args[2], 0, 1000000, maxFee, code)) {
    return {"ERR " + code};
  }
  vector<DanceClass> hits = filterClasses(registry.ordered(), style, minLevel, maxFee);
  vector<string> lines;
  lines.push_back("OK FILTER count=" + to_string(hits.size()));
  for (const DanceClass& item : hits) {
    lines.push_back(formatClass(item));
  }
  return lines;
}

vector<string> Engine::leaderboardCmd(const vector<string>& args) {
  i64 top = 0;
  string code;
  if (!parseInteger(args[0], 1, 100, top, code)) {
    return {"ERR " + code};
  }
  vector<DanceClass> ranked = leaderboard(registry.ordered(), static_cast<int>(top));
  vector<string> lines;
  lines.push_back("OK LEADERBOARD count=" + to_string(ranked.size()));
  for (size_t i = 0; i < ranked.size(); ++i) {
    lines.push_back(formatRank(static_cast<int>(i) + 1, ranked[i]));
  }
  return lines;
}

vector<string> Engine::report(const vector<string>&) {
  Stats stats = analyze(registry.ordered());
  return {formatReport(stats)};
}

namespace ops {
vector<string> dispatch(Engine& engine, const string& cmd, const vector<string>& args) {
  if (cmd == "REGISTER") {
    return engine.registerClass(args);
  }
  if (cmd == "UPDATE") {
    return engine.update(args);
  }
  if (cmd == "REMOVE") {
    return engine.removeClass(args);
  }
  if (cmd == "ROLLBACK") {
    return engine.rollback(args);
  }
  if (cmd == "FILTER") {
    return engine.filterCmd(args);
  }
  if (cmd == "LEADERBOARD") {
    return engine.leaderboardCmd(args);
  }
  return engine.report(args);
}
}  // namespace ops
}  // namespace engine
