#include "app.hpp"

using namespace std;

typedef vector<string> Lines;

static bool parseBounds(const string &a, const string &b, int &grip, int &power) {
  if (!parseInt(a, grip) || !parseInt(b, power)) {
    return false;
  }
  if (!inRange(grip, 1, 100) || !inRange(power, 1, 100)) {
    return false;
  }
  return true;
}

static Lines handleInit(World &world, const Lines &args) {
  if (args.size() != 2) {
    return {"ERR BAD_ARGS"};
  }
  int grip = 0;
  int power = 0;
  if (!parseBounds(args[0], args[1], grip, power)) {
    return {"ERR BAD_ARGS"};
  }
  resetWorld(world, grip, power);
  return {"OK INIT"};
}

static Lines handleAdd(World &world, const Lines &args) {
  if (args.size() != 4) {
    return {"ERR BAD_ARGS"};
  }
  int cid = 0;
  string name;
  int grip = 0;
  int power = 0;
  if (!parseId(args[0], cid) || !parseWord(args[1], 12, name)) {
    return {"ERR BAD_ARGS"};
  }
  if (!parseBounds(args[2], args[3], grip, power)) {
    return {"ERR BAD_ARGS"};
  }
  if (findCar(world, cid) >= 0) {
    return {"ERR DUP_ID"};
  }
  record(world);
  string code = addCar(world, cid, name, grip, power);
  if (!code.empty()) {
    world.history.pop_back();
    return {"ERR " + code};
  }
  return {"OK ADD " + to_string(cid)};
}

static Lines handleDrift(World &world, const Lines &args) {
  if (args.size() != 3) {
    return {"ERR BAD_ARGS"};
  }
  int cid = 0;
  int tier = 0;
  int quality = 0;
  if (!parseId(args[0], cid) || !parseInt(args[1], tier) || !parseInt(args[2], quality)) {
    return {"ERR BAD_ARGS"};
  }
  if (!validTier(tier) || !inRange(quality, 1, 100)) {
    return {"ERR BAD_ARGS"};
  }
  int idx = findCar(world, cid);
  if (idx < 0) {
    return {"ERR NO_CAR"};
  }
  Car &car = world.cars[idx];
  if (car.state == "SPIN") {
    return {"ERR SPUN"};
  }
  record(world);
  int gain = applyDrift(world, car, tier, quality);
  return {"OK DRIFT " + to_string(cid) + " " + to_string(gain) + " " + to_string(car.combo)};
}

static Lines handleStep(World &world, const Lines &args) {
  if (args.size() != 1) {
    return {"ERR BAD_ARGS"};
  }
  int n = 0;
  if (!parseInt(args[0], n)) {
    return {"ERR BAD_ARGS"};
  }
  if (!inRange(n, 1, MAX_STEP)) {
    return {"ERR BAD_ARGS"};
  }
  record(world);
  int tick = stepWorld(world, n);
  return {"OK STEP " + to_string(tick)};
}

static Lines handleUndo(World &world, const Lines &args) {
  if (args.size() != 1) {
    return {"ERR BAD_ARGS"};
  }
  int k = 0;
  if (!parseInt(args[0], k)) {
    return {"ERR BAD_ARGS"};
  }
  if (!inRange(k, 1, MAX_UNDO)) {
    return {"ERR BAD_ARGS"};
  }
  if (depth(world) == 0) {
    return {"ERR UNDO_EMPTY"};
  }
  string code = undo(world, k);
  if (!code.empty()) {
    return {"ERR " + code};
  }
  return {"OK UNDO " + to_string(k)};
}

static Lines handleQuery(World &world, const Lines &args) {
  if (args.size() != 1) {
    return {"ERR BAD_ARGS"};
  }
  if (args[0] == "ALL") {
    return queryAll(world);
  }
  int cid = 0;
  if (!parseId(args[0], cid)) {
    return {"ERR BAD_ARGS"};
  }
  string line;
  if (!queryOne(world, cid, line)) {
    return {"ERR NO_CAR"};
  }
  return {line};
}

static Lines handleRank(World &world, const Lines &args) {
  int top = DEFAULT_TOP;
  if (args.size() > 1) {
    return {"ERR BAD_ARGS"};
  }
  if (args.size() == 1) {
    if (!parseInt(args[0], top) || !inRange(top, 1, MAX_TOP)) {
      return {"ERR BAD_ARGS"};
    }
  }
  return rankLines(world, top);
}

static Lines handleStats(World &world, const Lines &args) {
  if (!args.empty()) {
    return {"ERR BAD_ARGS"};
  }
  return statsLines(world);
}

Lines dispatch(World &world, const Lines &parts, bool &stop) {
  string cmd = parts[0];
  Lines rest(parts.begin() + 1, parts.end());
  stop = false;
  if (cmd == "INIT") {
    return handleInit(world, rest);
  }
  if (cmd == "QUIT") {
    stop = true;
    return {};
  }
  Lines (*handler)(World &, const Lines &) = nullptr;
  if (cmd == "ADD_CAR") {
    handler = handleAdd;
  } else if (cmd == "DRIFT") {
    handler = handleDrift;
  } else if (cmd == "STEP") {
    handler = handleStep;
  } else if (cmd == "UNDO") {
    handler = handleUndo;
  } else if (cmd == "QUERY") {
    handler = handleQuery;
  } else if (cmd == "RANK") {
    handler = handleRank;
  } else if (cmd == "STATS") {
    handler = handleStats;
  } else {
    return {"ERR UNKNOWN"};
  }
  if (!world.init) {
    return {"ERR NO_INIT"};
  }
  return handler(world, rest);
}

int main(void) {
  World world = makeWorld();
  string raw;
  while (getline(cin, raw)) {
    Lines parts = tokenize(raw);
    if (parts.empty()) {
      continue;
    }
    bool stop = false;
    Lines out = dispatch(world, parts, stop);
    for (size_t i = 0; i < out.size(); i += 1) {
      cout << out[i] << "\n";
    }
    if (stop) {
      break;
    }
  }
  return 0;
}
