#include "../src/common.hpp"
using namespace std;
using namespace engine;

static Result fail(const string &message) { Result result; result.ok = false; result.error = message; return result; }
static Result line(const string &text) { Result result; result.lines.push_back(text); return result; }

Result engine::dispatch(State &state, Journal &journal, const vector<string> &tokens) {
 string cmd = tokens[0]; for (char &ch : cmd) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
 if (cmd == "EXIT" || cmd == "QUIT") { Result result = line("BYE"); result.stop = true; return result; }
 if (cmd == "INIT") {
  string error; if (need(tokens, 3, "INIT <sector> <difficulty>", error)) return fail(error);
  Decoded parsed; decode_int(tokens[2], 1, 5, "difficulty", parsed);
  if (!valid_name(tokens[1])) return fail("ERR SYNTAX sector invalid"); if (!parsed.ok) return fail(parsed.error);
  state = reset_state(tokens[1], parsed.value); journal = Journal{};
  return line("OK INIT sector=" + tokens[1] + " difficulty=" + to_string(parsed.value) + " hull=100 shield=0 tick=0");
 }
 if (!active(state)) return fail("ERR STATE arena unavailable");
 if (cmd == "SPAWN") {
  string error; if (need(tokens, 6, "SPAWN <id> <hp> <armor> <lane> <speed>", error)) return fail(error);
  if (!valid_name(tokens[1])) return fail("ERR SYNTAX id invalid");
  Decoded hp, armor, lane, speed; decode_int(tokens[2], 1, 200, "hp", hp); decode_int(tokens[3], 0, 50, "armor", armor);
  decode_int(tokens[4], 0, 7, "lane", lane); decode_int(tokens[5], 1, 10, "speed", speed);
  string first = hp.error.empty() ? armor.error.empty() ? lane.error.empty() ? speed.error : lane.error : armor.error : hp.error;
  if (!first.empty()) return fail(first); State held = clone_state(state);
  Result result = spawn(state, tokens[1], hp.value, armor.value, lane.value, speed.value);
  if (result.ok) { journal.push(held); for (const string &text : result.lines) journal.note(text); }
  return result;
 }
 if (cmd == "FIRE") { string error; if (need(tokens, 4, "FIRE <id> <power> <FOCUS|SPREAD>", error)) return fail(error);
  Decoded power; decode_int(tokens[2], 1, 20, "power", power); if (!power.ok) return fail(power.error);
  string word; if (!upper_word(tokens[3], {"FOCUS", "SPREAD"}, word, error)) return fail(error);
  State held = clone_state(state); Result result = fire(state, tokens[1], power.value, word == "FOCUS");
  if (result.ok) { journal.push(held); for (const string &text : result.lines) journal.note(text); } return result;
 }
 if (cmd == "SHIELD") { string error; if (need(tokens, 3, "SHIELD <RAISE|DEFLECT|RECHARGE> <amount>", error)) return fail(error);
  string word; Decoded amount; upper_word(tokens[1], {"RAISE", "DEFLECT", "RECHARGE"}, word, error);
  decode_int(tokens[2], 1, 50, "amount", amount); if (!error.empty()) return fail(error); if (!amount.ok) return fail(amount.error);
  State held = clone_state(state); Result result = shield(state, word, amount.value);
  if (result.ok) { journal.push(held); for (const string &text : result.lines) journal.note(text); } return result;
 }
 if (cmd == "TICK") { string error; if (need(tokens, 2, "TICK <n>", error)) return fail(error);
  Decoded count; decode_int(tokens[1], 1, 50, "ticks", count); if (!count.ok) return fail(count.error);
  State held = clone_state(state); Result result = tick(state, count.value);
  journal.push(held); for (const string &text : result.lines) journal.note(text); return result;
 }
 if (cmd == "UNDO") { string error; if (need(tokens, 2, "UNDO <n>", error)) return fail(error);
  Decoded count; decode_int(tokens[1], 1, 20, "steps", count); if (!count.ok) return fail(count.error);
  int before = state.undo_ops, actual = journal.rollback(state, count.value);
  if (actual == 0) return fail("ERR EMPTY no snapshots"); state.undo_ops = before + 1;
  return line("OK UNDO steps=" + to_string(actual) + " tick=" + to_string(state.tick) + " score=" + to_string(state.score));
 }
 if (cmd == "REPORT") { string error; if (need(tokens, 2, "REPORT <STATE|SCORE|STATS|LANES|LOG>", error)) return fail(error);
  string word; if (!upper_word(tokens[1], {"STATE", "SCORE", "STATS", "LANES", "LOG"}, word, error)) return fail(error);
  if (word == "STATE") return line(format_state(state)); if (word == "SCORE") return line(format_score(state));
  if (word == "STATS") return line(format_stats(state));
  if (word == "LANES") { Result result; result.lines = format_lanes(Registry(state).lane_rows()); return result; }
  Result result; result.lines = journal.recent(); return result;
 }
 return fail("ERR SYNTAX unknown command " + tokens[0]);
}

int main() {
 State state; Journal journal; string input;
 while (getline(cin, input)) {
  vector<string> tokens = tokenize(input); if (tokens.empty()) continue;
  Result result = dispatch(state, journal, tokens);
  if (!result.ok) cout << result.error << "\n"; else for (const string &text : result.lines) cout << text << "\n";
  if (result.stop) break;
 }
 return 0;
}
