#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const char *OPS[] = {"eq", "ne", "lt", "le", "gt", "ge"};
const char *KEYS[] = {"status", "tag", "title", "pri", "dur", "start", "progress"};

bool numeric_bounds(const string &key, int &low, int &high) {
  if (key == "pri") {
    low = 0;
    high = 100;
    return true;
  }
  if (key == "dur") {
    low = 1;
    high = 600;
    return true;
  }
  if (key == "start") {
    low = 0;
    high = 10080;
    return true;
  }
  if (key == "progress") {
    low = 0;
    high = 100;
    return true;
  }
  return false;
}

bool compare_int(i64 left, i64 right, const string &op) {
  if (op == "eq") {
    return left == right;
  }
  if (op == "ne") {
    return left != right;
  }
  if (op == "lt") {
    return left < right;
  }
  if (op == "le") {
    return left <= right;
  }
  if (op == "gt") {
    return left > right;
  }
  return left >= right;
}

bool compare_text(const string &left, const string &right, const string &op) {
  if (op == "eq") {
    return left == right;
  }
  if (op == "ne") {
    return left != right;
  }
  if (op == "lt") {
    return left < right;
  }
  if (op == "le") {
    return left <= right;
  }
  if (op == "gt") {
    return left > right;
  }
  return left >= right;
}

i64 field_int(const Task &task, const string &key) {
  if (key == "pri") {
    return task.pri;
  }
  if (key == "dur") {
    return task.dur;
  }
  if (key == "start") {
    return task.start;
  }
  return task.progress;
}

string field_text(const Task &task, const string &key) {
  if (key == "status") {
    return task.flow_name();
  }
  return key == "tag" ? task.tag : task.title;
}

bool key_supported(const string &key) {
  for (const char *candidate : KEYS) {
    if (key == candidate) {
      return true;
    }
  }
  return false;
}

bool op_supported(const string &op) {
  for (const char *candidate : OPS) {
    if (op == candidate) {
      return true;
    }
  }
  return false;
}

}  // namespace

vector<string> engine::srch_filter(const Registry &registry, const PairMap &pairs) {
  for (const char *name : {"key", "op", "val"}) {
    if (!pairs.has(name)) {
      throw Failure{Status::BadArg};
    }
  }
  const string key = pairs.get("key");
  const string op = pairs.get("op");
  const string raw = pairs.get("val");
  if (!key_supported(key) || !op_supported(op)) {
    throw Failure{Status::BadArg};
  }
  int low = 0;
  int high = 0;
  const bool numeric = numeric_bounds(key, low, high);
  i64 number = 0;
  string text;
  if (numeric) {
    number = lex_integer(raw, low, high);
  } else if (key == "status") {
    if (raw != "pending" && raw != "active" && raw != "done") {
      throw Failure{Status::BadArg};
    }
    text = raw;
  } else {
    if (!lex_label(raw, 24)) {
      throw Failure{Status::BadArg};
    }
    text = raw;
  }
  vector<Task> hits;
  for (const Task &task : registry.ranked()) {
    const bool match = numeric
        ? compare_int(field_int(task, key), number, op)
        : compare_text(field_text(task, key), text, op);
    if (match) {
      hits.push_back(task);
    }
  }
  vector<string> lines;
  lines.push_back("FILTER " + to_string(hits.size()));
  for (const Task &task : hits) {
    lines.push_back("ROW " + task.id + " " + task.flow_name() + " " +
                    to_string(task.pri) + " " + to_string(task.dur));
  }
  return lines;
}

vector<string> engine::srch_plan(const Registry &registry) {
  struct Slot {
    int begin;
    string id;
    int finish;
  };
  i64 planned = 0;
  int cursor = 0;
  vector<Slot> slots;
  for (const Task &task : registry.ranked()) {
    if (task.flow_state() == Flow::Done) {
      continue;
    }
    const int begin = cursor > task.start ? cursor : task.start;
    const int finish = begin + task.dur;
    slots.push_back(Slot{begin, task.id, finish});
    cursor = finish;
    planned += task.dur;
  }
  sort(slots.begin(), slots.end(), [](const Slot &left, const Slot &right) {
    if (left.begin != right.begin) {
      return left.begin < right.begin;
    }
    return left.id < right.id;
  });
  const i64 rate = cursor == 0 ? 0 : (planned * 10000) / cursor;
  vector<string> lines;
  lines.push_back("PLAN " + to_string(slots.size()) + " " + to_string(cursor) + " " +
                  to_string(rate));
  for (const Slot &slot : slots) {
    lines.push_back("SLOT " + slot.id + " " + to_string(slot.begin) + " " +
                    to_string(slot.finish));
  }
  return lines;
}
