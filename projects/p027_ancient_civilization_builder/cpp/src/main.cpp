#include "app.hpp"

using namespace std;

static void emit(const string &line) {
  cout << line << "\n";
}

static void emit_lines(const vector<string> &lines) {
  for (size_t i = 0; i < lines.size(); i += 1) {
    cout << lines[i] << "\n";
  }
}

static string handle_init(State &st, const vector<string> &tokens) {
  vector<long long> values;
  for (int index = 1; index <= 3; index += 1) {
    if (index >= static_cast<int>(tokens.size())) {
      return "ERR BAD_ARGS";
    }
    long long value = 0;
    if (!parse_uint(tokens[index], 0, 1000000, value)) {
      return "ERR BAD_NUM";
    }
    values.push_back(value);
  }
  if (tokens.size() != 4) {
    return "ERR BAD_ARGS";
  }
  reset_state(st, values[0], values[1], values[2]);
  return "OK INIT";
}

static string handle_list(State &st, const vector<string> &tokens) {
  bool include_all = false;
  if (tokens.size() > 1) {
    string flag = tokens[1];
    for (size_t i = 0; i < flag.size(); i += 1) {
      if (flag[i] >= 'a' && flag[i] <= 'z') {
        flag[i] = static_cast<char>(flag[i] - 'a' + 'A');
      }
    }
    if (tokens.size() == 2 && flag == "ALL") {
      include_all = true;
    } else {
      return "ERR BAD_ARGS";
    }
  }
  emit_lines(list_lines(st, include_all));
  return "";
}

static string handle_rank(State &st, const vector<string> &tokens) {
  if (tokens.size() != 2) {
    return "ERR BAD_ARGS";
  }
  long long k = 0;
  if (!parse_uint(tokens[1], 1, 100, k)) {
    return "ERR BAD_NUM";
  }
  emit_lines(top_k(st, static_cast<int>(k)));
  return "";
}

static string handle_line(State &st, const string &line) {
  vector<string> tokens = tokenize_line(line);
  if (tokens.empty()) {
    return "";
  }
  string verb = tokens[0];
  for (size_t i = 0; i < verb.size(); i += 1) {
    if (verb[i] >= 'a' && verb[i] <= 'z') {
      verb[i] = static_cast<char>(verb[i] - 'a' + 'A');
    }
  }
  if (verb == "QUIT") {
    return "QUIT";
  }
  if (verb == "INIT") {
    return handle_init(st, tokens);
  }
  if (!st.init) {
    return "ERR NO_INIT";
  }
  if (verb == "BUILD" || verb == "UPGRADE" || verb == "RAZE" || verb == "STEP") {
    int expected = 2;
    if (verb == "BUILD") {
      expected = 3;
    }
    if (static_cast<int>(tokens.size()) != expected) {
      return "ERR BAD_ARGS";
    }
    return dispatch_mutation(st, verb, tokens);
  }
  if (verb == "UNDO") {
    if (tokens.size() != 1) {
      return "ERR BAD_ARGS";
    }
    return undo_last(st);
  }
  if (verb == "LIST") {
    return handle_list(st, tokens);
  }
  if (verb == "RANK") {
    return handle_rank(st, tokens);
  }
  if (verb == "STATS") {
    if (tokens.size() != 1) {
      return "ERR BAD_ARGS";
    }
    emit_lines(stats_lines(st));
    return "";
  }
  return "ERR UNKNOWN";
}

int main(void) {
  State st;
  st.init = false;
  st.turn = 0;
  st.gold = 0;
  st.food = 0;
  st.faith = 0;
  st.famine = 0;
  st.next_id = 1;
  string line;
  while (getline(cin, line)) {
    string result = handle_line(st, line);
    if (result == "QUIT") {
      break;
    }
    if (!result.empty()) {
      emit(result);
    }
  }
  return 0;
}
