#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const int DUR_LOW = 1;
const int DUR_HIGH = 600;
const int PRI_LOW = 0;
const int PRI_HIGH = 100;
const int START_LOW = 0;
const int START_HIGH = 10080;
const int PROG_LOW = 0;
const int PROG_HIGH = 100;
const size_t TITLE_LIMIT = 24;
const size_t TAG_LIMIT = 16;

const char *MUTABLE[] = {"dur", "pri", "start", "progress", "title", "tag"};

void require_id(const PairMap &pairs) {
  if (!pairs.has("id")) {
    throw Failure{Status::BadArg};
  }
  if (!lex_id(pairs.get("id"))) {
    throw Failure{Status::BadArg};
  }
}

}  // namespace

vector<string> Operations::add(const PairMap &pairs) {
  for (const char *key : {"id", "title", "dur", "pri", "start"}) {
    if (!pairs.has(key)) {
      throw Failure{Status::BadArg};
    }
  }
  const string id = pairs.get("id");
  if (!lex_id(id)) {
    throw Failure{Status::BadArg};
  }
  const string title = pairs.get("title");
  const string tag = pairs.has("tag") ? pairs.get("tag") : "general";
  if (!lex_label(title, TITLE_LIMIT) || !lex_label(tag, TAG_LIMIT)) {
    throw Failure{Status::BadArg};
  }
  const i64 dur = lex_integer(pairs.get("dur"), DUR_LOW, DUR_HIGH);
  const i64 pri = lex_integer(pairs.get("pri"), PRI_LOW, PRI_HIGH);
  const i64 start = lex_integer(pairs.get("start"), START_LOW, START_HIGH);
  if (registry.has(id)) {
    throw Failure{Status::Duplicate};
  }
  Task task;
  task.id = id;
  task.title = title;
  task.tag = tag;
  task.dur = static_cast<int>(dur);
  task.pri = static_cast<int>(pri);
  task.start = static_cast<int>(start);
  registry.insert(task);
  journal.record("ADD", registry);
  return {"OK ADD " + id + " " + task.flow_name()};
}

vector<string> Operations::update(const PairMap &pairs) {
  require_id(pairs);
  const string id = pairs.get("id");
  const Task *current = registry.get(id);
  if (current == nullptr) {
    throw Failure{Status::NotFound};
  }
  bool changed = false;
  for (const char *key : MUTABLE) {
    if (pairs.has(key)) {
      changed = true;
    }
  }
  if (!changed) {
    throw Failure{Status::BadArg};
  }
  Task draft = *current;
  for (const char *key : MUTABLE) {
    if (!pairs.has(key)) {
      continue;
    }
    const string raw = pairs.get(key);
    if (string(key) == "title") {
      if (!lex_label(raw, TITLE_LIMIT)) {
        throw Failure{Status::BadArg};
      }
      draft.title = raw;
    } else if (string(key) == "tag") {
      if (!lex_label(raw, TAG_LIMIT)) {
        throw Failure{Status::BadArg};
      }
      draft.tag = raw;
    } else if (string(key) == "dur") {
      draft.dur = static_cast<int>(lex_integer(raw, DUR_LOW, DUR_HIGH));
    } else if (string(key) == "pri") {
      draft.pri = static_cast<int>(lex_integer(raw, PRI_LOW, PRI_HIGH));
    } else if (string(key) == "start") {
      draft.start = static_cast<int>(lex_integer(raw, START_LOW, START_HIGH));
    } else {
      draft.progress = static_cast<int>(lex_integer(raw, PROG_LOW, PROG_HIGH));
    }
  }
  registry.insert(draft);
  journal.record("UPDATE", registry);
  return {"OK UPDATE " + id + " " + draft.flow_name()};
}

vector<string> Operations::remove(const PairMap &pairs) {
  require_id(pairs);
  const string id = pairs.get("id");
  if (!registry.has(id)) {
    throw Failure{Status::NotFound};
  }
  registry.remove(id);
  journal.record("REMOVE", registry);
  return {"OK REMOVE " + id + " " + to_string(registry.count())};
}

vector<string> Operations::inspect(const PairMap &pairs) {
  require_id(pairs);
  const Task *task = registry.get(pairs.get("id"));
  if (task == nullptr) {
    throw Failure{Status::NotFound};
  }
  return {task->render()};
}

vector<string> Operations::rollback(const PairMap &pairs) {
  if (!pairs.has("n")) {
    throw Failure{Status::BadArg};
  }
  const i64 steps = lex_integer(pairs.get("n"), 1, 100000);
  if (steps > journal.depth()) {
    throw Failure{Status::Range};
  }
  const int count = journal.rollback(static_cast<int>(steps), registry);
  return {"ROLLBACK n=" + to_string(steps) + " tasks=" + to_string(count)};
}
