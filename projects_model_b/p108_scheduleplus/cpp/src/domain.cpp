#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::code_text(Status value) {
  switch (value) {
    case Status::Ok:
      return "OK";
    case Status::BadArg:
      return "BAD_ARG";
    case Status::NotFound:
      return "NOT_FOUND";
    case Status::Empty:
      return "EMPTY";
    case Status::Syntax:
      return "SYNTAX";
    case Status::Unknown:
      return "UNKNOWN_CMD";
    case Status::Duplicate:
      return "DUP_ID";
    case Status::Range:
      return "RANGE";
  }
  return "BAD_ARG";
}

Flow Task::flow_state() const {
  if (progress >= 100) {
    return Flow::Done;
  }
  if (progress > 0) {
    return Flow::Active;
  }
  return Flow::Pending;
}

string Task::flow_name() const {
  const Flow state = flow_state();
  if (state == Flow::Done) {
    return "done";
  }
  if (state == Flow::Active) {
    return "active";
  }
  return "pending";
}

string Task::render() const {
  ostringstream out;
  out << "TASK id=" << id << " title=" << title << " dur=" << dur
      << " pri=" << pri << " start=" << start << " progress=" << progress
      << " tag=" << tag << " status=" << flow_name();
  return out.str();
}

bool PairMap::has(const string &key) const {
  for (const auto &item : items) {
    if (item.first == key) {
      return true;
    }
  }
  return false;
}

string PairMap::get(const string &key) const {
  for (const auto &item : items) {
    if (item.first == key) {
      return item.second;
    }
  }
  return string();
}

void PairMap::put(const string &key, const string &value) {
  items.emplace_back(key, value);
}
