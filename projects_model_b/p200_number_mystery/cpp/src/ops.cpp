#include "common.hpp"

using namespace std;
using namespace engine;

void Engine::record(const string& action) {
  journal.push(registry.snapshot(passes, action));
}

Status Engine::init(i64 level_value, const string& mode_value) {
  const string canonical = normalize_mode(mode_value);
  if (canonical.empty() || level_value < LEVEL_MIN || level_value > LEVEL_MAX) {
    return Status::Bounds;
  }
  registry.clear();
  journal.clear();
  initialized = true;
  level = level_value;
  mode = canonical;
  target = target_for(level);
  passes = 0;
  revision = 1;
  return Status::Ok;
}

Status Engine::add(i64 value, Entry& created) {
  if (!initialized) {
    return Status::State;
  }
  if (value < VALUE_MIN || value > VALUE_MAX) {
    return Status::Bounds;
  }
  record("ADD");
  Entry* entity = registry.add(value);
  if (entity == nullptr) {
    Snapshot discarded;
    journal.pop(discarded);
    return Status::Full;
  }
  revision += 1;
  created = *entity;
  return Status::Ok;
}

Status Engine::step(i64 n, StepReport& report) {
  if (!initialized) {
    return Status::State;
  }
  if (registry.count() == 0) {
    return Status::Empty;
  }
  record("STEP");
  for (Entry& entry : registry.items) {
    entry.value = apply_rule(entry.value, level, mode);
  }
  passes += n;
  revision += 1;
  report.n = n;
  report.passes = passes;
  report.count = static_cast<i64>(registry.count());
  report.matched = registry.value_count(target);
  report.sum = registry.total();
  return Status::Ok;
}

Status Engine::undo(i64 n, UndoReport& report) {
  if (!initialized) {
    return Status::State;
  }
  if (journal.count() == 0) {
    return Status::Empty;
  }
  i64 actual = 0;
  while (actual < n) {
    Snapshot snapshot;
    if (!journal.pop(snapshot)) {
      break;
    }
    registry.restore(snapshot);
    passes = snapshot.passes;
    actual += 1;
  }
  revision += 1;
  report.n = actual;
  report.count = static_cast<i64>(registry.count());
  report.passes = passes;
  report.revision = revision;
  return Status::Ok;
}

bool Engine::alert_for(i64 matched, i64 count) const {
  return count > 0 && matched >= (count + 1) / 2;
}
