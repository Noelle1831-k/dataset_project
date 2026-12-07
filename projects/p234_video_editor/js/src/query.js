"use strict";

function clipIntersects(clip, low, high) {
  return clip.start <= high && clip.end() >= low;
}

function compareClips(left, right) {
  if (left.start !== right.start) {
    return left.start - right.start;
  }
  return left.cid < right.cid ? -1 : left.cid > right.cid ? 1 : 0;
}

function collectRange(store, low, high) {
  const selected = store.clips.filter((clip) => clipIntersects(clip, low, high));
  selected.sort(compareClips);
  return selected;
}

function renderQuery(store, low, high) {
  const selected = collectRange(store, low, high);
  const total = selected.reduce((sum, clip) => sum + clip.duration, 0);
  console.log(`QUERY ${selected.length} ${total}`);
  for (const clip of selected) {
    console.log(`C ${clip.cid} ${clip.start} ${clip.duration} ${clip.kind} ` +
      `${clip.gain} ${clip.filter} ${clip.intensity} ${clip.overlays}`);
  }
  return { count: selected.length, total };
}

function filteredClips(store) {
  return store.clips.filter((clip) => clip.filter !== "none");
}

function kindCount(store, kind) {
  let count = 0;
  for (const clip of store.clips) {
    if (clip.kind === kind) {
      count += 1;
    }
  }
  return count;
}

module.exports = {
  clipIntersects, compareClips, collectRange, renderQuery, filteredClips, kindCount,
};
