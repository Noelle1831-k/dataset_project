#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kCreateKeys = {"id", "kind", "style", "words", "tables", "images"};
const vector<string> kUpdateKeys = {"id", "field", "value"};
const vector<string> kUpdateFields = {"words", "tables", "images", "style"};

bool exactKeys(const unordered_map<string, string> &pairs,
               const vector<string> &keys) {
  if (pairs.size() != keys.size()) {
    return false;
  }
  for (const string &key : keys) {
    if (pairs.count(key) == 0) {
      return false;
    }
  }
  return true;
}

void requireExact(const unordered_map<string, string> &pairs,
                  const vector<string> &keys) {
  if (!exactKeys(pairs, keys)) {
    throw CliError{Status::Syntax};
  }
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::create(const vector<string> &args) {
  auto pairs = parsePairs(args, kCreateKeys);
  requireExact(pairs, kCreateKeys);
  string id = parseId(requireKey(pairs, "id"));
  string kind = requireKey(pairs, "kind");
  string style = requireKey(pairs, "style");
  if (!validKind(kind) || !validStyle(style)) {
    throw CliError{Status::BadArg};
  }
  i64 words = parseIntStrict(requireKey(pairs, "words"), 0, 100000);
  i64 tables = parseIntStrict(requireKey(pairs, "tables"), 0, 1000);
  i64 images = parseIntStrict(requireKey(pairs, "images"), 0, 1000);
  if (registry_.exists(id)) {
    throw CliError{Status::Exists};
  }
  journal_.record(registry_.snapshot());
  i64 version = registry_.bump();
  Document doc;
  doc.id = id;
  doc.kind = kind;
  doc.style = style;
  doc.words = words;
  doc.tables = tables;
  doc.images = images;
  doc.created = version;
  doc.updated = version;
  registry_.insert(doc);
  vector<string> lines = {"OK created id=" + id + " score=" + to_string(docScore(doc))};
  if (needsAlert(doc)) {
    lines.push_back("ALERT high_complexity");
  }
  return lines;
}

vector<string> OperationEngine::update(const vector<string> &args) {
  auto pairs = parsePairs(args, kUpdateKeys);
  requireExact(pairs, kUpdateKeys);
  string id = parseId(requireKey(pairs, "id"));
  string field = requireKey(pairs, "field");
  if (find(kUpdateFields.begin(), kUpdateFields.end(), field) == kUpdateFields.end()) {
    throw CliError{Status::BadArg};
  }
  const Document *found = registry_.find(id);
  if (found == nullptr) {
    throw CliError{Status::NotFound};
  }
  Document doc = *found;
  string rendered;
  if (field == "style") {
    string style = requireKey(pairs, "value");
    if (!validStyle(style)) {
      throw CliError{Status::BadArg};
    }
    doc.style = style;
    rendered = style;
  } else if (field == "words") {
    i64 value = parseIntStrict(requireKey(pairs, "value"), 0, 100000);
    doc.words = value;
    rendered = to_string(value);
  } else if (field == "tables") {
    i64 value = parseIntStrict(requireKey(pairs, "value"), 0, 1000);
    doc.tables = value;
    rendered = to_string(value);
  } else {
    i64 value = parseIntStrict(requireKey(pairs, "value"), 0, 1000);
    doc.images = value;
    rendered = to_string(value);
  }
  journal_.record(registry_.snapshot());
  doc.updated = registry_.bump();
  registry_.insert(doc);
  vector<string> lines = {
      "OK updated id=" + id + " " + field + "=" + rendered +
      " score=" + to_string(docScore(doc)),
  };
  if (needsAlert(doc)) {
    lines.push_back("ALERT high_complexity");
  }
  return lines;
}

vector<string> OperationEngine::remove(const vector<string> &args) {
  auto pairs = parsePairs(args, {"id"});
  requireExact(pairs, {"id"});
  string id = parseId(requireKey(pairs, "id"));
  if (!registry_.exists(id)) {
    throw CliError{Status::NotFound};
  }
  journal_.record(registry_.snapshot());
  registry_.bump();
  registry_.remove(id);
  return {"OK removed id=" + id};
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
  auto pairs = parsePairs(args, {"steps"});
  requireExact(pairs, {"steps"});
  i64 steps = parseIntStrict(requireKey(pairs, "steps"), 1, 100);
  ReplayResult state;
  if (!journal_.replay(static_cast<size_t>(steps), state)) {
    throw CliError{Status::Empty};
  }
  registry_.restore(state.version, state.docs);
  return {"OK rollback applied=" + to_string(state.applied) +
          " version=" + to_string(state.version)};
}

vector<string> OperationEngine::dispatch(const string &command,
                                         const vector<string> &args) {
  if (command == "CREATE") {
    return create(args);
  }
  if (command == "UPDATE") {
    return update(args);
  }
  if (command == "REMOVE") {
    return remove(args);
  }
  return rollback(args);
}
