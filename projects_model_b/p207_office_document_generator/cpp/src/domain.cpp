#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kKinds = {"LETTER", "MEMO", "REPORT", "SLIDES"};
const vector<string> kStyles = {"BASIC", "PRO", "POLISHED"};
const i64 kAlertScore = 2000;

i64 bonusFor(const string &style) {
  if (style == "PRO") {
    return 250;
  }
  if (style == "POLISHED") {
    return 500;
  }
  return 0;
}

i64 decodeNumber(const string &text) {
  i64 value = 0;
  for (char ch : text) {
    value = value * 10 + (ch - '0');
  }
  return value;
}

vector<string> splitBy(const string &text, char sep) {
  vector<string> parts;
  string current;
  for (char ch : text) {
    if (ch == sep) {
      parts.push_back(current);
      current.clear();
    } else {
      current.push_back(ch);
    }
  }
  parts.push_back(current);
  return parts;
}

}  // namespace

bool engine::validKind(const string &kind) {
  return find(kKinds.begin(), kKinds.end(), kind) != kKinds.end();
}

bool engine::validStyle(const string &style) {
  return find(kStyles.begin(), kStyles.end(), style) != kStyles.end();
}

i64 engine::docScore(const Document &doc) {
  return doc.words * 3 + doc.tables * 150 + doc.images * 120 + bonusFor(doc.style);
}

bool engine::needsAlert(const Document &doc) {
  return docScore(doc) >= kAlertScore;
}

string engine::encodeSnapshot(i64 version, const vector<Document> &docs) {
  vector<Document> ordered = docs;
  sort(ordered.begin(), ordered.end(),
       [](const Document &left, const Document &right) { return left.id < right.id; });
  string out = "v" + to_string(version);
  for (const Document &doc : ordered) {
    out += ";" + doc.id + "|" + doc.kind + "|" + doc.style + "|" +
           to_string(doc.words) + "|" + to_string(doc.tables) + "|" +
           to_string(doc.images) + "|" + to_string(doc.created) + "|" +
           to_string(doc.updated);
  }
  return out;
}

ReplayResult engine::decodeSnapshot(const string &text) {
  ReplayResult result;
  vector<string> chunks = splitBy(text, ';');
  result.version = decodeNumber(chunks[0].substr(1));
  for (size_t index = 1; index < chunks.size(); ++index) {
    vector<string> fields = splitBy(chunks[index], '|');
    Document doc;
    doc.id = fields[0];
    doc.kind = fields[1];
    doc.style = fields[2];
    doc.words = decodeNumber(fields[3]);
    doc.tables = decodeNumber(fields[4]);
    doc.images = decodeNumber(fields[5]);
    doc.created = decodeNumber(fields[6]);
    doc.updated = decodeNumber(fields[7]);
    result.docs[doc.id] = doc;
  }
  return result;
}
