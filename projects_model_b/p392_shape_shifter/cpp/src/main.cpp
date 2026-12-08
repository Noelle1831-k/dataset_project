#include "common.hpp"

using namespace std;
using namespace engine;

struct DispatchResult {
  vector<string> lines;
  bool stop;
};

vector<string> run_init(Engine &engine, const vector<string> &tokens) {
  map<string, string> pairs = parse_pairs(tokens);
  check_keys(pairs, {"rows", "cols", "pattern"});
  int rows = parse_int(pairs["rows"], 1, MAX_ROWS);
  int cols = parse_int(pairs["cols"], 1, MAX_COLS);
  Puzzle puzzle = engine.initialize(rows, cols, decode_pattern(pairs["pattern"], rows, cols));
  return {"OK INIT rows=" + to_string(rows) + " cols=" + to_string(cols) +
          " slots=" + to_string(puzzle.slots())};
}

vector<string> run_place(Engine &engine, const vector<string> &tokens) {
  map<string, string> pairs = parse_pairs(tokens);
  check_keys(pairs, {"id", "shape", "x", "y", "rot"});
  Piece piece = engine.place(pairs["id"], parse_shape(pairs["shape"]),
                             parse_int(pairs["x"], 0, 5), parse_int(pairs["y"], 0, 5),
                             parse_int(pairs["rot"], 0, 3));
  return {"OK PLACE id=" + piece.id + " pieces=" + to_string(engine.registry().size())};
}

vector<string> run_shift(Engine &engine, const vector<string> &tokens) {
  map<string, string> pairs = parse_pairs(tokens);
  check_keys(pairs, {"id", "x", "y", "rot"});
  Piece piece = engine.shift(pairs["id"], parse_int(pairs["x"], 0, 5),
                             parse_int(pairs["y"], 0, 5), parse_int(pairs["rot"], 0, 3));
  return {"OK SHIFT id=" + piece.id + " x=" + to_string(piece.x) +
          " y=" + to_string(piece.y) + " rot=" + to_string(piece.rot)};
}

vector<string> run_remove(Engine &engine, const vector<string> &tokens) {
  map<string, string> pairs = parse_pairs(tokens);
  check_keys(pairs, {"id"});
  Piece piece = engine.remove(pairs["id"]);
  return {"OK REMOVE id=" + piece.id + " pieces=" + to_string(engine.registry().size())};
}

vector<string> run_undo(Engine &engine, const vector<string> &tokens) {
  map<string, string> pairs = parse_pairs(tokens);
  check_keys(pairs, {}, {"n"});
  int steps = pairs.find("n") == pairs.end() ? 1 : parse_int(pairs["n"], 1, 32);
  engine.undo(steps);
  return {"OK UNDO restored=" + to_string(steps) + " pieces=" +
          to_string(engine.registry().size())};
}

vector<string> run_score(Engine &engine, const vector<string> &tokens) {
  map<string, string> pairs = parse_pairs(tokens);
  check_keys(pairs, {});
  engine.require_board();
  Summary summary = evaluate_metrics(scan_records(engine.registry(), engine.puzzle()),
                                     static_cast<int>(engine.registry().size()),
                                     engine.puzzle().slots());
  return {render_score(summary, engine.alert(summary.fit_bp))};
}

vector<string> run_list(Engine &engine, const vector<string> &tokens) {
  map<string, string> pairs = parse_pairs(tokens);
  check_keys(pairs, {}, {"shape", "status", "sort", "limit"});
  engine.require_board();
  string shape;
  const string *shape_ptr = nullptr;
  if (pairs.find("shape") != pairs.end()) {
    shape = parse_shape(pairs["shape"]);
    shape_ptr = &shape;
  }
  string status;
  const string *status_ptr = nullptr;
  if (pairs.find("status") != pairs.end()) {
    status = pairs["status"];
    for (char &ch : status) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (status != "exact" && status != "partial" && status != "mismatch" && status != "off") {
      throw ProtocolError("STATUS");
    }
    status_ptr = &status;
  }
  string mode = pairs.find("sort") == pairs.end() ? "id" : pairs["sort"];
  for (char &ch : mode) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  if (mode != "id" && mode != "fit" && mode != "x" && mode != "y") {
    throw ProtocolError("SORT");
  }
  int limit = pairs.find("limit") == pairs.end() ? -1 : parse_int(pairs["limit"], 1, 64);
  vector<FitRecord> records = scan_records(engine.registry(), engine.puzzle());
  vector<FitRecord> matched = filter_records(records, shape_ptr, status_ptr);
  vector<FitRecord> ordered = sort_records(matched, mode);
  return render_list(top_k(ordered, limit), matched.size());
}

DispatchResult dispatch(Engine &engine, const string &command, const vector<string> &tokens) {
  if (command == "INIT") return {run_init(engine, tokens), false};
  if (command == "PLACE") return {run_place(engine, tokens), false};
  if (command == "SHIFT") return {run_shift(engine, tokens), false};
  if (command == "REMOVE") return {run_remove(engine, tokens), false};
  if (command == "UNDO") return {run_undo(engine, tokens), false};
  if (command == "SCORE") return {run_score(engine, tokens), false};
  if (command == "LIST") return {run_list(engine, tokens), false};
  if (command == "EXIT" || command == "QUIT") {
    if (!tokens.empty()) throw ProtocolError("ARG");
    return {{}, true};
  }
  throw ProtocolError("COMMAND");
}

int main() {
  Engine engine;
  string raw;
  while (getline(cin, raw)) {
    LexedLine line = split_line(raw);
    if (line.command.empty()) continue;
    try {
      DispatchResult result = dispatch(engine, line.command, line.tokens);
      for (const string &output : result.lines) cout << output << '\n';
      if (result.stop) break;
    } catch (const ProtocolError &err) {
      cout << "ERR " << err.code << '\n';
    } catch (const exception &) {
      cout << "ERR INTERNAL\n";
    }
  }
  return 0;
}
