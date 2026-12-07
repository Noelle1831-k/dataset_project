"use strict";

const domain = require("./domain");

function rankKey(frame) {
  return [-domain.frameArea(frame), -frame.border, frame.zorder, frame.photo];
}

function compareKeys(left, right) {
  for (let i = 0; i < 3; i += 1) {
    if (left[i] !== right[i]) {
      return left[i] < right[i] ? -1 : 1;
    }
  }
  if (left[3] === right[3]) {
    return 0;
  }
  return left[3] < right[3] ? -1 : 1;
}

function rankFrames(frames, limit) {
  if (limit <= 0 || frames.length === 0) {
    return [];
  }
  const ordered = frames.slice().sort((left, right) => compareKeys(rankKey(left), rankKey(right)));
  return ordered.slice(0, limit);
}

function filterFrames(frames, predicate) {
  const selected = [];
  for (let i = 0; i < frames.length; i += 1) {
    if (predicate(frames[i])) {
      selected.push(frames[i]);
    }
  }
  return selected;
}

function largestFrame(frames) {
  if (frames.length === 0) {
    return null;
  }
  let best = frames[0];
  for (let i = 1; i < frames.length; i += 1) {
    if (compareKeys(rankKey(frames[i]), rankKey(best)) < 0) {
      best = frames[i];
    }
  }
  return best;
}

function resolvePhoto(frames, photo) {
  for (let i = 0; i < frames.length; i += 1) {
    if (frames[i].photo === photo) {
      return frames[i];
    }
  }
  return null;
}

module.exports = { rankKey, compareKeys, rankFrames, filterFrames, largestFrame, resolvePhoto };
