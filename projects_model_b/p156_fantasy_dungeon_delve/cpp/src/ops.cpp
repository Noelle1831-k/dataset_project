#include "common.hpp"

namespace engine {
using namespace std;

std::string Engine::verdict(i64 balance) const {
  if (balance < kBalanceLow) {
    return "REWARD_HEAVY";
  }
  if (balance > kBalanceHigh) {
    return "DANGER_HEAVY";
  }
  return "BALANCED";
}

vector<string> Engine::op_init(const vector<string> &tokens) {
  if (tokens.size() != 4) {
    return {"ERR ARGS"};
  }
  const string &ident = tokens[1];
  if (!lex_valid_id(ident)) {
    return {"ERR BAD_ID"};
  }
  i64 depth = 0;
  i64 gold = 0;
  if (!lex_parse_int(tokens[2], depth) || !lex_parse_int(tokens[3], gold)) {
    return {"ERR TYPE"};
  }
  if (!lex_in_range(depth, kMinDepth, kMaxDepth)) {
    return {"ERR RANGE"};
  }
  if (!lex_in_range(gold, 0, kMaxGold)) {
    return {"ERR RANGE"};
  }
  if (registry_.exists(ident)) {
    return {"ERR EXISTS"};
  }
  registry_.add(ident, static_cast<int>(depth), gold);
  return {"OK INIT " + ident + " " + to_string(depth) + " " + to_string(gold)};
}

vector<string> Engine::op_place(const vector<string> &tokens) {
  if (tokens.size() != 6) {
    return {"ERR ARGS"};
  }
  const string &ident = tokens[1];
  if (!lex_valid_id(ident)) {
    return {"ERR BAD_ID"};
  }
  i64 room = 0;
  if (!lex_parse_int(tokens[2], room)) {
    return {"ERR TYPE"};
  }
  Dungeon *dungeon = registry_.find(ident);
  if (dungeon == nullptr) {
    return {"ERR NO_DUNGEON"};
  }
  string kind = lex_kind(tokens[3]);
  if (!dom_is_kind(kind)) {
    return {"ERR BAD_KIND"};
  }
  i64 threat = 0;
  i64 reward = 0;
  if (!lex_parse_int(tokens[4], threat) || !lex_parse_int(tokens[5], reward)) {
    return {"ERR TYPE"};
  }
  if (!lex_in_range(room, 1, dungeon->depth)) {
    return {"ERR BAD_ROOM"};
  }
  if (!lex_in_range(threat, 0, kMaxThreat)) {
    return {"ERR RANGE"};
  }
  if (!lex_in_range(reward, 0, kMaxReward)) {
    return {"ERR RANGE"};
  }
  journal_.record(ident, "PLACE", dungeon->snapshot());
  Room &cell = dungeon->rooms[static_cast<size_t>(room - 1)];
  cell.filled = true;
  cell.kind = kind;
  cell.threat = threat;
  cell.reward = reward;
  return {"OK PLACE " + ident + " " + to_string(room) + " " + kind + " " +
          to_string(threat) + " " + to_string(reward)};
}

vector<string> Engine::op_delve(const vector<string> &tokens) {
  if (tokens.size() != 3) {
    return {"ERR ARGS"};
  }
  const string &ident = tokens[1];
  if (!lex_valid_id(ident)) {
    return {"ERR BAD_ID"};
  }
  i64 power = 0;
  if (!lex_parse_int(tokens[2], power)) {
    return {"ERR TYPE"};
  }
  Dungeon *dungeon = registry_.find(ident);
  if (dungeon == nullptr) {
    return {"ERR NO_DUNGEON"};
  }
  if (!lex_in_range(power, 0, kMaxPower)) {
    return {"ERR RANGE"};
  }
  Snapshot snap = dungeon->snapshot();
  i64 budget = power;
  i64 cleared = 0;
  i64 loot = 0;
  string outcome = "CLEAR";
  int slot = 0;
  while (slot < dungeon->depth) {
    const Room &room = dungeon->rooms[static_cast<size_t>(slot)];
    slot += 1;
    if (!room.filled) {
      continue;
    }
    i64 effort = dom_effective_threat(room);
    if (budget < effort) {
      outcome = "DEFEAT";
      break;
    }
    budget -= effort / 4;
    cleared += 1;
    loot += room.reward;
  }
  i64 score = 0;
  if (outcome == "DEFEAT") {
    score = cleared * 100 + loot / 2;
  } else {
    score = cleared * 100 + loot + dungeon->gold / 10;
  }
  journal_.record(ident, "DELVE", snap);
  dungeon->runs += 1;
  dungeon->lastScore = score;
  dungeon->lastOutcome = outcome;
  dungeon->totalCleared += cleared;
  return {"RUN " + ident + " " + outcome + " " + to_string(cleared) + " " +
          to_string(loot) + " " + to_string(score)};
}

vector<string> Engine::op_undo(const vector<string> &tokens) {
  if (tokens.size() != 2) {
    return {"ERR ARGS"};
  }
  const string &ident = tokens[1];
  if (!lex_valid_id(ident)) {
    return {"ERR BAD_ID"};
  }
  Dungeon *dungeon = registry_.find(ident);
  if (dungeon == nullptr) {
    return {"ERR NO_DUNGEON"};
  }
  JournalEntry entry;
  if (!journal_.pop(ident, entry)) {
    return {"ERR NO_HISTORY"};
  }
  dungeon->restore(entry.snap);
  return {"UNDO " + ident + " " + entry.op + " " + to_string(entry.seq)};
}

vector<string> Engine::op_eval(const vector<string> &tokens) {
  if (tokens.size() != 2) {
    return {"ERR ARGS"};
  }
  const string &ident = tokens[1];
  if (!lex_valid_id(ident)) {
    return {"ERR BAD_ID"};
  }
  const Dungeon *dungeon = registry_.find(ident);
  if (dungeon == nullptr) {
    return {"ERR NO_DUNGEON"};
  }
  Rollup info = met_rollup(*dungeon);
  i64 balance = met_balance_bp(info.threatSum, info.rewardSum);
  i64 risky = met_risky(*dungeon, kAlertThreat);
  return {"EVAL " + ident + " rooms=" + to_string(info.depth) + " filled=" +
          to_string(info.filled) + " threat_avg=" + to_string(info.threatAvg) +
          " reward_avg=" + to_string(info.rewardAvg) + " balance=" +
          to_string(balance) + " risky=" + to_string(risky) +
          " verdict=" + verdict(balance)};
}

vector<string> Engine::op_query(const vector<string> &tokens) {
  if (tokens.size() != 3 && tokens.size() != 4) {
    return {"ERR ARGS"};
  }
  const string &ident = tokens[1];
  if (!lex_valid_id(ident)) {
    return {"ERR BAD_ID"};
  }
  const Dungeon *dungeon = registry_.find(ident);
  if (dungeon == nullptr) {
    return {"ERR NO_DUNGEON"};
  }
  string mode = lex_kind(tokens[2]);
  vector<string> lines;
  if (mode == "TOP") {
    if (tokens.size() != 4) {
      return {"ERR ARGS"};
    }
    i64 limit = 0;
    if (!lex_parse_int(tokens[3], limit)) {
      return {"ERR TYPE"};
    }
    if (!lex_in_range(limit, 1, kMaxDepth)) {
      return {"ERR RANGE"};
    }
    vector<RoomRef> rows = srch_top(*dungeon, limit);
    lines.push_back("TOP " + ident + " k=" + to_string(limit) +
                    " shown=" + to_string(static_cast<i64>(rows.size())));
    i64 rank = 0;
    for (const RoomRef &row : rows) {
      rank += 1;
      lines.push_back("RANK " + to_string(rank) + " " + to_string(row.first) + " " +
                      row.second->kind + " " + to_string(row.second->threat) + " " +
                      to_string(row.second->reward));
    }
    return lines;
  }
  if (tokens.size() != 3) {
    return {"ERR ARGS"};
  }
  if (mode == "STATE") {
    return {met_fmt_state(*dungeon)};
  }
  if (mode == "ROOMS") {
    for (const RoomRef &row : srch_room_scan(*dungeon)) {
      if (!row.second->filled) {
        lines.push_back("ROOM " + to_string(row.first) + " EMPTY");
      } else {
        lines.push_back("ROOM " + to_string(row.first) + " " + row.second->kind + " " +
                        to_string(row.second->threat) + " " +
                        to_string(row.second->reward));
      }
    }
    return lines;
  }
  if (mode == "JOURNAL") {
    lines.push_back("JOURNAL " + ident + " entries=" + to_string(journal_.size(ident)));
    for (const JournalEntry &entry : journal_.listing(ident)) {
      lines.push_back("ENTRY " + to_string(entry.seq) + " " + entry.op);
    }
    return lines;
  }
  return {"ERR BAD_QUERY"};
}

vector<string> Engine::op_stats(const vector<string> &tokens) {
  if (tokens.size() != 1) {
    return {"ERR ARGS"};
  }
  vector<i64> scores;
  for (const Dungeon *item : registry_.scored()) {
    scores.push_back(item->lastScore);
  }
  const Dungeon *leader = registry_.leader();
  string best = "-";
  i64 bestScore = 0;
  if (leader != nullptr) {
    best = leader->ident;
    bestScore = leader->lastScore;
  }
  return {met_fmt_stats(registry_.count(), registry_.sumRuns(), registry_.sumCleared(),
                        best, bestScore, met_mean(scores), met_median(scores))};
}

vector<string> ops_dispatch(Engine &engine, const string &command,
                            const vector<string> &tokens) {
  if (command == "INIT") {
    return engine.op_init(tokens);
  }
  if (command == "PLACE") {
    return engine.op_place(tokens);
  }
  if (command == "DELVE") {
    return engine.op_delve(tokens);
  }
  if (command == "UNDO") {
    return engine.op_undo(tokens);
  }
  if (command == "EVAL") {
    return engine.op_eval(tokens);
  }
  if (command == "QUERY") {
    return engine.op_query(tokens);
  }
  if (command == "STATS") {
    return engine.op_stats(tokens);
  }
  return {};
}

}  // namespace engine
