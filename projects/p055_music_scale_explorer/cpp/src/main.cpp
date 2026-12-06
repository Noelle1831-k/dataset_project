#include "app.hpp"
#include <iostream>

static bool requireArity(const std::vector<std::string> &tokens, int expected) {
  return static_cast<int>(tokens.size()) == expected + 1;
}

static bool boundedInt(const std::string &token, long long low, long long high,
                       long long &out, std::string &err) {
  long long value = 0;
  if (!parseInteger(token, value)) {
    err = "ERR ARG";
    return false;
  }
  if (value < low || value > high) {
    err = "ERR RANGE";
    return false;
  }
  out = value;
  return true;
}

static void emit(std::vector<std::string> &lines, const std::string &text) {
  lines.push_back(text);
}

static void handleAdd(Store &store, History &history,
                      const std::vector<std::string> &tokens,
                      std::vector<std::string> &lines) {
  if (!requireArity(tokens, 4)) {
    emit(lines, "ERR SYNTAX");
    return;
  }
  if (!isIdent(tokens[1], 8) || !isIdent(tokens[2], 12)) {
    emit(lines, "ERR ARG");
    return;
  }
  long long root = 0;
  std::string err = "";
  if (!boundedInt(tokens[3], 0, 11, root, err)) {
    emit(lines, err);
    return;
  }
  std::vector<int> degrees;
  if (!parseDegrees(tokens[4], degrees)) {
    emit(lines, "ERR ARG");
    return;
  }
  if (!checkDegrees(degrees)) {
    emit(lines, "ERR RANGE");
    return;
  }
  Outcome out = addScale(store, tokens[1], tokens[2], static_cast<int>(root),
                         degrees);
  if (out.ok) {
    history.push(out.record);
  }
  emit(lines, out.text);
}

static void handleDel(Store &store, History &history,
                      const std::vector<std::string> &tokens,
                      std::vector<std::string> &lines) {
  if (!requireArity(tokens, 1)) {
    emit(lines, "ERR SYNTAX");
    return;
  }
  if (!isIdent(tokens[1], 8)) {
    emit(lines, "ERR ARG");
    return;
  }
  Outcome out = delScale(store, tokens[1]);
  if (out.ok) {
    history.push(out.record);
  }
  emit(lines, out.text);
}

static void handleTranspose(Store &store, History &history,
                            const std::vector<std::string> &tokens,
                            std::vector<std::string> &lines) {
  if (!requireArity(tokens, 2)) {
    emit(lines, "ERR SYNTAX");
    return;
  }
  if (!isIdent(tokens[1], 8)) {
    emit(lines, "ERR ARG");
    return;
  }
  long long delta = 0;
  std::string err = "";
  if (!boundedInt(tokens[2], -11, 11, delta, err)) {
    emit(lines, err);
    return;
  }
  Outcome out = transposeScale(store, tokens[1], static_cast<int>(delta));
  if (out.ok) {
    history.push(out.record);
  }
  emit(lines, out.text);
}

static void handlePlay(Store &store, History &history,
                       const std::vector<std::string> &tokens,
                       std::vector<std::string> &lines) {
  if (!requireArity(tokens, 2)) {
    emit(lines, "ERR SYNTAX");
    return;
  }
  if (!isIdent(tokens[1], 8)) {
    emit(lines, "ERR ARG");
    return;
  }
  long long n = 0;
  std::string err = "";
  if (!boundedInt(tokens[2], 1, 32, n, err)) {
    emit(lines, err);
    return;
  }
  Outcome out = playScale(store, tokens[1], static_cast<int>(n));
  if (out.ok) {
    history.push(out.record);
  }
  emit(lines, out.text);
}

static void handleList(Store &store, const std::vector<std::string> &tokens,
                       std::vector<std::string> &lines) {
  if (!requireArity(tokens, 2)) {
    emit(lines, "ERR SYNTAX");
    return;
  }
  long long low = 0;
  long long high = 0;
  std::string err = "";
  if (!boundedInt(tokens[1], 3, 8, low, err)) {
    emit(lines, err);
    return;
  }
  if (!boundedInt(tokens[2], 3, 8, high, err)) {
    emit(lines, err);
    return;
  }
  if (low > high) {
    emit(lines, "ERR RANGE");
    return;
  }
  std::vector<std::string> rows;
  listScales(store, static_cast<int>(low), static_cast<int>(high), rows);
  for (std::size_t i = 0; i < rows.size(); i += 1) {
    lines.push_back(rows[i]);
  }
}

static void handleTop(Store &store, const std::vector<std::string> &tokens,
                      std::vector<std::string> &lines) {
  if (!requireArity(tokens, 1)) {
    emit(lines, "ERR SYNTAX");
    return;
  }
  long long k = 0;
  std::string err = "";
  if (!boundedInt(tokens[1], 1, 10, k, err)) {
    emit(lines, err);
    return;
  }
  std::vector<std::string> rows;
  topK(store, static_cast<int>(k), rows);
  for (std::size_t i = 0; i < rows.size(); i += 1) {
    lines.push_back(rows[i]);
  }
}

static void handleUndo(Store &store, History &history,
                       const std::vector<std::string> &tokens,
                       std::vector<std::string> &lines) {
  if (!requireArity(tokens, 1)) {
    emit(lines, "ERR SYNTAX");
    return;
  }
  long long steps = 0;
  std::string err = "";
  if (!boundedInt(tokens[1], 1, 64, steps, err)) {
    emit(lines, err);
    return;
  }
  int applied = history.undo(store, static_cast<int>(steps));
  emit(lines, "UNDO " + std::to_string(applied) + " " +
                  std::to_string(history.depth()));
}

static bool dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens,
                     std::vector<std::string> &lines) {
  const std::string &cmd = tokens[0];
  if (cmd == "QUIT") {
    return true;
  }
  if (cmd == "STATS") {
    if (tokens.size() != 1) {
      emit(lines, "ERR SYNTAX");
    } else {
      emit(lines, formatStats(store));
    }
    return false;
  }
  if (cmd == "ADD") {
    handleAdd(store, history, tokens, lines);
  } else if (cmd == "DEL") {
    handleDel(store, history, tokens, lines);
  } else if (cmd == "TRANSPOSE") {
    handleTranspose(store, history, tokens, lines);
  } else if (cmd == "PLAY") {
    handlePlay(store, history, tokens, lines);
  } else if (cmd == "LIST") {
    handleList(store, tokens, lines);
  } else if (cmd == "TOP") {
    handleTop(store, tokens, lines);
  } else if (cmd == "UNDO") {
    handleUndo(store, history, tokens, lines);
  } else {
    emit(lines, "ERR UNKNOWN_CMD");
  }
  return false;
}

int main(void) {
  Store store;
  History history;
  std::string raw;
  while (std::getline(std::cin, raw)) {
    std::vector<std::string> tokens = tokenize(raw);
    if (tokens.empty()) {
      continue;
    }
    std::vector<std::string> lines;
    bool done = dispatch(store, history, tokens, lines);
    for (std::size_t i = 0; i < lines.size(); i += 1) {
      std::cout << lines[i] << "\n";
    }
    if (done) {
      break;
    }
  }
  return 0;
}
