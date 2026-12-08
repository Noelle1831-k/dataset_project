"use strict";

const FIELDS = ["exposure", "width", "height", "rotation", "overlap", "tint"];

function fieldValue(frame, name) {
  return frame[name];
}

function filterFrames(frames, field, low, high, sortField, descending, limit) {
  const matched = frames.filter((frame) => {
    const value = fieldValue(frame, field);
    return value >= low && value <= high;
  });
  matched.sort((left, right) => {
    const a = fieldValue(left, sortField);
    const b = fieldValue(right, sortField);
    if (a !== b) return descending ? b - a : a - b;
    if (left.fid < right.fid) return -1;
    if (left.fid > right.fid) return 1;
    return 0;
  });
  if (limit > 0 && matched.length > limit) return matched.slice(0, limit);
  return matched;
}

function ranking(projects) {
  return projects.slice().sort((left, right) => {
    if (left.quality !== right.quality) return right.quality - left.quality;
    if (left.pixels !== right.pixels) return right.pixels - left.pixels;
    if (left.pid < right.pid) return -1;
    if (left.pid > right.pid) return 1;
    return 0;
  });
}

function rankOf(projects, pid) {
  const ordered = ranking(projects);
  for (let index = 0; index < ordered.length; index += 1) {
    if (ordered[index].pid === pid) return index + 1;
  }
  return 0;
}

function bestProject(projects) {
  if (projects.length === 0) return undefined;
  return ranking(projects)[0];
}

module.exports = { FIELDS, fieldValue, filterFrames, ranking, rankOf, bestProject };
