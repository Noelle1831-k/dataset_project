#include "common.hpp"
using namespace std;
using namespace engine;

bool Level::inside(Coord p) const {
  return p.x >= 0 && p.x < w && p.y >= 0 && p.y < h;
}

int Level::starCount() const {
  return static_cast<int>(stars.size());
}

Level engine::buildLevel(const string& id, int w, int h, Coord start, Coord exit,
                         const vector<Coord>& walls, const vector<Coord>& traps,
                         const vector<Coord>& stars) {
  if (id.empty() || id.size() > 16 || id.find_first_of("=,:") != string::npos) {
    throw DomainError("level id");
  }
  if (w < 2 || w > 12 || h < 2 || h > 12) {
    throw DomainError("board size");
  }
  Level level;
  level.id = id;
  level.w = w;
  level.h = h;
  level.start = start;
  level.exit = exit;
  if (!level.inside(start) || !level.inside(exit)) {
    throw DomainError("coordinate");
  }
  if (start.x == exit.x && start.y == exit.y) {
    throw DomainError("start equals exit");
  }
  for (const Coord& p : walls) {
    level.walls.insert(cellOf(p));
  }
  for (const Coord& p : traps) {
    level.traps.insert(cellOf(p));
  }
  for (const Coord& p : stars) {
    level.stars.insert(cellOf(p));
  }
  if (level.walls.size() != walls.size() || level.traps.size() != traps.size()) {
    throw DomainError("duplicate wall or trap");
  }
  if (level.stars.size() != stars.size()) {
    throw DomainError("duplicate star");
  }
  for (const Coord& p : walls) {
    if (!level.inside(p)) throw DomainError("coordinate");
  }
  for (const Coord& p : traps) {
    if (!level.inside(p)) throw DomainError("coordinate");
  }
  for (const Coord& p : stars) {
    if (!level.inside(p)) throw DomainError("coordinate");
  }
  for (const Cell& cell : level.walls) {
    if (level.traps.count(cell) != 0) throw DomainError("wall trap overlap");
  }
  const Cell startCell = cellOf(start);
  const Cell exitCell = cellOf(exit);
  if (level.walls.count(startCell) != 0 || level.traps.count(startCell) != 0) {
    throw DomainError("bad start");
  }
  if (level.walls.count(exitCell) != 0 || level.traps.count(exitCell) != 0) {
    throw DomainError("bad exit");
  }
  for (const Cell& cell : level.stars) {
    if (level.walls.count(cell) != 0 || level.traps.count(cell) != 0 ||
        cell == startCell || cell == exitCell) {
      throw DomainError("bad star");
    }
  }
  return level;
}

RunState engine::newRun(const Level& level, int runId) {
  RunState run;
  run.level = level;
  run.runId = runId;
  run.pos = level.start;
  run.status = "ACTIVE";
  return run;
}

Snapshot engine::capture(const RunState& run) {
  Snapshot snap;
  snap.pos = run.pos;
  snap.status = run.status;
  snap.ticks = run.ticks;
  snap.moves = run.moves;
  snap.collected = run.collected;
  snap.finalized = run.finalized;
  return snap;
}

void engine::restore(RunState& run, const Snapshot& snap) {
  run.pos = snap.pos;
  run.status = snap.status;
  run.ticks = snap.ticks;
  run.moves = snap.moves;
  run.collected = snap.collected;
  run.finalized = snap.finalized;
}
