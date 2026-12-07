"use strict";

function rankKey(task) {
  return [-task.priority, task.start, -task.duration, task.ident];
}

function compareTasks(a, b) {
  const left = rankKey(a);
  const right = rankKey(b);
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] - right[index];
    }
  }
  return 0;
}

function orderedTasks(tasks) {
  return tasks.slice().sort(compareTasks);
}

function topTasks(tasks, limit) {
  const ordered = orderedTasks(tasks);
  const capped = limit > ordered.length ? ordered.length : limit;
  return ordered.slice(0, capped);
}

function numberedTasks(tasks, limit) {
  const rows = [];
  const selected = topTasks(tasks, limit);
  let position = 0;
  for (const task of selected) {
    position += 1;
    rows.push([position, task]);
  }
  return rows;
}

function ranking(store, limit) {
  const rows = numberedTasks(store.allTasks(), limit);
  const lines = ["RANK " + rows.length];
  for (const row of rows) {
    lines.push("ITEM " + row[0] + " " + row[1].ident + " " +
      row[1].priority + " " + row[1].start);
  }
  return lines;
}

module.exports = { rankKey, compareTasks, orderedTasks, topTasks, ranking };
