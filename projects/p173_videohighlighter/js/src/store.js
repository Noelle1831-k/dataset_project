"use strict";

const CAPACITY = 200;
const DEFAULT_TARGET_MS = 60000;
const DEFAULT_MAX_CLIPS = 10;
const DEFAULT_MIN_SCORE = 0;

function newStore() {
  return {
    clips: new Map(),
    targetMs: DEFAULT_TARGET_MS,
    maxClips: DEFAULT_MAX_CLIPS,
    minScore: DEFAULT_MIN_SCORE
  };
}

function clipCount(store) {
  return store.clips.size;
}

function hasClip(store, cid) {
  return store.clips.has(cid);
}

function getClip(store, cid) {
  const clip = store.clips.get(cid);
  if (clip === undefined) {
    return null;
  }
  return clip;
}

function putClip(store, clip) {
  store.clips.set(clip.id, clip);
}

function dropClip(store, cid) {
  if (store.clips.has(cid)) {
    store.clips.delete(cid);
    return true;
  }
  return false;
}

function clipIds(store) {
  const ids = [];
  store.clips.forEach((value, key) => {
    ids.push(key);
  });
  return ids;
}

function setConfig(store, targetMs, maxClips, minScore) {
  store.targetMs = targetMs;
  store.maxClips = maxClips;
  store.minScore = minScore;
}

function snapshot(store) {
  const copy = new Map();
  store.clips.forEach((clip, cid) => {
    copy.set(cid, { id: clip.id, start: clip.start, end: clip.end, score: clip.score });
  });
  return { clips: copy, targetMs: store.targetMs, maxClips: store.maxClips, minScore: store.minScore };
}

function restore(store, snap) {
  const fresh = new Map();
  snap.clips.forEach((clip, cid) => {
    fresh.set(cid, { id: clip.id, start: clip.start, end: clip.end, score: clip.score });
  });
  store.clips = fresh;
  store.targetMs = snap.targetMs;
  store.maxClips = snap.maxClips;
  store.minScore = snap.minScore;
}

module.exports = {
  CAPACITY: CAPACITY,
  newStore: newStore,
  clipCount: clipCount,
  hasClip: hasClip,
  getClip: getClip,
  putClip: putClip,
  dropClip: dropClip,
  clipIds: clipIds,
  setConfig: setConfig,
  snapshot: snapshot,
  restore: restore
};
