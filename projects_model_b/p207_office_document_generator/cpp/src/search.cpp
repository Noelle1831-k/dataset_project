#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool matches(const Document &doc, bool hasKind, const string &kind,
             bool hasStyle, const string &style, bool hasMin, i64 minWords) {
  if (hasKind && doc.kind != kind) {
    return false;
  }
  if (hasStyle && doc.style != style) {
    return false;
  }
  if (hasMin && doc.words < minWords) {
    return false;
  }
  return true;
}

}  // namespace

vector<string> engine::applyFilter(const Registry &registry,
                                   const vector<string> &args) {
  auto pairs = parsePairs(args, {"kind", "style", "minwords"});
  bool hasKind = pairs.count("kind") != 0;
  bool hasStyle = pairs.count("style") != 0;
  bool hasMin = pairs.count("minwords") != 0;
  string kind = hasKind ? pairs.at("kind") : string();
  string style = hasStyle ? pairs.at("style") : string();
  i64 minWords = 0;
  if (hasMin) {
    minWords = parseIntStrict(pairs.at("minwords"), 0, 100000);
  }
  vector<string> lines;
  for (const Document &doc : registry.all()) {
    if (matches(doc, hasKind, kind, hasStyle, style, hasMin, minWords)) {
      lines.push_back("DOC id=" + doc.id + " score=" + to_string(docScore(doc)));
    }
  }
  vector<string> out = {"OK filter count=" + to_string(lines.size())};
  out.insert(out.end(), lines.begin(), lines.end());
  return out;
}

vector<string> engine::applyRank(const Registry &registry,
                                 const vector<string> &args) {
  auto pairs = parsePairs(args, {"k"});
  i64 limit = 5;
  if (pairs.count("k") != 0) {
    limit = parseIntStrict(pairs.at("k"), 1, 100);
  }
  vector<Document> ordered = registry.all();
  sort(ordered.begin(), ordered.end(), [](const Document &left, const Document &right) {
    i64 leftScore = docScore(left);
    i64 rightScore = docScore(right);
    if (leftScore != rightScore) {
      return leftScore > rightScore;
    }
    return left.id < right.id;
  });
  vector<string> lines;
  size_t take = static_cast<size_t>(limit);
  if (take > ordered.size()) {
    take = ordered.size();
  }
  for (size_t index = 0; index < take; ++index) {
    const Document &doc = ordered[index];
    lines.push_back("RANK " + to_string(index + 1) + " id=" + doc.id +
                    " score=" + to_string(docScore(doc)));
  }
  lines.push_back("OK rank count=" + to_string(take));
  return lines;
}
