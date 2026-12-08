#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kDatasetKeys = {"id", "target", "k"};
const vector<string> kAddKeys = {"id", "row", "label"};
const vector<string> kIdKeys = {"id"};
const vector<string> kPredictKeys = {"id", "row"};

vector<string> fail(Status status) {
  return vector<string>{errLine(status)};
}

string upper(string text) {
  for (char &ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  return text;
}

vector<string> dispatch(const vector<string> &tokens, OperationEngine &engine, bool &stop) {
  stop = false;
  string verb = upper(tokens[0]);
  if (verb == "EXIT" || verb == "QUIT") {
    stop = true;
    return vector<string>();
  }
  vector<string> tail(tokens.begin() + 1, tokens.end());
  vector<pair<string, string>> pairs;
  if (!splitPairs(tail, pairs)) return fail(Status::Syntax);

  if (verb == "DATASET") {
    if (!hasExactKeys(pairs, kDatasetKeys)) return fail(Status::Syntax);
    string ident = valueOf(pairs, "id");
    string target = valueOf(pairs, "target");
    i64 k = 0;
    bool okId = validIdent(ident, 16);
    bool okTarget = validIdent(target, 12);
    bool okK = parseIntStrict(valueOf(pairs, "k"), 1, 15, k);
    if (!okId || !okTarget || !okK) return fail(Status::BadArg);
    return engine.create(ident, target, static_cast<int>(k));
  }
  if (verb == "ADD") {
    if (!hasExactKeys(pairs, kAddKeys)) return fail(Status::Syntax);
    string ident = valueOf(pairs, "id");
    vector<i64> feats;
    bool rowOk = parseRow(valueOf(pairs, "row"), feats);
    i64 label = 0;
    bool labelOk = parseIntStrict(valueOf(pairs, "label"), -1000, 1000, label);
    if (!validIdent(ident, 16)) return fail(Status::BadArg);
    return engine.add(ident, rowOk, feats, labelOk, label);
  }
  if (verb == "TRAIN" || verb == "EVAL" || verb == "UNDO") {
    if (!hasExactKeys(pairs, kIdKeys)) return fail(Status::Syntax);
    string ident = valueOf(pairs, "id");
    if (!validIdent(ident, 16)) return fail(Status::BadArg);
    if (verb == "TRAIN") return engine.train(ident);
    if (verb == "EVAL") return engine.evaluate(ident);
    return engine.undo(ident);
  }
  if (verb == "PREDICT") {
    if (!hasExactKeys(pairs, kPredictKeys)) return fail(Status::Syntax);
    string ident = valueOf(pairs, "id");
    vector<i64> feats;
    bool rowOk = parseRow(valueOf(pairs, "row"), feats);
    if (!validIdent(ident, 16)) return fail(Status::BadArg);
    return engine.predict(ident, rowOk, feats);
  }
  if (verb == "REPORT") {
    if (!pairs.empty()) return fail(Status::Syntax);
    return engine.report();
  }
  return fail(Status::Syntax);
}

}  // namespace

int main() {
  Registry registry;
  Journal journal;
  OperationEngine engine(registry, journal);
  string line;
  while (std::getline(std::cin, line)) {
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == string::npos) continue;
    size_t end = line.find_last_not_of(" \t\r\n");
    string clean = line.substr(start, end - start + 1);
    vector<string> tokens = tokenize(clean);
    if (tokens.empty()) continue;
    bool stop = false;
    vector<string> lines = dispatch(tokens, engine, stop);
    for (const string &out : lines) std::cout << out << '\n';
    if (stop) break;
  }
  return 0;
}
