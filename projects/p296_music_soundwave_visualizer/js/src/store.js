"use strict";

const { AMP_MIN, AMP_MAX } = require("./parser");

const MAX_TRACKS = 64;
const MAX_SAMPLES = 512;
const MAX_HISTORY = 256;
const MAX_PUSH = 32;

function initStore() {
  return { tracks: new Map(), order: [] };
}

function makeTrack(tid, title, rate, style) {
  return {
    id: tid,
    title: title,
    rate: rate,
    style: style,
    zoom: 100,
    pan: 0,
    rot: 0,
    samples: [],
  };
}

function cloneTrack(track) {
  return {
    id: track.id,
    title: track.title,
    rate: track.rate,
    style: track.style,
    zoom: track.zoom,
    pan: track.pan,
    rot: track.rot,
    samples: track.samples.slice(),
  };
}

function getTrack(store, tid) {
  if (!store.tracks.has(tid)) {
    return null;
  }
  return store.tracks.get(tid);
}

function hasTrack(store, tid) {
  return store.tracks.has(tid);
}

function addTrack(store, track) {
  if (store.tracks.size >= MAX_TRACKS || store.tracks.has(track.id)) {
    return false;
  }
  store.tracks.set(track.id, track);
  store.order.push(track.id);
  return true;
}

function dropTrack(store, tid) {
  if (!store.tracks.has(tid)) {
    return null;
  }
  const track = store.tracks.get(tid);
  store.tracks.delete(tid);
  store.order = store.order.filter((entry) => entry !== tid);
  return track;
}

function amplitudeOk(value) {
  return value !== null && value >= AMP_MIN && value <= AMP_MAX;
}

module.exports = {
  MAX_TRACKS,
  MAX_SAMPLES,
  MAX_HISTORY,
  MAX_PUSH,
  initStore,
  makeTrack,
  cloneTrack,
  getTrack,
  hasTrack,
  addTrack,
  dropTrack,
  amplitudeOk,
};
