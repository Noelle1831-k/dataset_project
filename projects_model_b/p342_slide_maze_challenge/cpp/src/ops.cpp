#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const map<string, Cell> kDirections = {
    {"U", Cell(0, -1)}, {"D", Cell(0, 1)}, {"L", Cell(-1, 0)}, {"R", Cell(1, 0)}};

string optionOr(const map<string, string>& options, const string& key, const string& fallback) {
  const auto it = options.find(key);
  return it == options.end() ? fallback : it->second;
}
}  // namespace

bool Engine::execute(const string& command, const map<string, string>& options,
                     vector<string>& lines) {
  if (command == "INIT") {
    handleInit(options, lines);
  } else if (command == "MOVE") {
    handleMove(options, lines);
  } else if (command == "UNDO") {
    handleUndo(options, lines);
  } else if (command == "STATUS") {
    handleStatus(options, lines);
  } else if (command == "SCORE") {
    handleScore(options, lines);
  } else if (command == "LEADERBOARD") {
    handleLeaderboard(options, lines);
  } else if (command == "EXIT" || command == "QUIT") {
    handleExit(options, lines);
    return true;
  } else {
    lines.push_back("ERR COMMAND");
  }
  return false;
}

void Engine::handleInit(const map<string, string>& options, vector<string>& lines) {
  requireKeys(options, {"id", "w", "h", "start", "exit"},
              {"id", "w", "h", "start", "exit", "walls", "traps", "stars"});
  const int width = static_cast<int>(parseUint(options.at("w"), 2, 12, "w"));
  const int height = static_cast<int>(parseUint(options.at("h"), 2, 12, "h"));
  const Coord start = parseCoord(options.at("start"));
  const Coord exit = parseCoord(options.at("exit"));
  const vector<Coord> walls = parseCoordList(optionOr(options, "walls", ""));
  const vector<Coord> traps = parseCoordList(optionOr(options, "traps", ""));
  const vector<Coord> stars = parseCoordList(optionOr(options, "stars", ""));
  const Level level = buildLevel(options.at("id"), width, height, start, exit,
                                 walls, traps, stars);
  registry.start(level);
  journal.reset();
  lines.push_back("INIT id=" + level.id + " w=" + std::to_string(width) +
                  " h=" + std::to_string(height) + " start=" + coordText(start) +
                  " exit=" + coordText(exit) + " stars=" + std::to_string(level.starCount()) +
                  " status=ACTIVE");
}

void Engine::handleMove(const map<string, string>& options, vector<string>& lines) {
  requireKeys(options, {"dir"}, {"dir"});
  string direction = options.at("dir");
  for (char& ch : direction) {
    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
  }
  const auto dir = kDirections.find(direction);
  if (dir == kDirections.end()) {
    throw InputError("ARG");
  }
  RunState* run = registry.currentPtr();
  if (run == nullptr) {
    lines.push_back("ERR EMPTY");
    return;
  }
  if (run->status != "ACTIVE") {
    lines.push_back("ERR STATE");
    return;
  }
  const Level& level = run->level;
  const int dx = dir->second.first;
  const int dy = dir->second.second;
  int x = run->pos.x;
  int y = run->pos.y;
  vector<Coord> trail;
  string terminal;
  while (true) {
    const Coord next{x + dx, y + dy};
    if (!level.inside(next) || level.walls.count(cellOf(next)) != 0) {
      break;
    }
    x = next.x;
    y = next.y;
    trail.push_back(next);
    if (level.traps.count(cellOf(next)) != 0) {
      terminal = "TRAPPED";
      break;
    }
    if (next.x == level.exit.x && next.y == level.exit.y) {
      terminal = "CLEARED";
      break;
    }
  }
  if (trail.empty()) {
    lines.push_back("ERR BLOCKED");
    return;
  }
  journal.record("MOVE " + direction, *run);
  for (const Coord& pos : trail) {
    run->ticks += 1;
    if (level.stars.count(cellOf(pos)) != 0) {
      run->collected.insert(cellOf(pos));
    }
  }
  run->pos = trail.back();
  run->moves += 1;
  if (!terminal.empty()) {
    run->status = terminal;
    registry.finalize(*run, scoreParts(*run).score);
  }
  const Coord pos = run->pos;
  lines.push_back("MOVE dir=" + direction + " steps=" + std::to_string(trail.size()) +
                  " ticks=" + std::to_string(run->ticks) + " pos=" + coordText(pos) +
                  " stars=" + std::to_string(run->collected.size()) + "/" +
                  std::to_string(level.starCount()) + " status=" + run->status);
}

