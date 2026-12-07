"use strict";

const { Track } = require("./store");
const { parseTrackArgs, parseId } = require("./parser");

function addTrack(store, history, args) {
  if (args.length !== 6) {
    return "ERR ARGS";
  }
  const fields = parseTrackArgs(args);
  if (fields === null) {
    return "ERR RANGE";
  }
  if (store.has(fields[0])) {
    return "ERR EXISTS";
  }
  const track = new Track(fields[0], fields[1], fields[2],
    fields[3], fields[4], fields[5]);
  store.add(track);
  history.record("ADD", track.id, null);
  return track;
}

function updateTrack(store, history, args) {
  if (args.length !== 6) {
    return "ERR ARGS";
  }
  const fields = parseTrackArgs(args);
  if (fields === null) {
    return "ERR RANGE";
  }
  const old = store.get(fields[0]);
  if (old === null) {
    return "ERR NOT_FOUND";
  }
  const before = old.copy();
  old.bpm = fields[1];
  old.energy = fields[2];
  old.acoustic = fields[3];
  old.valence = fields[4];
  old.duration = fields[5];
  history.record("UPDATE", old.id, before);
  return old;
}

function deleteTrack(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const trackId = parseId(args[0]);
  if (trackId === null) {
    return "ERR RANGE";
  }
  const old = store.get(trackId);
  if (old === null) {
    return "ERR NOT_FOUND";
  }
  const before = old.copy();
  store.remove(trackId);
  history.record("DEL", trackId, before);
  return trackId;
}

module.exports = { addTrack, updateTrack, deleteTrack };
