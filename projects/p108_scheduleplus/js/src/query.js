"use strict";

const storeLib = require("./store");

function intersects(task, start, end) {
  return task.start < end && storeLib.endOf(task) > start;
}

function listWindow(store, start, end) {
  const rows = [];
  for (const task of store.allTasks()) {
    if (intersects(task, start, end)) {
      rows.push(task);
    }
  }
  rows.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function overlapPair(a, b) {
  return a.start < storeLib.endOf(b) && b.start < storeLib.endOf(a);
}

function conflictPairs(store) {
  const tasks = store.allTasks().slice();
  tasks.sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
  const pairs = [];
  let i = 0;
  while (i < tasks.length) {
    let j = i + 1;
    while (j < tasks.length) {
      if (overlapPair(tasks[i], tasks[j])) {
        pairs.push([tasks[i].id, tasks[j].id]);
      }
      j += 1;
    }
    i += 1;
  }
  pairs.sort((a, b) => {
    if (a[0] !== b[0]) {
      return a[0] < b[0] ? -1 : 1;
    }
    return a[1] < b[1] ? -1 : a[1] > b[1] ? 1 : 0;
  });
  return pairs;
}

module.exports = { intersects, listWindow, overlapPair, conflictPairs };
