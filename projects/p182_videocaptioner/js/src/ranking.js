"use strict";

const parser = require("./parser");
const store = require("./store");

function wordCount(text) {
  let count = 0;
  for (const word of text.split(/\s+/)) {
    if (word.length > 0) {
      count += 1;
    }
  }
  return count;
}

function segmentScore(seg) {
  const span = seg.end - seg.start;
  return span * (wordCount(seg.text) + 1);
}

function rankSegments(segments, limit) {
  const scored = segments.map((seg) => [segmentScore(seg), seg]);
  scored.sort((left, right) => {
    if (left[0] !== right[0]) {
      return right[0] - left[0];
    }
    if (left[1].start !== right[1].start) {
      return left[1].start - right[1].start;
    }
    return left[1].sid - right[1].sid;
  });
  const take = Math.min(limit, scored.length);
  return scored.slice(0, take);
}

function handleRank(st, rest) {
  const parts = parser.tokens(rest);
  if (parts.length !== 2) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const video = store.getVideo(st, vid);
  if (video === null) {
    return ["ERR NOVID"];
  }
  const limit = parser.parseIntStrict(parts[1]);
  if (limit === null || limit < 1) {
    return ["ERR ARGS"];
  }
  const chosen = rankSegments(store.sortedSegments(video), limit);
  const lines = ["OK RANK " + chosen.length];
  let position = 1;
  for (const pair of chosen) {
    lines.push("TOP " + position + " " + pair[1].sid + " " + pair[0]);
    position += 1;
  }
  return lines;
}

module.exports = { wordCount, segmentScore, rankSegments, handleRank };
