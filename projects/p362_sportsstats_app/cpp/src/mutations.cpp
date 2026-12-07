#include "app.hpp"

std::vector<std::string> cmd_add(Store &state, History &hist,
                                 const std::vector<std::string> &fields) {
  if (fields.size() != 5) {
    return {"ERR ARG"};
  }
  int pid = 0;
  if (!parse_int(fields[1], 1, 999999, pid)) {
    return {"ERR ARG"};
  }
  if (!valid_ident(fields[2])) {
    return {"ERR ARG"};
  }
  if (!valid_ident(fields[3])) {
    return {"ERR ARG"};
  }
  if (!valid_ident(fields[4])) {
    return {"ERR ARG"};
  }
  std::string err = add_error(state, pid);
  if (!err.empty()) {
    return {err};
  }
  push_snapshot(hist, state, "ADD");
  add_player(state, pid, fields[2], fields[3], fields[4]);
  return {"OK ADD " + std::to_string(pid)};
}

std::vector<std::string> cmd_record(Store &state, History &hist,
                                    const std::vector<std::string> &fields) {
  if (fields.size() != 6) {
    return {"ERR ARG"};
  }
  int pid = 0;
  int mid = 0;
  int points = 0;
  int minutes = 0;
  int assists = 0;
  if (!parse_int(fields[1], 1, 999999, pid)) {
    return {"ERR ARG"};
  }
  if (!parse_int(fields[2], 1, 999999, mid)) {
    return {"ERR ARG"};
  }
  if (!parse_int(fields[3], 0, 100000, points)) {
    return {"ERR ARG"};
  }
  if (!parse_int(fields[4], 0, 100000, minutes)) {
    return {"ERR ARG"};
  }
  if (!parse_int(fields[5], 0, 100000, assists)) {
    return {"ERR ARG"};
  }
  std::string err = record_error(state, pid, mid);
  if (!err.empty()) {
    return {err};
  }
  push_snapshot(hist, state, "RECORD");
  put_record(state, pid, mid, points, minutes, assists);
  return {"OK RECORD " + std::to_string(pid) + " " + std::to_string(mid) +
          " " + std::to_string(points)};
}

std::vector<std::string> cmd_del(Store &state, History &hist,
                                 const std::vector<std::string> &fields) {
  if (fields.size() != 2) {
    return {"ERR ARG"};
  }
  int pid = 0;
  if (!parse_int(fields[1], 1, 999999, pid)) {
    return {"ERR ARG"};
  }
  if (find_player(state, pid) == NULL) {
    return {"ERR NO_ID"};
  }
  push_snapshot(hist, state, "DEL");
  remove_player(state, pid);
  return {"OK DEL " + std::to_string(pid)};
}
