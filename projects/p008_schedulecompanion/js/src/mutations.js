"use strict";

const { FIELDS, parseInteger, checkRange } = require("./parser");
const { taskEnd, taskStatus } = require("./store");

function allocKey(task) {
  const weight = 100 - task.progress;
  return [-(task.priority * 100 + weight), task.duration, task.id];
}

function compareKeys(left, right) {
  let i = 0;
  while (i < left.length) {
    if (left[i] < right[i]) {
      return -1;
    }
    if (left[i] > right[i]) {
      return 1;
    }
    i += 1;
  }
  return 0;
}

function sortByKey(items, keyFn) {
  return items
    .map((item) => ({ item, key: keyFn(item) }))
    .sort((left, right) => compareKeys(left.key, right.key))
    .map((entry) => entry.item);
}

function overlaps(start, duration, intervals) {
  const end = start + duration;
  for (let i = 0; i < intervals.length; i += 1) {
    const left = intervals[i][0];
    const right = intervals[i][1];
    if (start < right && left < end) {
      return true;
    }
  }
  return false;
}

function greedyAssign(pending, intervals) {
  const queue = sortByKey(pending, allocKey);
  const assigned = [];
  let cursor = 0;
  let rounds = 0;
  while (queue.length > 0 && rounds <= pending.length) {
    rounds += 1;
    const retry = [];
    for (const task of queue) {
      const start = cursor;
      if (!overlaps(start, task.duration, intervals)) {
        task.slot = start > 0 ? start : 1;
        intervals.push([task.slot, taskEnd(task)]);
        cursor = taskEnd(task);
        assigned.push(task);
        continue;
      }
      let next = -1;
      for (const pair of intervals) {
        if (pair[1] >= start) {
          next = pair[1];
          break;
        }
      }
      cursor = next > cursor ? next : cursor + 1;
      retry.push(task);
    }
    queue.length = 0;
    queue.push(...retry);
  }
  return { assigned, lastEnd: cursor };
}

function doAdd(store, history, args, emit) {
  if (args.length !== 4) {
    emit("ERR ARGS");
    return;
  }
  const id = parseInteger(args[0]);
  if (id === null || id <= 0) {
    emit("ERR BAD_ID");
    return;
  }
  if (store.has(id)) {
    emit("ERR DUP_ID");
    return;
  }
  const priority = parseInteger(args[2]);
  const duration = parseInteger(args[3]);
  if (priority === null || duration === null) {
    emit("ERR BAD_INT");
    return;
  }
  if (!checkRange(priority, 0, 10) || !checkRange(duration, 1, 480)) {
    emit("ERR RANGE");
    return;
  }
  history.push("ADD", store.snapshot());
  store.add({ id, title: args[1], priority, duration, slot: 0, progress: 0 });
  emit(`OK ADD ${id} ${priority} ${duration}`);
}

function doSet(store, history, args, emit) {
  if (args.length !== 3) {
    emit("ERR ARGS");
    return;
  }
  const id = parseInteger(args[0]);
  if (id === null || id <= 0) {
    emit("ERR BAD_ID");
    return;
  }
  const field = args[1];
  if (!FIELDS.includes(field)) {
    emit("ERR FIELD");
    return;
  }
  const task = store.get(id);
  if (task === undefined) {
    emit("ERR NO_ID");
    return;
  }
  if (field === "title") {
    history.push("SET", store.snapshot());
    task.title = args[2];
    emit(`OK SET ${id} title ${args[2]}`);
    return;
  }
  const value = parseInteger(args[2]);
  if (value === null) {
    emit("ERR BAD_INT");
    return;
  }
  const limits = { priority: [0, 10], duration: [1, 480], slot: [0, 1440], progress: [0, 100] };
  const [lo, hi] = limits[field];
  if (!checkRange(value, lo, hi)) {
    emit("ERR RANGE");
    return;
  }
  let applied = value;
  if (field === "slot" && value > 0) {
    applied = store.freeSlot(task, value);
  }
  history.push("SET", store.snapshot());
  task[field] = applied;
  emit(`OK SET ${id} ${field} ${applied}`);
}

function doDel(store, history, args, emit) {
  if (args.length !== 1) {
    emit("ERR ARGS");
    return;
  }
  const id = parseInteger(args[0]);
  if (id === null || id <= 0) {
    emit("ERR BAD_ID");
    return;
  }
  if (!store.has(id)) {
    emit("ERR NO_ID");
    return;
  }
  history.push("DEL", store.snapshot());
  store.remove(id);
  emit(`OK DEL ${id}`);
}

function doAlloc(store, history, args, emit) {
  if (args.length !== 0) {
    emit("ERR ARGS");
    return;
  }
  history.push("ALLOC", store.snapshot());
  const intervals = [];
  for (const task of store.ordered()) {
    if (task.slot > 0) {
      intervals.push([task.slot, taskEnd(task)]);
    }
  }
  const pending = store.ordered().filter((task) => task.slot === 0);
  const result = greedyAssign(pending, intervals);
  const ordered = result.assigned.slice().sort((a, b) => a.id - b.id);
  for (const task of ordered) {
    emit(`ALLOC ${task.id} ${task.slot} ${taskEnd(task)}`);
  }
  emit(`ALLOC_DONE ${result.assigned.length} ${result.lastEnd}`);
}

function doProgress(store, history, args, emit) {
  if (args.length !== 2) {
    emit("ERR ARGS");
    return;
  }
  const id = parseInteger(args[0]);
  const delta = parseInteger(args[1]);
  if (id === null || delta === null) {
    emit("ERR BAD_INT");
    return;
  }
  if (id <= 0) {
    emit("ERR BAD_ID");
    return;
  }
  const task = store.get(id);
  if (task === undefined) {
    emit("ERR NO_ID");
    return;
  }
  history.push("PROGRESS", store.snapshot());
  let value = task.progress + delta;
  if (value > 100) {
    value = 100;
  } else if (value < 0) {
    value = 0;
  }
  task.progress = value;
  emit(`PROGRESS ${id} ${value} ${taskStatus(task)}`);
}

module.exports = { doAdd, doSet, doDel, doAlloc, doProgress, greedyAssign, overlaps, allocKey };
