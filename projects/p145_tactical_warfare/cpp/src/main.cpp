#include "app.hpp"

#include <iostream>
using namespace std;

vector<string> cmdInit(Battlefield &bf, History &hist,
                       const vector<string> &args) {
  vector<string> out;
  if (args.size() != 3) {
    out.push_back("ERR ARGS");
    return out;
  }
  long long width = 0;
  long long height = 0;
  long long cap = 0;
  if (!parseUInt(args[0], width) || !parseUInt(args[1], height) ||
      !parseUInt(args[2], cap)) {
    out.push_back("ERR ARGS");
    return out;
  }
  if (width < 1 || width > 200 || height < 1 || height > 200) {
    out.push_back("ERR RANGE");
    return out;
  }
  if (cap < 1 || cap > 64) {
    out.push_back("ERR RANGE");
    return out;
  }
  bf.reset(static_cast<int>(width), static_cast<int>(height),
           static_cast<int>(cap), true);
  hist.clear();
  out.push_back("OK " + to_string(width) + " " + to_string(height));
  return out;
}

vector<string> dispatch(Battlefield &bf, History &hist,
                        const vector<string> &tokens) {
  vector<string> out;
  const string &cmd = tokens[0];
  vector<string> args(tokens.begin() + 1, tokens.end());
  if (cmd == "INIT") {
    return cmdInit(bf, hist, args);
  }
  if (!bf.initialized) {
    out.push_back("ERR NO_INIT");
    return out;
  }
  if (cmd == "RECRUIT") {
    MutResult res = recruit(bf, args);
    if (res.hasRecord) {
      hist.push(res.record);
    }
    out.push_back(res.line);
    return out;
  }
  if (cmd == "MOVE") {
    MutResult res = moveUnit(bf, args);
    if (res.hasRecord) {
      hist.push(res.record);
    }
    out.push_back(res.line);
    return out;
  }
  if (cmd == "ACT") {
    MutResult res = act(bf, args);
    if (res.hasRecord) {
      hist.push(res.record);
    }
    out.push_back(res.line);
    return out;
  }
  if (cmd == "UNDO") {
    if (!args.empty()) {
      out.push_back("ERR ARGS");
      return out;
    }
    out.push_back(undo(bf, hist));
    return out;
  }
  if (cmd == "QUERY") {
    return rangeScan(bf, args);
  }
  if (cmd == "RANK") {
    return rankUnits(bf, args);
  }
  if (cmd == "STATS") {
    if (!args.empty()) {
      out.push_back("ERR ARGS");
      return out;
    }
    return stats(bf);
  }
  out.push_back("ERR BAD_CMD");
  return out;
}

int run() {
  Battlefield bf;
  History hist;
  vector<string> output;
  string line;
  while (getline(cin, line)) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
      continue;
    }
    if (tokens[0] == "QUIT") {
      break;
    }
    vector<string> lines = dispatch(bf, hist, tokens);
    for (size_t i = 0; i < lines.size(); i += 1) {
      output.push_back(lines[i]);
    }
  }
  for (size_t i = 0; i < output.size(); i += 1) {
    cout << output[i] << "\n";
  }
  return 0;
}

int main(void) {
  return run();
}
