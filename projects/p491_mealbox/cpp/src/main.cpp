#include "app.hpp"

// MealBox command router and stdin -> stdout execution loop.

namespace {

std::string echo_id(const std::vector<std::string> &toks, std::size_t position) {
  long long value = 0;
  parse_int_token(toks[position], value);
  return std::to_string(value);
}

std::vector<std::string> one(const std::string &line) {
  std::vector<std::string> rows;
  rows.push_back(line);
  return rows;
}

}  // namespace

std::vector<std::string> dispatch(State &state,
                                 const std::vector<std::string> &toks) {
  std::string cmd = toks[0];
  if (cmd == "DISH") {
    std::string code = add_dish(state, toks);
    if (code.size() == 0) {
      return one("OK DISH " + echo_id(toks, 1));
    }
    return one("ERR " + code);
  }
  if (cmd == "BOX") {
    std::string code = add_box(state, toks);
    if (code.size() == 0) {
      return one("OK BOX " + echo_id(toks, 1));
    }
    return one("ERR " + code);
  }
  if (cmd == "PICK" || cmd == "DROP") {
    std::string code;
    if (cmd == "PICK") {
      code = pick_dish(state, toks);
    } else {
      code = drop_dish(state, toks);
    }
    if (code.size() != 0) {
      return one("ERR " + code);
    }
    long long box_id = 0;
    parse_int_token(toks[1], box_id);
    Box *box = find_box(state, box_id);
    std::string reply = "OK " + cmd + " " + std::to_string(box->id) + " " +
                        echo_id(toks, 2) + " " +
                        std::to_string(box->picks.size());
    return one(reply);
  }
  if (cmd == "CONFIRM") {
    std::string code = confirm_box(state, toks);
    if (code.size() != 0) {
      return one("ERR " + code);
    }
    long long box_id = 0;
    parse_int_token(toks[1], box_id);
    Box *box = find_box(state, box_id);
    long long discount = box->subtotal - box->total;
    std::string reply = "OK CONFIRM " + std::to_string(box->id) +
                        " subtotal=" + std::to_string(box->subtotal) +
                        " discount=" + std::to_string(discount) +
                        " total=" + std::to_string(box->total) +
                        " prep=" + std::to_string(box->prep) +
                        " slot=" + std::to_string(box->slot);
    return one(reply);
  }
  if (cmd == "CANCEL") {
    std::string code = cancel_box(state, toks);
    if (code.size() == 0) {
      return one("OK CANCEL " + echo_id(toks, 1));
    }
    return one("ERR " + code);
  }
  if (cmd == "UNDO") {
    if (!check_arity(toks, 1)) {
      return one("ERR ARGS");
    }
    std::string kind = undo_last(state);
    if (kind.size() == 0) {
      return one("ERR NOUNDO");
    }
    return one("OK UNDO " + kind);
  }
  if (cmd == "LIST") {
    if (!check_arity(toks, 2)) {
      return one("ERR ARGS");
    }
    int status = resolve_status(toks[1]);
    if (status == -2) {
      return one("ERR ARGS");
    }
    std::vector<std::string> rows = list_rows(state, status);
    if (rows.size() == 0) {
      return one("EMPTY");
    }
    return rows;
  }
  if (cmd == "RANK") {
    if (!check_arity(toks, 2)) {
      return one("ERR ARGS");
    }
    long long limit = 0;
    if (!parse_int_token(toks[1], limit)) {
      return one("ERR ARGS");
    }
    if (limit < RANK_MIN || limit > RANK_MAX) {
      return one("ERR RANGE");
    }
    std::vector<std::string> rows =
        rank_confirmed(state, static_cast<int>(limit));
    if (rows.size() == 0) {
      return one("EMPTY");
    }
    return rows;
  }
  if (cmd == "STATS") {
    if (!check_arity(toks, 1)) {
      return one("ERR ARGS");
    }
    return summary_lines(state);
  }
  return one("ERR CMD");
}

int main() {
  State state;
  init_state(state);
  std::vector<std::string> out;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::vector<std::string> toks = split_command(line);
    if (toks.size() == 0) {
      continue;
    }
    if (toks[0] == "QUIT") {
      break;
    }
    std::vector<std::string> rows = dispatch(state, toks);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
      out.push_back(rows[i]);
    }
  }
  for (std::size_t i = 0; i < out.size(); i += 1) {
    std::printf("%s\n", out[i].c_str());
  }
  return 0;
}
