"use strict";

function compareFlex(a, b) {
  if (a.prio !== b.prio) {
    return b.prio - a.prio;
  }
  if (a.dur !== b.dur) {
    return b.dur - a.dur;
  }
  return a.tid - b.tid;
}

function rankCandidates(store) {
  const fixed = [];
  const flex = [];
  for (const tid of store.order) {
    const task = store.get(tid);
    if (task === null) {
      continue;
    }
    if (task.fixed === 1) {
      fixed.push(task);
    } else {
      flex.push(task);
    }
  }
  fixed.sort((a, b) => a.tid - b.tid);
  flex.sort(compareFlex);
  const queue = [];
  for (const task of fixed) {
    queue.push(task);
  }
  for (const task of flex) {
    queue.push(task);
  }
  return queue;
}

function fits(work, used, brk, dur, placedCount) {
  const cost = placedCount === 0 ? dur : brk + dur;
  return used + cost <= work;
}

function pack(store) {
  const queue = rankCandidates(store);
  const placed = [];
  let used = 0;
  let skipped = 0;
  for (const task of queue) {
    if (fits(store.work, used, store.brk, task.dur, placed.length)) {
      let start = used;
      if (placed.length > 0) {
        start += store.brk;
      }
      const end = start + task.dur;
      placed.push([task.tid, start, end]);
      used = end;
    } else {
      skipped += 1;
      continue;
    }
  }
  return { placed: placed, used: used, skipped: skipped };
}

function renderPlan(store) {
  const plan = pack(store);
  const placed = plan.placed;
  let left = store.work - plan.used;
  if (left < 0) {
    left = 0;
  }
  const lines = ["PLAN " + placed.length + " " + plan.used + " " + left];
  for (const row of placed) {
    lines.push("S " + row[0] + " " + row[1] + " " + row[2]);
  }
  return lines;
}

function topK(store, k) {
  const queue = rankCandidates(store);
  const picked = [];
  let limit = k;
  if (limit > queue.length) {
    limit = queue.length;
  }
  let idx = 0;
  while (idx < limit) {
    picked.push(queue[idx]);
    idx += 1;
  }
  return picked;
}

module.exports = { rankCandidates, pack, renderPlan, topK, fits };
