#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool validScope(const string &scope) {
  return scope == "all" || scope == "active" || scope == "ko";
}

bool validSort(const string &sortKey) {
  return sortKey == "id" || sortKey == "score" || sortKey == "hp";
}

vector<Fighter> selectScope(const vector<Fighter> &fighters, const string &scope) {
  if (scope == "all") return fighters;
  vector<Fighter> selected;
  for (const Fighter &fighter : fighters) {
    if (fighter.status == scope) selected.push_back(fighter);
  }
  return selected;
}

void orderFighters(vector<Fighter> &fighters, const string &sortKey) {
  if (sortKey == "score") {
    sort(fighters.begin(), fighters.end(), [](const Fighter &left, const Fighter &right) {
      if (left.score != right.score) return left.score > right.score;
      return left.id < right.id;
    });
  } else if (sortKey == "hp") {
    sort(fighters.begin(), fighters.end(), [](const Fighter &left, const Fighter &right) {
      if (left.hp != right.hp) return left.hp > right.hp;
      return left.id < right.id;
    });
  } else {
    sort(fighters.begin(), fighters.end(), [](const Fighter &left, const Fighter &right) {
      return left.id < right.id;
    });
  }
}
}

Status engine::srchReport(const Registry &registry,
                          const map<string, string> &args,
                          vector<string> &lines) {
  Status status = lexRequireKeys(args, {"id", "scope", "sort", "limit"}, {});
  if (status != Status::Ok) return status;
  string scope, sortKey;
  if ((status = lexReadText(args, "scope", false, "all", scope)) != Status::Ok) return status;
  if ((status = lexReadText(args, "sort", false, "id", sortKey)) != Status::Ok) return status;
  if (!validScope(scope) || !validSort(sortKey)) return Status::BadArg;
  i64 limit = 0;
  if ((status = lexReadInt(args, "limit", 1, 32, false, 32, limit)) != Status::Ok) return status;
  vector<Fighter> selected;
  if (args.count("id")) {
    if (args.count("scope") || args.count("sort") || args.count("limit")) return Status::BadArg;
    if ((status = lexValidateId(args.at("id"))) != Status::Ok) return status;
    const Fighter *one = registry.find(args.at("id"));
    if (one == nullptr) return Status::NotFound;
    selected.push_back(*one);
    scope = "id";
  } else {
    selected = selectScope(registry.all(), scope);
  }
  orderFighters(selected, sortKey);
  vector<Fighter> summarySet = selected;
  if (static_cast<i64>(selected.size()) > limit) selected.resize(static_cast<size_t>(limit));
  ostringstream header;
  header << "REPORT count=" << selected.size() << " scope=" << scope << " sort=" << sortKey;
  lines.push_back(header.str());
  for (const Fighter &fighter : selected) lines.push_back(fighter.line());
  lines.push_back(metSummaryLine(summarySet));
  return Status::Ok;
}
