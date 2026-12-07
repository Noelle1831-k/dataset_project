"use strict";

const query = require("./query");
const st = require("./store");

function intervalPairs(clips) {
  let pairs = 0;
  const n = clips.length;
  let i = 0;
  while (i < n) {
    let j = i + 1;
    while (j < n) {
      const a = clips[i];
      const b = clips[j];
      if (a.start < b.end && b.start < a.end) {
        pairs += 1;
      }
      j += 1;
    }
    i += 1;
  }
  return pairs;
}

function medianScore(scores) {
  const n = scores.length;
  if (n === 0) {
    return -1;
  }
  if (n % 2 === 1) {
    return scores[(n - 1) / 2];
  }
  const lo = scores[n / 2 - 1];
  const hi = scores[n / 2];
  return Math.floor((lo + hi) / 2);
}

function cmdStats(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const clips = [];
  for (const cid of query.sortedIds(store)) {
    clips.push(st.getClip(store, cid));
  }
  const n = clips.length;
  let total = 0;
  let scoreSum = 0;
  let lo = -1;
  let hi = -1;
  const scores = [];
  for (const clip of clips) {
    total += clip.end - clip.start;
    scoreSum += clip.score;
    scores.push(clip.score);
    if (lo < 0 || clip.score < lo) {
      lo = clip.score;
    }
    if (hi < 0 || clip.score > hi) {
      hi = clip.score;
    }
  }
  let avg = 0;
  if (n > 0) {
    avg = Math.floor(scoreSum / n);
  }
  scores.sort((a, b) => a - b);
  const med = medianScore(scores);
  const pairs = intervalPairs(clips);
  return ["STATS " + n + " " + total + " " + lo + " " + hi + " " + avg + " " + med + " " + pairs];
}

module.exports = {
  intervalPairs: intervalPairs,
  medianScore: medianScore,
  cmdStats: cmdStats
};
