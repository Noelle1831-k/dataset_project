"use strict";

function compareId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function compareTracks(mode) {
  return (left, right) => {
    if (mode === "score" && left.score !== right.score) {
      return right.score - left.score;
    }
    if (mode === "level" && left.level !== right.level) {
      return right.level - left.level;
    }
    if (mode === "key" && left.key !== right.key) {
      return left.key - right.key;
    }
    return compareId(left, right);
  };
}

function filterTracks(registry, filters, sortMode, top) {
  const low = filters.levelMin === undefined ? 0 : filters.levelMin;
  const high = filters.levelMax === undefined ? 100 : filters.levelMax;
  if (low > high) {
    return { tracks: [], error: "RANGE" };
  }
  const selected = registry.allTracks().filter((track) => {
    if (filters.key !== undefined && track.key !== filters.key) return false;
    if (filters.style !== undefined && track.style !== filters.style) return false;
    if (track.level < low || track.level > high) return false;
    return true;
  });
  selected.sort(compareTracks(sortMode));
  const capped = top === undefined ? selected : selected.slice(0, top);
  return { tracks: capped, error: null };
}

module.exports = { filterTracks, compareTracks };
