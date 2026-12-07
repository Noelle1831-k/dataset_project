"use strict";

// Deterministic multi-key ranking and weighted interval planning.

function better(left, right) {
  for (let i = 0; i < 3; i += 1) {
    if (left[i] !== right[i]) {
      return left[i] > right[i];
    }
  }
  return false;
}

function topK(st, k) {
  const rows = st.values();
  rows.sort((a, b) => {
    if (a.prio !== b.prio) {
      return b.prio - a.prio;
    }
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.tid - b.tid;
  });
  if (k < rows.length) {
    return rows.slice(0, k);
  }
  return rows;
}

function planWindow(st, lo, hi) {
  const candidates = [];
  for (const task of st.values()) {
    if (task.start >= lo && task.end() <= hi) {
      candidates.push(task);
    }
  }
  candidates.sort((a, b) => a.tid - b.tid);
  const span = hi - lo + 1;
  const best = new Array(span);
  const choice = new Array(span);
  best[0] = [0, 0, 0];
  for (let offset = 1; offset < span; offset += 1) {
    const minute = lo + offset;
    let pick = best[offset - 1];
    let pickTask = null;
    for (const task of candidates) {
      if (task.end() !== minute) {
        continue;
      }
      const prev = best[task.start - lo];
      const score = [prev[0] + task.prio, prev[1] - task.dur, prev[2] - 1];
      if (better(score, pick)) {
        pick = score;
        pickTask = task;
      }
    }
    best[offset] = pick;
    choice[offset] = pickTask;
  }
  const selected = [];
  let offset = span - 1;
  while (offset > 0) {
    const task = choice[offset];
    if (task !== null && task !== undefined) {
      selected.push(task);
      offset = task.start - lo;
    } else {
      offset -= 1;
    }
  }
  selected.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.tid - b.tid;
  });
  const score = best[span - 1];
  return [selected, score[0], -score[1], -score[2]];
}

module.exports = { better, topK, planWindow };
