"use strict";

function compare(a, b) {
  if (a.rating > b.rating) {
    return -1;
  }
  if (a.rating < b.rating) {
    return 1;
  }
  if (a.fid < b.fid) {
    return -1;
  }
  if (a.fid > b.fid) {
    return 1;
  }
  return 0;
}

function seedList(frames) {
  const result = [];
  for (const frame of frames) {
    let pos = result.length;
    for (let i = 0; i < result.length; i += 1) {
      if (compare(frame, result[i]) < 0) {
        pos = i;
        break;
      }
    }
    result.splice(pos, 0, frame);
  }
  return result;
}

function selectTop(frames, k) {
  const pool = frames.slice();
  const chosen = [];
  while (chosen.length < k && pool.length > 0) {
    let best = 0;
    for (let i = 1; i < pool.length; i += 1) {
      if (compare(pool[i], pool[best]) < 0) {
        best = i;
      }
    }
    chosen.push(pool.splice(best, 1)[0]);
  }
  return chosen;
}

function rank(store, k) {
  if (k <= 0 || k > 100) {
    return { head: "ERR RANGE", lines: [] };
  }
  const pool = store.allFrames();
  let candidates;
  if (pool.length > 64) {
    const sorted = seedList(pool);
    candidates = sorted.slice(0, Math.min(sorted.length, k + 8));
  } else {
    candidates = seedList(pool);
  }
  const chosen = selectTop(candidates, k);
  const lines = [];
  let pos = 1;
  for (const frame of chosen) {
    lines.push("#" + String(pos) + " " + frame.fid + " " + String(frame.rating));
    pos += 1;
  }
  return { head: "RANK " + String(chosen.length), lines };
}

module.exports = { rank, compare, seedList, selectTop };
