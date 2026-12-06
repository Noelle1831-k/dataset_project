"use strict";

// Read-only predicates: status filtering, listing and occurrence scans.

const store = require("./store");

const STATUS_TOKENS = {
  OPEN: store.STATUS_OPEN,
  CONFIRMED: store.STATUS_CONFIRMED,
  CANCELLED: store.STATUS_CANCELLED,
  ALL: -1,
};

function resolve_status(tok) {
  if (Object.prototype.hasOwnProperty.call(STATUS_TOKENS, tok)) {
    return STATUS_TOKENS[tok];
  }
  return null;
}

function status_counts(state) {
  const counts = [0, 0, 0];
  for (let i = 0; i < state.boxes.length; i += 1) {
    const code = state.boxes[i].status;
    if (code >= 0 && code < 3) {
      counts[code] += 1;
    } else {
      counts[0] += 1;
    }
  }
  return counts;
}

function select_boxes(state, status) {
  const picked = [];
  for (let i = 0; i < state.boxes.length; i += 1) {
    const box = state.boxes[i];
    if (status === -1 || box.status === status) {
      picked.push(box);
    }
  }
  picked.sort(function (left, right) {
    return left.id - right.id;
  });
  return picked;
}

function list_rows(state, status) {
  const rows = [];
  const boxes = select_boxes(state, status);
  for (let i = 0; i < boxes.length; i += 1) {
    const box = boxes[i];
    rows.push(String(box.id) + " " + box.user + " " + String(box.day) + " " +
      store.STATUS_NAMES[box.status] + " " + String(box.picks.length) + " " +
      String(box.total));
  }
  return rows;
}

function box_pick_total(state, status) {
  let total = 0;
  for (let i = 0; i < state.boxes.length; i += 1) {
    const box = state.boxes[i];
    if (status === -1 || box.status === status) {
      total += box.picks.length;
    }
  }
  return total;
}

module.exports = {
  STATUS_TOKENS,
  resolve_status,
  status_counts,
  select_boxes,
  list_rows,
  box_pick_total,
};
