"use strict";

const { clipLength } = require("./domain");

function sortValue(clip, sortKey) {
  if (sortKey === "len") return clipLength(clip);
  if (sortKey === "start") return clip.startMs;
  if (sortKey === "end") return clip.endMs;
  if (sortKey === "priority") return clip.priority;
  if (sortKey === "score") return clip.scoreBp;
  return clip.id;
}

function compareClips(left, right, sortKey, descending) {
  const a = sortValue(left, sortKey);
  const b = sortValue(right, sortKey);
  if (a < b) return descending ? 1 : -1;
  if (a > b) return descending ? -1 : 1;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function orderClips(clips, sortKey, descending) {
  return clips
    .slice()
    .sort((left, right) => compareClips(left, right, sortKey, descending));
}

function selectClips(registry, source, minLen, maxLen, sortKey, order, limit) {
  const matches = registry.allClips().filter((clip) => {
    if (source !== "*" && clip.source !== source) return false;
    const length = clipLength(clip);
    return length >= minLen && length <= maxLen;
  });
  const ordered = orderClips(matches, sortKey, order === "desc");
  return { total: ordered.length, rows: ordered.slice(0, limit) };
}

module.exports = { sortValue, orderClips, selectClips };
