#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> &filterKeys() {
  static const vector<string> keys{"cat", "minheat", "sent", "sentv", "order", "limit"};
  return keys;
}

const vector<string> &boardKeys() {
  static const vector<string> keys{"k", "cat"};
  return keys;
}

vector<string> errorLine(Status status) {
  return vector<string>{"ERR " + string(statusCode(status))};
}

bool knownKey(const string &key, const vector<string> &allowed) {
  for (const string &item : allowed) {
    if (item == key) return true;
  }
  return false;
}

bool matchesSent(i64 value, const string &op, i64 target) {
  if (op == "lt") return value < target;
  if (op == "le") return value <= target;
  if (op == "eq") return value == target;
  if (op == "ne") return value != target;
  if (op == "ge") return value >= target;
  return value > target;
}

}  // namespace

vector<Article> engine::srchSort(vector<Article> pool, const string &order) {
  string mode = order;
  bool valid = false;
  for (const string &item : orderList()) {
    if (item == mode) valid = true;
  }
  if (!valid) mode = "heat";
  sort(pool.begin(), pool.end(), [&mode](const Article &a, const Article &b) {
    if (mode == "id") return a.hid < b.hid;
    if (mode == "reads") {
      if (a.reads != b.reads) return a.reads > b.reads;
      if (a.heat() != b.heat()) return a.heat() > b.heat();
      return a.hid < b.hid;
    }
    if (mode == "sent") {
      if (a.sent != b.sent) return a.sent > b.sent;
      if (a.reads != b.reads) return a.reads > b.reads;
      return a.hid < b.hid;
    }
    if (a.heat() != b.heat()) return a.heat() > b.heat();
    if (a.reads != b.reads) return a.reads > b.reads;
    return a.hid < b.hid;
  });
  return pool;
}

SearchEngine::SearchEngine(Registry &registry) : registry_(registry) {}

vector<string> SearchEngine::filterCmd(const FieldMap &fields) const {
  for (const auto &kv : fields) {
    if (!knownKey(kv.first, filterKeys())) return errorLine(Status::BadArg);
  }
  string cat;
  bool useCat = hasField(fields, "cat");
  if (useCat && lexCategory(fields.at("cat"), cat) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  i64 minheat = 0;
  if (hasField(fields, "minheat") &&
      lexBounded(fields.at("minheat"), 0, MINHEAT_MAX, minheat) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  string order = "heat";
  if (hasField(fields, "order") &&
      lexChoice(fields.at("order"), orderList(), order) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  i64 limit = 0;
  if (hasField(fields, "limit") &&
      lexBounded(fields.at("limit"), 0, LIMIT_MAX, limit) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  bool useSent = hasField(fields, "sent");
  string op = "eq";
  i64 target = 0;
  if (useSent) {
    if (lexChoice(fields.at("sent"), sentOpList(), op) != Status::Ok) {
      return errorLine(Status::BadArg);
    }
    if (!hasField(fields, "sentv")) return errorLine(Status::Syntax);
    if (lexBounded(fields.at("sentv"), SENT_MIN, SENT_MAX, target) != Status::Ok) {
      return errorLine(Status::BadArg);
    }
  } else if (hasField(fields, "sentv")) {
    return errorLine(Status::Syntax);
  }
  vector<Article> rows;
  for (const Article &article : registry_.all()) {
    if (useCat && article.cat != cat) continue;
    if (article.heat() < minheat) continue;
    if (useSent && !matchesSent(article.sent, op, target)) continue;
    rows.push_back(article);
  }
  vector<Article> ordered = srchSort(rows, order);
  if (limit > 0 && static_cast<i64>(ordered.size()) > limit) {
    ordered.resize(static_cast<size_t>(limit));
  }
  vector<string> lines{"MARK " + to_string(static_cast<i64>(ordered.size()))};
  for (const Article &article : ordered) lines.push_back("ROW " + article.row());
  return lines;
}

vector<string> SearchEngine::leaderboardCmd(const FieldMap &fields) const {
  for (const auto &kv : fields) {
    if (!knownKey(kv.first, boardKeys())) return errorLine(Status::BadArg);
  }
  i64 k = 10;
  if (hasField(fields, "k") && lexBounded(fields.at("k"), 1, K_MAX, k) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  string cat;
  bool useCat = hasField(fields, "cat");
  if (useCat && lexCategory(fields.at("cat"), cat) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  vector<Article> ranked = srchSort(registry_.byCategory(cat, useCat), "heat");
  if (static_cast<i64>(ranked.size()) > k) ranked.resize(static_cast<size_t>(k));
  vector<string> lines{"BOARD " + to_string(static_cast<i64>(ranked.size()))};
  i64 rank = 0;
  for (const Article &article : ranked) {
    rank += 1;
    lines.push_back("TOP " + to_string(rank) + " " + article.hid + " " +
                    to_string(article.heat()) + " " + to_string(article.reads));
  }
  return lines;
}
