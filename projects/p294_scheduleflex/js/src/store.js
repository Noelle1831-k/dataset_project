"use strict";

class Task {
  constructor(tid, title, priority, duration, deadline, start) {
    this.tid = tid;
    this.title = title;
    this.priority = priority;
    this.duration = duration;
    this.deadline = deadline;
    this.start = start === undefined ? -1 : start;
  }
}

function newStore() {
  return {
    tasks: new Map(),
    breaks: [],
    openMin: 540,
    closeMin: 1020,
    reverseCmds: []
  };
}

function findTask(st, tid) {
  const task = st.tasks.get(tid);
  if (task === undefined) {
    return null;
  }
  return task;
}

function allTasks(st) {
  return Array.from(st.tasks.values());
}

function unscheduledTasks(st) {
  const out = [];
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      out.push(task);
    }
  }
  return out;
}

function usableCapacity(st) {
  let span = st.closeMin - st.openMin;
  let consumed = 0;
  for (const pair of st.breaks) {
    consumed += pair[1] - pair[0];
  }
  return span - consumed;
}

function breakOverlap(st, start, end) {
  for (const pair of st.breaks) {
    if (start < pair[1] && pair[0] < end) {
      return true;
    }
  }
  return false;
}

function slotFree(st, start, end, ignoreId) {
  if (breakOverlap(st, start, end)) {
    return false;
  }
  for (const task of st.tasks.values()) {
    if (task.start < 0 || task.tid === ignoreId) {
      continue;
    }
    if (start < task.start + task.duration && task.start < end) {
      return false;
    }
  }
  return true;
}

function blockedEnd(st, start, end, ignoreId) {
  let jump = -1;
  for (const pair of st.breaks) {
    if (start < pair[1] && pair[0] < end) {
      if (pair[1] > jump) {
        jump = pair[1];
      }
    }
  }
  for (const task of st.tasks.values()) {
    if (task.start < 0 || task.tid === ignoreId) {
      continue;
    }
    if (start < task.start + task.duration && task.start < end) {
      const stop = task.start + task.duration;
      if (stop > jump) {
        jump = stop;
      }
    }
  }
  return jump;
}

function breaksOutside(st, openMin, closeMin) {
  for (const pair of st.breaks) {
    if (pair[0] < openMin || pair[1] > closeMin) {
      return true;
    }
  }
  return false;
}

function placementsOutside(st, openMin, closeMin) {
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      continue;
    }
    if (task.start < openMin || task.start + task.duration > closeMin) {
      return true;
    }
  }
  return false;
}

module.exports = {
  Task,
  newStore,
  findTask,
  allTasks,
  unscheduledTasks,
  usableCapacity,
  breakOverlap,
  slotFree,
  blockedEnd,
  breaksOutside,
  placementsOutside
};
