"use strict";

const store = require("./store");

function urgency(task) {
  return task.priority * 100000 + (task.deadline - task.duration);
}

function rankPending(st, want) {
  const pending = store.unscheduledTasks(st);
  pending.sort(function (a, b) {
    const first = urgency(b) - urgency(a);
    if (first !== 0) {
      return first;
    }
    if (a.deadline !== b.deadline) {
      return a.deadline - b.deadline;
    }
    if (a.tid < b.tid) {
      return -1;
    }
    if (a.tid > b.tid) {
      return 1;
    }
    return 0;
  });
  let limit = want;
  if (limit > pending.length) {
    limit = pending.length;
  }
  const rows = [];
  let index = 0;
  while (index < limit) {
    const task = pending[index];
    rows.push({ pos: index + 1, task, score: urgency(task) });
    index += 1;
  }
  return rows;
}

function findEarliestSlot(st, task) {
  let latest = st.closeMin - task.duration;
  const deadlineBound = task.deadline - task.duration;
  if (deadlineBound < latest) {
    latest = deadlineBound;
  }
  if (latest < st.openMin) {
    return -1;
  }
  let cursor = st.openMin;
  while (cursor <= latest) {
    if (store.slotFree(st, cursor, cursor + task.duration, task.tid)) {
      return cursor;
    }
    const jump = store.blockedEnd(st, cursor, cursor + task.duration, task.tid);
    if (jump <= cursor) {
      cursor += 1;
      continue;
    }
    cursor = jump;
  }
  return -1;
}

function topScore(st) {
  const pending = store.unscheduledTasks(st);
  if (pending.length === 0) {
    return 0;
  }
  let best = urgency(pending[0]);
  for (const task of pending) {
    const value = urgency(task);
    if (value > best) {
      best = value;
    }
  }
  return best;
}

module.exports = { urgency, rankPending, findEarliestSlot, topScore };
