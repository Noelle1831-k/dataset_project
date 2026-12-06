"use strict";

const store = require("./store");

function rankKey(left, right) {
  if (left.priority !== right.priority) {
    return right.priority - left.priority;
  }
  if (left.duration !== right.duration) {
    return right.duration - left.duration;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortedTasks(db) {
  const ordered = store.allTasks(db);
  ordered.sort(rankKey);
  return ordered;
}

function topK(db, limit) {
  const ordered = sortedTasks(db);
  const picked = [];
  let index = 0;
  while (index < ordered.length && index < limit) {
    picked.push(ordered[index]);
    index += 1;
  }
  return picked;
}

function rankRows(rows) {
  const labelled = [];
  let position = 1;
  for (let i = 0; i < rows.length; i += 1) {
    labelled.push({ position: position, task: rows[i] });
    position += 1;
  }
  return labelled;
}

module.exports = { rankKey, sortedTasks, topK, rankRows };
