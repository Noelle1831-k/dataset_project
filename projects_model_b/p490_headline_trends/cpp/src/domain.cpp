#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::statusCode(Status status) {
  switch (status) {
    case Status::Ok:
      return "OK";
    case Status::BadArg:
      return "BAD_ARG";
    case Status::NotFound:
      return "NOT_FOUND";
    case Status::Empty:
      return "EMPTY_JOURNAL";
    case Status::DupId:
      return "DUP_ID";
    case Status::Syntax:
      return "SYNTAX";
    default:
      return "UNKNOWN_CMD";
  }
}

const vector<string> &engine::categoryList() {
  static const vector<string> cats{"politics", "business", "tech",
                                   "sports", "science", "culture"};
  return cats;
}

const vector<string> &engine::sentOpList() {
  static const vector<string> ops{"lt", "le", "eq", "ne", "ge", "gt"};
  return ops;
}

const vector<string> &engine::orderList() {
  static const vector<string> orders{"heat", "reads", "sent", "id"};
  return orders;
}

bool engine::hasField(const FieldMap &fields, const string &key) {
  return fields.count(key) > 0;
}

i64 Article::heat() const {
  i64 engagement = reads + 3 * shares;
  i64 bias = 10000 + 50 * sent;
  return engagement * bias / 10000;
}

void Article::restore(const Article &snap) {
  hid = snap.hid;
  cat = snap.cat;
  sent = snap.sent;
  reads = snap.reads;
  shares = snap.shares;
}

string Article::row() const {
  char buffer[256];
  snprintf(buffer, sizeof(buffer), "%s %s %lld %lld %lld %lld", hid.c_str(), cat.c_str(),
           sent, reads, shares, heat());
  return string(buffer);
}

bool engine::validId(const string &hid) {
  if (hid.size() < 2 || hid.size() > 24) return false;
  for (size_t index = 0; index < hid.size(); index += 1) {
    unsigned char ch = static_cast<unsigned char>(hid[index]);
    bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    if (index == 0 && !alnum) return false;
    if (!alnum && ch != '-' && ch != '_') return false;
  }
  return true;
}

bool engine::validBounds(i64 sent, i64 reads, i64 shares) {
  if (sent < SENT_MIN || sent > SENT_MAX) return false;
  if (reads < 0 || reads > READS_MAX) return false;
  if (shares < 0 || shares > SHARES_MAX) return false;
  return true;
}

Status engine::buildArticle(const string &hid, const string &cat, i64 sent,
                            i64 reads, i64 shares, Article &out) {
  if (!validId(hid)) return Status::BadArg;
  bool known = false;
  for (const string &item : categoryList()) {
    if (item == cat) {
      known = true;
      break;
    }
  }
  if (!known) return Status::BadArg;
  if (!validBounds(sent, reads, shares)) return Status::BadArg;
  out.hid = hid;
  out.cat = cat;
  out.sent = sent;
  out.reads = reads;
  out.shares = shares;
  return Status::Ok;
}