void Engine::handleUndo(const map<string, string>& options, vector<string>& lines) {
  requireKeys(options, {}, {"steps"});
  const int requested = static_cast<int>(parseUint(optionOr(options, "steps", "1"), 1, 50, "steps"));
  RunState* run = registry.currentPtr();
  if (run == nullptr || journal.size() == 0) {
    lines.push_back("ERR EMPTY");
    return;
  }
  if (run->finalized) {
    registry.revoke(run->runId);
  }
  const int actual = journal.undo(*run, requested);
  lines.push_back("UNDO requested=" + std::to_string(requested) +
                  " restored=" + std::to_string(actual) +
                  " ticks=" + std::to_string(run->ticks) + " status=" + run->status);
}

void Engine::handleStatus(const map<string, string>& options, vector<string>& lines) {
  requireKeys(options, {}, {});
  RunState* run = registry.currentPtr();
  if (run == nullptr) {
    lines.push_back("ERR EMPTY");
    return;
  }
  const ScoreParts parts = scoreParts(*run);
  const Level& level = run->level;
  lines.push_back("STATE id=" + level.id + " status=" + run->status + " pos=" + coordText(run->pos) +
                  " exit=" + coordText(level.exit) + " ticks=" + std::to_string(run->ticks) +
                  " moves=" + std::to_string(run->moves) + " stars=" +
                  std::to_string(run->collected.size()) + "/" + std::to_string(level.starCount()) +
                  " undo=" + std::to_string(journal.size()) + " score=" + std::to_string(parts.score));
}

void Engine::handleScore(const map<string, string>& options, vector<string>& lines) {
  requireKeys(options, {}, {});
  RunState* run = registry.currentPtr();
  if (run == nullptr) {
    lines.push_back("ERR EMPTY");
    return;
  }
  const ScoreParts parts = scoreParts(*run);
  lines.push_back("SCORE id=" + run->level.id + " status=" + run->status +
                  " score=" + std::to_string(parts.score) + " base=" + std::to_string(parts.base) +
                  " efficiency=" + std::to_string(parts.efficiency) +
                  " completion=" + std::to_string(parts.completion) +
                  " penalty=" + std::to_string(parts.penalty));
}

void Engine::handleLeaderboard(const map<string, string>& options, vector<string>& lines) {
  requireKeys(options, {}, {"top", "min", "max"});
  const int top = static_cast<int>(parseUint(optionOr(options, "top", "5"), 1, 20, "top"));
  const i64 minimum = parseUint(optionOr(options, "min", "0"), 0, 1000000, "min");
  const i64 maximum = parseUint(optionOr(options, "max", "1000000"), 0, 1000000, "max");
  if (minimum > maximum) {
    throw InputError("ARG");
  }
  const vector<Record> rows = filterAndRank(registry.records, top, minimum, maximum);
  lines.push_back("LEADERBOARD results=" + std::to_string(rows.size()));
  for (size_t index = 0; index < rows.size(); ++index) {
    lines.push_back(formatRow(static_cast<int>(index) + 1, rows[index]));
  }
}

void Engine::handleExit(const map<string, string>& options, vector<string>& lines) {
  requireKeys(options, {}, {});
  lines.push_back("BYE");
}
