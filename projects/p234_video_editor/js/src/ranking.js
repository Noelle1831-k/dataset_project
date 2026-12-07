"use strict";

const { FILTER_WEIGHTS, truncDiv } = require("./parser");

function scoreClip(clip) {
  const durationPart = Math.floor(clip.duration / 10);
  const filterPart = Math.floor((clip.intensity * FILTER_WEIGHTS[clip.filter]) / 10000);
  const overlayPart = clip.overlays * 120;
  const audioPart = truncDiv(clip.gain, 10);
  return durationPart + filterPart + overlayPart + audioPart;
}

function compareRanked(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.clip.start !== right.clip.start) {
    return left.clip.start - right.clip.start;
  }
  return left.clip.cid < right.clip.cid ? -1 : left.clip.cid > right.clip.cid ? 1 : 0;
}

function rankItems(store, limit) {
  const ranked = store.clips.map((clip) => ({ score: scoreClip(clip), clip }));
  ranked.sort(compareRanked);
  return ranked.slice(0, Math.min(limit, ranked.length));
}

function bestClip(store) {
  const ranked = rankItems(store, 1);
  return ranked.length === 0 ? null : ranked[0].clip;
}

function renderRank(store, limit) {
  const ranked = rankItems(store, limit);
  console.log(`RANK ${ranked.length}`);
  for (const item of ranked) {
    console.log(`R ${item.clip.cid} ${item.score}`);
  }
  return ranked.length;
}

module.exports = { scoreClip, compareRanked, rankItems, bestClip, renderRank };
