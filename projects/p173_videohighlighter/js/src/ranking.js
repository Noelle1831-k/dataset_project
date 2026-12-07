"use strict";

const query = require("./query");
const st = require("./store");

function duration(clip) {
  return clip.end - clip.start;
}

function rankCompare(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  const spanA = duration(a);
  const spanB = duration(b);
  if (spanA !== spanB) {
    return spanA - spanB;
  }
  if (a.start !== b.start) {
    return a.start - b.start;
  }
  return query.compareIds(a.id, b.id);
}

function overlaps(a, b) {
  if (a.start >= b.end) {
    return false;
  }
  if (b.start >= a.end) {
    return false;
  }
  return true;
}

function eligible(store) {
  const pool = [];
  for (const cid of query.sortedIds(store)) {
    const clip = st.getClip(store, cid);
    if (clip.score >= store.minScore) {
      pool.push(clip);
    }
  }
  pool.sort(rankCompare);
  return pool;
}

function selectReel(store) {
  const pool = eligible(store);
  const chosen = [];
  let total = 0;
  for (const clip of pool) {
    if (chosen.length >= store.maxClips) {
      break;
    }
    if (total >= store.targetMs) {
      break;
    }
    const span = duration(clip);
    if (total + span > store.targetMs) {
      continue;
    }
    let clash = false;
    for (const picked of chosen) {
      if (overlaps(clip, picked)) {
        clash = true;
        break;
      }
    }
    if (clash) {
      continue;
    }
    chosen.push(clip);
    total += span;
  }
  return { chosen: chosen, total: total };
}

function cmdBuild(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const picked = selectReel(store);
  let scoreSum = 0;
  for (const clip of picked.chosen) {
    scoreSum += clip.score;
  }
  const count = picked.chosen.length;
  let avg = 0;
  if (count > 0) {
    avg = Math.floor(scoreSum / count);
  }
  const skipped = st.clipCount(store) - count;
  const lines = ["REEL " + count + " " + picked.total + " " + scoreSum + " " + avg + " " + skipped];
  for (const clip of picked.chosen) {
    lines.push("H " + clip.id + " " + clip.start + " " + clip.end + " " + clip.score);
  }
  return lines;
}

module.exports = {
  duration: duration,
  rankCompare: rankCompare,
  overlaps: overlaps,
  eligible: eligible,
  selectReel: selectReel,
  cmdBuild: cmdBuild
};
