"use strict";

function areaOf(frame) {
  return frame.w * frame.h;
}

function compareRank(left, right) {
  const areaLeft = areaOf(left);
  const areaRight = areaOf(right);
  if (areaLeft !== areaRight) {
    return areaRight - areaLeft;
  }
  if (left.lum !== right.lum) {
    return right.lum - left.lum;
  }
  if (left.fid < right.fid) {
    return -1;
  }
  if (left.fid > right.fid) {
    return 1;
  }
  return 0;
}

function orderForAlign(store) {
  const frames = store.frames.slice();
  frames.sort((left, right) => {
    if (left.x !== right.x) {
      return left.x - right.x;
    }
    if (left.y !== right.y) {
      return left.y - right.y;
    }
    if (left.fid < right.fid) {
      return -1;
    }
    return left.fid > right.fid ? 1 : 0;
  });
  return frames;
}

function rankFrames(store, limit) {
  const frames = store.frames.slice();
  frames.sort(compareRank);
  if (limit < frames.length) {
    frames.length = limit;
  }
  return frames;
}

function rankIds(store, limit) {
  const chosen = rankFrames(store, limit);
  const labels = [];
  for (const frame of chosen) {
    labels.push(frame.fid);
  }
  return labels;
}

module.exports = { areaOf, compareRank, orderForAlign, rankFrames, rankIds };
