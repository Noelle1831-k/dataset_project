"use strict";

// Undo stack: frame recording plus inverse replay of every mutation kind.

const store = require("./store");

function record(state, frame) {
  if (state.history.length >= store.MAX_HISTORY) {
    return false;
  }
  state.history.push(frame);
  return true;
}

function stack_depth(state) {
  return state.history.length;
}

function restore_box(box, frame) {
  box.status = frame.prev_status;
  box.subtotal = frame.prev_subtotal;
  box.total = frame.prev_total;
  box.slot = frame.prev_slot;
  return true;
}

function undo_last(state) {
  if (state.history.length === 0) {
    return null;
  }
  const frame = state.history.pop();
  const kind = frame.kind;
  if (kind === "DISH") {
    store.remove_dish(state, frame.a);
  } else if (kind === "BOX") {
    store.remove_box(state, frame.a);
  } else if (kind === "PICK") {
    const box = store.find_box(state, frame.a);
    if (box !== null) {
      const index = frame.index;
      if (index >= 0 && index < box.picks.length && box.picks[index] === frame.b) {
        box.picks.splice(index, 1);
      } else {
        const fallback = store.pick_index(box, frame.b);
        if (fallback >= 0) {
          box.picks.splice(fallback, 1);
        }
      }
    }
  } else if (kind === "DROP") {
    const box = store.find_box(state, frame.a);
    if (box !== null) {
      let index = frame.index;
      if (index < 0 || index > box.picks.length) {
        index = box.picks.length;
      }
      box.picks.splice(index, 0, frame.b);
    }
  } else if (kind === "CONFIRM" || kind === "CANCEL") {
    const box = store.find_box(state, frame.a);
    if (box !== null) {
      restore_box(box, frame);
    }
  } else {
    return null;
  }
  return kind;
}

module.exports = { record, stack_depth, restore_box, undo_last };
