#include "app.hpp"

using namespace std;

static vector<string> initCommand(World &world, vector<Snapshot> &log, const vector<string> &tokens) {
  if (tokens.size() != 3) {
    return {"ERR ARGS"};
  }
  int sectors = 0;
  if (!parsePositive(tokens[1], &sectors) || sectors > MAX_SECTORS) {
    return {"ERR SECTOR"};
  }
  int supply = 0;
  if (!parseNonNegative(tokens[2], &supply) || supply > 100000) {
    return {"ERR SUPPLY"};
  }
  resetWorld(world, sectors, supply);
  log.clear();
  return {"OK INIT " + to_string(sectors) + " " + to_string(supply)};
}

static vector<string> stateCommand(const World &world, const vector<string> &tokens) {
  if (tokens.size() != 1) {
    return {"ERR ARGS"};
  }
  vector<Unit> units = world.units;
  sort(units.begin(), units.end(), [](const Unit &left, const Unit &right) {
    return left.id < right.id;
  });
  int active = countStatus(world, ACTIVE);
  int defeated = countStatus(world, DEFEATED);
  vector<string> out;
  out.push_back("STATE " + to_string(world.sectors) + " " + to_string(world.supplyLeft) +
                " " + to_string(active) + " " + to_string(defeated) +
                " " + to_string(units.size()));
  for (const Unit &unit : units) {
    out.push_back("U " + to_string(unit.id) + " " + unit.name + " " +
                  to_string(unit.power) + " " + to_string(unit.sector) + " " +
                  statusName(unit.status));
  }
  return out;
}

static vector<string> handle(World &world, vector<Snapshot> &log, const string &line, bool &keepGoing) {
  vector<string> tokens = tokenize(line);
  keepGoing = true;
  if (tokens.empty()) {
    return {};
  }
  string command = tokens[0];
  for (size_t i = 0; i < command.size(); i += 1) {
    command[i] = (char)toupper((unsigned char)command[i]);
  }
  if (command == "QUIT") {
    keepGoing = false;
    return {};
  }
  if (command == "INIT") {
    return initCommand(world, log, tokens);
  }
  if (!world.ready) {
    return {"ERR STATE"};
  }
  if (command == "UNDO") {
    if (tokens.size() != 1) {
      return {"ERR ARGS"};
    }
    int left = undo(world, log);
    if (left < 0) {
      return {"ERR UNDO_EMPTY"};
    }
    return {"OK UNDO " + to_string(left)};
  }
  if (command == "STATE") {
    return stateCommand(world, tokens);
  }
  if (command == "QUERY") {
    return queryCommand(world, tokens);
  }
  if (command == "RANK") {
    return rankCommand(world, tokens);
  }
  if (command == "STATS") {
    return statsCommand(world, tokens);
  }
  string reply;
  if (command == "DEPLOY") {
    pushSnapshot(log, world);
    reply = deploy(world, tokens);
  } else if (command == "MOVE") {
    pushSnapshot(log, world);
    reply = moveUnit(world, tokens);
  } else if (command == "ACT") {
    pushSnapshot(log, world);
    reply = act(world, tokens);
  } else {
    return {"ERR UNKNOWN"};
  }
  if (reply.compare(0, 3, "ERR") == 0 && !log.empty()) {
    log.pop_back();
  }
  return {reply};
}

int main(void) {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  World world;
  initWorld(world);
  vector<Snapshot> log;
  vector<string> out;
  string line;
  while (getline(cin, line)) {
    bool keepGoing = true;
    vector<string> lines = handle(world, log, line, keepGoing);
    for (const string &item : lines) {
      out.push_back(item);
    }
    if (!keepGoing) {
      break;
    }
  }
  for (const string &item : out) {
    cout << item << "\n";
  }
  return 0;
}
