"use strict";

const store = require("./store");
const history = require("./history");

function addTask(st, tid, title, priority, duration, deadline) {
  if (store.findTask(st, tid) !== null) {
    return "DUP";
  }
  const task = new store.Task(tid, title, priority, duration, deadline, -1);
  st.tasks.set(tid, task);
  history.record(st, "ADD", { tid });
  return "";
}

function deleteTask(st, tid) {
  const task = store.findTask(st, tid);
  if (task === null) {
    return "NOENT";
  }
  const record = {
    tid: task.tid,
    title: task.title,
    priority: task.priority,
    duration: task.duration,
    deadline: task.deadline,
    start: task.start
  };
  history.record(st, "DEL", record);
  st.tasks.delete(tid);
  return "";
}

function placeTask(st, tid, start, op) {
  const task = store.findTask(st, tid);
  if (task === null) {
    return "NOENT";
  }
  if (start < st.openMin || start + task.duration > st.closeMin) {
    return "HOURS";
  }
  if (!store.slotFree(st, start, start + task.duration, tid)) {
    return "OVERLAP";
  }
  if (task.start === start) {
    return "STATE";
  }
  const previous = task.start;
  task.start = start;
  history.record(st, op, { tid, prev: previous });
  return "";
}

function setHours(st, openMin, closeMin) {
  if (openMin < 0 || openMin >= closeMin || closeMin > 1440) {
    return "ARG";
  }
  if (store.breaksOutside(st, openMin, closeMin)) {
    return "STATE";
  }
  if (store.placementsOutside(st, openMin, closeMin)) {
    return "STATE";
  }
  const oldOpen = st.openMin;
  const oldClose = st.closeMin;
  st.openMin = openMin;
  st.closeMin = closeMin;
  history.record(st, "HOURS", { open: oldOpen, close: oldClose });
  return "";
}

function addBreak(st, start, end) {
  if (start < st.openMin || end > st.closeMin || start >= end) {
    return "HOURS";
  }
  if (store.breakOverlap(st, start, end)) {
    return "OVERLAP";
  }
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      continue;
    }
    if (start < task.start + task.duration && task.start < end) {
      return "OVERLAP";
    }
  }
  st.breaks.push([start, end]);
  history.record(st, "BREAK", { index: st.breaks.length - 1 });
  return "";
}

function overrunMinutes(task) {
  const end = task.start + task.duration;
  return end > task.deadline ? end - task.deadline : 0;
}

module.exports = { addTask, deleteTask, placeTask, setHours, addBreak, overrunMinutes };
