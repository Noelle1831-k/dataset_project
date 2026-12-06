#include "app.hpp"

// Read-only predicates: status filtering, listing and occurrence scans.

namespace {

bool id_less(const Box *left, const Box *right) {
  return left->id < right->id;
}

}  // namespace

int resolve_status(const std::string &tok) {
  if (tok == "OPEN") {
    return STATUS_OPEN;
  }
  if (tok == "CONFIRMED") {
    return STATUS_CONFIRMED;
  }
  if (tok == "CANCELLED") {
    return STATUS_CANCELLED;
  }
  if (tok == "ALL") {
    return -1;
  }
  return -2;
}

void status_counts(const State &state, int counts[3]) {
  counts[0] = 0;
  counts[1] = 0;
  counts[2] = 0;
  for (std::size_t i = 0; i < state.boxes.size(); i += 1) {
    int code = state.boxes[i].status;
    if (code >= 0 && code < 3) {
      counts[code] += 1;
    } else {
      counts[0] += 1;
    }
  }
}

std::vector<const Box *> select_boxes(const State &state, int status) {
  std::vector<const Box *> picked;
  for (std::size_t i = 0; i < state.boxes.size(); i += 1) {
    const Box &box = state.boxes[i];
    if (status == -1 || box.status == status) {
      picked.push_back(&box);
    }
  }
  std::sort(picked.begin(), picked.end(), id_less);
  return picked;
}

std::vector<std::string> list_rows(const State &state, int status) {
  std::vector<std::string> rows;
  std::vector<const Box *> boxes = select_boxes(state, status);
  for (std::size_t i = 0; i < boxes.size(); i += 1) {
    const Box *box = boxes[i];
    char buffer[160];
    std::snprintf(buffer, sizeof(buffer), "%d %s %d %s %d %lld", box->id,
                  box->user.c_str(), box->day, status_name(box->status),
                  static_cast<int>(box->picks.size()), box->total);
    rows.push_back(std::string(buffer));
  }
  return rows;
}

long long box_pick_total(const State &state, int status) {
  long long total = 0;
  for (std::size_t i = 0; i < state.boxes.size(); i += 1) {
    const Box &box = state.boxes[i];
    if (status == -1 || box.status == status) {
      total += static_cast<long long>(box.picks.size());
    }
  }
  return total;
}
