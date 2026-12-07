#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> &registerKeys() {
  static const vector<string> keys{"id", "cat", "sent", "reads", "shares"};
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

}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::alerts(const Article &article) const {
  vector<string> lines;
  if (article.heat() >= ALERT_THRESHOLD) {
    lines.push_back("ALERT HOT " + article.hid + " " + to_string(article.heat()));
  }
  return lines;
}

vector<string> OperationEngine::registerCmd(const FieldMap &fields) {
  for (const auto &kv : fields) {
    if (!knownKey(kv.first, registerKeys())) return errorLine(Status::BadArg);
  }
  if (lexRequire(fields, registerKeys()) != Status::Ok) return errorLine(Status::Syntax);
  string cat;
  if (lexCategory(fields.at("cat"), cat) != Status::Ok) return errorLine(Status::BadArg);
  i64 sent = 0;
  if (lexBounded(fields.at("sent"), SENT_MIN, SENT_MAX, sent) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  i64 reads = 0;
  if (lexBounded(fields.at("reads"), 0, READS_MAX, reads) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  i64 shares = 0;
  if (lexBounded(fields.at("shares"), 0, SHARES_MAX, shares) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  Article article;
  if (buildArticle(fields.at("id"), cat, sent, reads, shares, article) != Status::Ok) {
    return errorLine(Status::BadArg);
  }
  if (!registry_.add(article)) return errorLine(Status::DupId);
  journal_.recordRegister(article);
  vector<string> lines{"OK REGISTERED " + article.hid + " heat=" + to_string(article.heat())};
  for (const string &alert : alerts(article)) lines.push_back(alert);
  return lines;
}

vector<string> OperationEngine::updateCmd(const FieldMap &fields) {
  for (const auto &kv : fields) {
    if (!knownKey(kv.first, registerKeys())) return errorLine(Status::BadArg);
  }
  if (!hasField(fields, "id")) return errorLine(Status::Syntax);
  Article *article = registry_.findMutable(fields.at("id"));
  if (article == nullptr) return errorLine(Status::NotFound);
  Article next = *article;
  if (hasField(fields, "cat")) {
    string cat;
    if (lexCategory(fields.at("cat"), cat) != Status::Ok) return errorLine(Status::BadArg);
    next.cat = cat;
  }
  if (hasField(fields, "sent")) {
    i64 sent = 0;
    if (lexBounded(fields.at("sent"), SENT_MIN, SENT_MAX, sent) != Status::Ok) {
      return errorLine(Status::BadArg);
    }
    next.sent = sent;
  }
  if (hasField(fields, "reads")) {
    i64 reads = 0;
    if (lexBounded(fields.at("reads"), 0, READS_MAX, reads) != Status::Ok) {
      return errorLine(Status::BadArg);
    }
    next.reads = reads;
  }
  if (hasField(fields, "shares")) {
    i64 shares = 0;
    if (lexBounded(fields.at("shares"), 0, SHARES_MAX, shares) != Status::Ok) {
      return errorLine(Status::BadArg);
    }
    next.shares = shares;
  }
  if (!validBounds(next.sent, next.reads, next.shares)) return errorLine(Status::BadArg);
  Article before = *article;
  article->cat = next.cat;
  article->sent = next.sent;
  article->reads = next.reads;
  article->shares = next.shares;
  journal_.recordUpdate(*article, before);
  vector<string> lines{"OK UPDATED " + article->hid + " heat=" + to_string(article->heat())};
  for (const string &alert : alerts(*article)) lines.push_back(alert);
  return lines;
}

vector<string> OperationEngine::removeCmd(const FieldMap &fields) {
  for (const auto &kv : fields) {
    if (kv.first != "id") return errorLine(Status::BadArg);
  }
  if (!hasField(fields, "id")) return errorLine(Status::Syntax);
  const Article *article = registry_.find(fields.at("id"));
  if (article == nullptr) return errorLine(Status::NotFound);
  Article snapshot = *article;
  registry_.erase(fields.at("id"));
  journal_.recordRemove(snapshot);
  return vector<string>{"OK REMOVED " + snapshot.hid};
}

void OperationEngine::undo(const JournalEntry &entry) {
  if (entry.kind == "reg") {
    registry_.erase(entry.hid);
    return;
  }
  if (entry.kind == "upd") {
    Article *article = registry_.findMutable(entry.hid);
    if (article != nullptr) article->restore(entry.before);
    return;
  }
  if (entry.kind == "rem") {
    if (!registry_.contains(entry.hid)) registry_.forceAdd(entry.before);
  }
}

vector<string> OperationEngine::rollbackCmd(const FieldMap &fields) {
  for (const auto &kv : fields) {
    if (kv.first != "n") return errorLine(Status::BadArg);
  }
  i64 n = 1;
  if (hasField(fields, "n")) {
    if (lexBounded(fields.at("n"), 1, static_cast<i64>(Journal::CAP), n) != Status::Ok) {
      return errorLine(Status::BadArg);
    }
  }
  Status hint = journal_.replayHint(n);
  if (hint != Status::Ok) return errorLine(hint);
  i64 applied = 0;
  while (applied < n) {
    JournalEntry entry;
    if (!journal_.pop(entry)) break;
    undo(entry);
    applied += 1;
  }
  return vector<string>{"OK ROLLBACK " + to_string(applied) + " depth=" +
                        to_string(static_cast<i64>(journal_.depth()))};
}
