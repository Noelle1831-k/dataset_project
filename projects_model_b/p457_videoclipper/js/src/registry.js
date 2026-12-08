"use strict";

const { cloneClip } = require("./domain");

function own(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function createRegistry() {
  const clips = Object.create(null);

  function size() {
    return Object.keys(clips).length;
  }

  function has(id) {
    return own(clips, id);
  }

  function get(id) {
    return own(clips, id) ? clips[id] : undefined;
  }

  function put(clip) {
    clips[clip.id] = clip;
  }

  function remove(id) {
    if (!has(id)) return undefined;
    const removed = clips[id];
    delete clips[id];
    return removed;
  }

  function allClips() {
    return Object.keys(clips).map((id) => clips[id]);
  }

  function sourceCounts() {
    const counts = {};
    for (const clip of allClips()) {
      counts[clip.source] = (counts[clip.source] || 0) + 1;
    }
    return counts;
  }

  function snapshot() {
    const copy = Object.create(null);
    for (const id of Object.keys(clips)) copy[id] = cloneClip(clips[id]);
    return copy;
  }

  function restore(saved) {
    for (const id of Object.keys(clips)) delete clips[id];
    for (const id of Object.keys(saved)) clips[id] = cloneClip(saved[id]);
    return size();
  }

  return { size, has, get, put, remove, allClips, sourceCounts, snapshot, restore };
}

module.exports = { createRegistry };
