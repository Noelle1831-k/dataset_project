"use strict";

const { Track } = require("./store");

function addTrack(store, history, trackId, features) {
  if (store.has(trackId)) {
    return { ok: false, payload: "DUP_ID" };
  }
  const track = new Track(trackId, features[0], features[1], features[2], features[3]);
  history.recordAdd(trackId, store.get(trackId));
  store.put(track);
  return { ok: true, payload: track };
}

function setTrack(store, history, trackId, features) {
  const existing = store.get(trackId);
  if (existing === null) {
    return { ok: false, payload: "NO_ID" };
  }
  history.recordSet(trackId, existing);
  const replacement = new Track(trackId, features[0], features[1], features[2], features[3]);
  store.put(replacement);
  return { ok: true, payload: replacement };
}

function deleteTrack(store, history, trackId) {
  const existing = store.get(trackId);
  if (existing === null) {
    return { ok: false, payload: "NO_ID" };
  }
  history.recordDel(trackId, existing);
  store.remove(trackId);
  return { ok: true, payload: trackId };
}

function applySnapshot(store, trackId, snapshot) {
  if (snapshot === null || snapshot === undefined) {
    if (store.has(trackId)) {
      store.remove(trackId);
    }
    return "del";
  }
  store.put(snapshot.copy());
  return "put";
}

function invariantOk(track) {
  if (track === null) {
    return false;
  }
  if (track.trackId.length === 0) {
    return false;
  }
  if (track.tempo < 30 || track.tempo > 300) {
    return false;
  }
  const rest = track.features().slice(1);
  for (const value of rest) {
    if (value < 0 || value > 100) {
      return false;
    }
  }
  return track.score >= 0;
}

module.exports = { addTrack, setTrack, deleteTrack, applySnapshot, invariantOk };
