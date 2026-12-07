#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool is_stop_word(const string &head) {
  return head == "EXIT" || head == "QUIT";
}

vector<string> dispatch(OperationEngine &engine, const string &head,
                        const vector<string> &tokens) {
  FieldMap fields = decode_fields(tokens);
  if (head == "REGISTER") {
    return engine.handle_register(fields);
  }
  if (head == "INVEST") {
    return engine.handle_invest(fields);
  }
  if (head == "PLAN") {
    return engine.handle_plan(fields);
  }
  if (head == "ROLLBACK") {
    return engine.handle_rollback(fields);
  }
  if (head == "FILTER") {
    return render_filter(apply_filter(engine.registry, fields));
  }
  if (head == "LEADERBOARD") {
    return render_leaderboard(rank_top(engine.registry, fields));
  }
  if (head == "REPORT") {
    return render_report(engine.registry, fields);
  }
  throw Fault{"UNKNOWN_CMD"};
}

} // namespace

int main() {
  OperationEngine engine;
  string raw;
  while (getline(cin, raw)) {
    if (raw.find_first_not_of(" \t\r\n") == string::npos) {
      continue;
    }
    vector<string> parts;
    try {
      parts = split_line(raw);
    } catch (const Fault &fault) {
      cout << "ERR " << fault.code << "\n";
      continue;
    }
    string head = parts.front();
    for (char &ch : head) {
      ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (is_stop_word(head)) {
      break;
    }
    vector<string> tokens(parts.begin() + 1, parts.end());
    try {
      vector<string> output = dispatch(engine, head, tokens);
      for (const string &line : output) {
        cout << line << "\n";
      }
    } catch (const Fault &fault) {
      cout << "ERR " << fault.code << "\n";
    }
  }
  return 0;
}
