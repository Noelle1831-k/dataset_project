#include "app.h"

/* Undo stack: frame recording plus inverse replay of every mutation kind. */

void record_frame(State *state, const Frame *frame) {
  if (stack_depth(state) >= MAX_HISTORY) {
    return;
  }
  state->history[state->history_count] = *frame;
  state->history_count += 1;
}

int stack_depth(State *state) {
  return state->history_count;
}

static bool restore_box(Box *box, const Frame *frame) {
  box->status = frame->prev_status;
  box->subtotal = frame->prev_subtotal;
  box->total = frame->prev_total;
  box->slot = frame->prev_slot;
  return true;
}

const char *undo_last(State *state) {
  if (state->history_count == 0) {
    return NULL;
  }
  state->history_count -= 1;
  Frame *frame = &state->history[state->history_count];
  const char *kind = frame->kind;
  if (strcmp(kind, "DISH") == 0) {
    remove_dish(state, frame->a);
  } else if (strcmp(kind, "BOX") == 0) {
    remove_box(state, frame->a);
  } else if (strcmp(kind, "PICK") == 0) {
    Box *box = find_box(state, frame->a);
    if (box != NULL) {
      int index = frame->index;
      if (index >= 0 && index < box->pick_count && box->picks[index] == frame->b) {
        int move = index;
        while (move + 1 < box->pick_count) {
          box->picks[move] = box->picks[move + 1];
          move += 1;
        }
        box->pick_count -= 1;
      } else {
        int fallback = pick_index(box, frame->b);
        if (fallback >= 0) {
          int shift = fallback;
          while (shift + 1 < box->pick_count) {
            box->picks[shift] = box->picks[shift + 1];
            shift += 1;
          }
          box->pick_count -= 1;
        }
      }
    }
  } else if (strcmp(kind, "DROP") == 0) {
    Box *box = find_box(state, frame->a);
    if (box != NULL) {
      int index = frame->index;
      if (index < 0 || index > box->pick_count) {
        index = box->pick_count;
      }
      if (box->pick_count < MAX_PICKS) {
        int move = box->pick_count;
        while (move > index) {
          box->picks[move] = box->picks[move - 1];
          move -= 1;
        }
        box->picks[index] = frame->b;
        box->pick_count += 1;
      }
    }
  } else if (strcmp(kind, "CONFIRM") == 0 || strcmp(kind, "CANCEL") == 0) {
    Box *box = find_box(state, frame->a);
    if (box != NULL) {
      restore_box(box, frame);
    }
  } else {
    return NULL;
  }
  return kind;
}
