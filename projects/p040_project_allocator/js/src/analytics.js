"use strict";

const { STATUS_DONE } = require("./store");

function rating(store, counts) {
  const total = counts[0];
  const done = counts[1];
  if (total === 0) {
    return 0;
  }
  let weight_total = 0;
  let weight_done = 0;
  for (const ident of store.task_order) {
    const task = store.tasks[ident];
    const weight = task.priority * task.duration;
    weight_total += weight;
    if (task.status === STATUS_DONE) {
      weight_done += weight;
    }
  }
  const ratio = Math.floor((done * 100) / total);
  let weighted = 0;
  if (weight_total > 0) {
    weighted = Math.floor((weight_done * 100) / weight_total);
  }
  let score = Math.floor((ratio + weighted) / 2);
  if (score < 0) {
    score = 0;
  }
  if (score > 100) {
    score = 100;
  }
  return score;
}

function stats(store) {
  const counts = store.counts();
  const total = counts[0];
  const done = counts[1];
  const active = counts[2];
  const pending = counts[3];
  const blocked = counts[4];
  const score = rating(store, counts);
  const line = `STATS budget=${store.budget} spent=${store.spent} day=${store.day} tasks=${total} done=${done} active=${active} pending=${pending} blocked=${blocked} members=${store.member_order.length} rating=${score}`;
  return [null, [line]];
}

module.exports = { stats, rating };
