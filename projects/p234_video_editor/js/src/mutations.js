"use strict";

const { Clip } = require("./store");
const { MAX_OVERLAYS, truncDiv } = require("./parser");

function addClip(store, cid, start, duration, kind, gain) {
  if (store.find(cid) !== null) {
    return "DUP";
  }
  if (!store.insert(new Clip(cid, start, duration, kind, gain))) {
    return "LIMIT";
  }
  return null;
}

function trimClip(store, cid, duration) {
  const clip = store.find(cid);
  if (clip === null) {
    return "ID";
  }
  clip.duration = duration;
  return null;
}

function mergeClips(store, firstId, secondId, newId) {
  const first = store.find(firstId);
  const second = store.find(secondId);
  if (first === null || second === null) {
    return "ID";
  }
  if (store.find(newId) !== null) {
    return "DUP";
  }
  if (first.cid === second.cid || first.kind !== second.kind) {
    return "MERGE";
  }
  if (second.start !== first.start + first.duration) {
    return "MERGE";
  }
  const total = first.duration + second.duration;
  if (total > 1000000) {
    return "ARG";
  }
  const weightedGain = truncDiv(
    first.gain * first.duration + second.gain * second.duration, total);
  const merged = new Clip(newId, first.start, total, first.kind, weightedGain);
  merged.filter = first.filter;
  merged.intensity = truncDiv(
    first.intensity * first.duration + second.intensity * second.duration, total);
  merged.overlays = Math.min(MAX_OVERLAYS, first.overlays + second.overlays);
  store.clips = store.clips.filter((clip) => clip.cid !== firstId && clip.cid !== secondId);
  store.clips.push(merged);
  return null;
}

function effectClip(store, cid, filterName, intensity) {
  const clip = store.find(cid);
  if (clip === null) {
    return "ID";
  }
  clip.filter = filterName;
  clip.intensity = intensity;
  return null;
}

function audioClip(store, cid, gain) {
  const clip = store.find(cid);
  if (clip === null) {
    return "ID";
  }
  clip.gain = gain;
  return null;
}

function overlayClip(store, cid, count) {
  const clip = store.find(cid);
  if (clip === null) {
    return "ID";
  }
  clip.overlays = count;
  return null;
}

module.exports = { addClip, trimClip, mergeClips, effectClip, audioClip, overlayClip };
