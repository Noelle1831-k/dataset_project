"use strict";

const { MAX_TRACKS } = require("./domain");

function compareNames(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const tracks = new Map();

  function count() {
    return tracks.size;
  }

  function keyCount() {
    let total = 0;
    for (const track of tracks.values()) {
      total += track.keys.length;
    }
    return total;
  }

  function find(name) {
    return tracks.get(name);
  }

  function add(track) {
    if (tracks.has(track.name) || tracks.size >= MAX_TRACKS) {
      return false;
    }
    tracks.set(track.name, track);
    return true;
  }

  function addKey(track, key) {
    if (track.keys.some((item) => item.frame === key.frame)) {
      return false;
    }
    track.keys.push(key);
    track.keys.sort((left, right) => left.frame - right.frame);
    return true;
  }

  function removeKey(track, frame) {
    const at = track.keys.findIndex((key) => key.frame === frame);
    if (at < 0) {
      return false;
    }
    track.keys.splice(at, 1);
    return true;
  }

  function ordered() {
    return Array.from(tracks.values()).sort((left, right) =>
      compareNames(left.name, right.name));
  }

  function snapshot() {
    return ordered().map((track) => ({
      name: track.name,
      fps: track.fps,
      duration: track.duration,
      keys: track.keys.map((key) => ({ ...key }))
    }));
  }

  function restore(snap) {
    tracks.clear();
    for (const item of snap) {
      tracks.set(item.name, {
        name: item.name,
        fps: item.fps,
        duration: item.duration,
        keys: item.keys.map((key) => ({ ...key }))
      });
    }
  }

  return { count, keyCount, find, add, addKey, removeKey, ordered, snapshot, restore };
}

module.exports = { createRegistry, compareNames };
