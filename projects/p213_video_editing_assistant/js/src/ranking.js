"use strict";

const { clamp } = require("./store");

function scoreOf(item) {
  const base = item.quality * 100;
  const flowDistance = Math.abs(item.transition_ms - 500);
  const flow = 1000 - Math.min(1000, flowDistance);
  const targetCuts = Math.floor(item.duration_ms / 1000);
  const rhythmDistance = Math.abs(item.cuts - targetCuts) * 20;
  const rhythm = 1000 - Math.min(1000, rhythmDistance);
  const boost = item.boost * 10;
  const total = base + flow + rhythm + boost;
  return clamp(total, 0, 10000);
}

function rankCompare(left, right) {
  const scoreDelta = scoreOf(right) - scoreOf(left);
  if (scoreDelta !== 0) {
    return scoreDelta;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankedClips(store, wanted) {
  const clips = Array.from(store.items.values());
  if (wanted < 1 || clips.length === 0) {
    return [];
  }
  clips.sort(rankCompare);
  const limit = Math.min(wanted, clips.length);
  return clips.slice(0, limit);
}

module.exports = { scoreOf, rankCompare, rankedClips };
