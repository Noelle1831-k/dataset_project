#include "app.hpp"

// Undo stack: frame recording plus inverse replay of every mutation kind.

void record_frame(State &state, const Frame &frame) {
  if (stack_depth(state) >= static_cast<std::size_t>(MAX_HISTORY)) {
    return;
  }
  state.history.push_back(frame);
}

std::size_t stack_depth(const State &state) {
  return state.history.size();
}

namespace {

bool restore_box(Box &box, const Frame &frame) {
  box.status = frame.prev_status;
  box.subtotal = frame.prev_subtotal;
  box.total = frame.prev_total;
  box.slot = frame.prev_slot;
  return true;
}

}  // namespace

std::string undo_last(State &state) {
  if (state.history.size() == 0) {
    return "";
  }
  Frame frame = state.history.back();
  state.history.pop_back();
  std::string kind = frame.kind;
  if (kind == "DISH") {
    remove_dish(state, frame.a);
  } else if (kind == "BOX") {
    remove_box(state, frame.a);
  } else if (kind == "PICK") {
    Box *box = find_box(state, frame.a);
    if (box != NULL) {
      int index = frame.index;
      if (index >= 0 && index < static_cast<int>(box->picks.size()) &&
          box->picks[static_cast<std::size_t>(index)] == frame.b) {
        box->picks.erase(box->picks.begin() + static_cast<long>(index));
      } else {
        int fallback = pick_index(*box, frame.b);
        if (fallback >= 0) {
          box->picks.erase(box->picks.begin() + static_cast<long>(fallback));
        }
      }
    }
  } else if (kind == "DROP") {
    Box *box = find_box(state, frame.a);
    if (box != NULL) {
      int index = frame.index;
      if (index < 0 || index > static_cast<int>(box->picks.size())) {
        index = static_cast<int>(box->picks.size());
      }
      box->picks.insert(box->picks.begin() + static_cast<long>(index), frame.b);
    }
  } else if (kind == "CONFIRM" || kind == "CANCEL") {
    Box *box = find_box(state, frame.a);
    if (box != NULL) {
      restore_box(*box, frame);
    }
  } else {
    return "";
  }
  return kind;
}
