"use strict";

const { fieldBounds, inRange, parseInteger, validField, validId } = require("./parser");
const { Track } = require("./store");

const FADE_MAX = 600000;

function loadTrack(store, args) {
  if (args.length !== 5) {
    return ["ERR SYNTAX", null];
  }
  const id = args[0];
  if (!validId(id)) {
    return ["ERR ARG", null];
  }
  const numbers = [];
  for (let i = 1; i <= 4; i += 1) {
    numbers.push(parseInteger(args[i]));
  }
  const fields = ["bpm", "pitch", "gain", "dur"];
  for (let i = 0; i < 4; i += 1) {
    const bounds = fieldBounds(fields[i]);
    if (!inRange(numbers[i], bounds[0], bounds[1])) {
      return ["ERR RANGE", null];
    }
  }
  if (store.has(id)) {
    return ["ERR DUP", null];
  }
  if (store.isFull()) {
    return ["ERR LIMIT", null];
  }
  const track = new Track(id, numbers[0], numbers[1], numbers[2], numbers[3]);
  store.put(track);
  return [null, track];
}

function setTrack(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX", null];
  }
  const id = args[0];
  if (!validId(id)) {
    return ["ERR ARG", null];
  }
  const field = args[1];
  if (!validField(field)) {
    return ["ERR ARG", null];
  }
  const value = parseInteger(args[2]);
  const bounds = fieldBounds(field);
  if (!inRange(value, bounds[0], bounds[1])) {
    return ["ERR RANGE", null];
  }
  const track = store.get(id);
  if (track === null) {
    return ["ERR UNKNOWN", null];
  }
  return [null, { track: track, field: field, value: value }];
}

function deleteTrack(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX", null];
  }
  const id = args[0];
  if (!validId(id)) {
    return ["ERR ARG", null];
  }
  const track = store.get(id);
  if (track === null) {
    return ["ERR UNKNOWN", null];
  }
  return [null, track];
}

function blendTracks(store, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX", null];
  }
  const outId = args[0];
  const leftId = args[1];
  const rightId = args[2];
  if (!validId(outId) || !validId(leftId) || !validId(rightId)) {
    return ["ERR ARG", null];
  }
  if (store.has(outId)) {
    return ["ERR DUP", null];
  }
  const left = store.get(leftId);
  const right = store.get(rightId);
  if (left === null || right === null) {
    return ["ERR UNKNOWN", null];
  }
  const fade = parseInteger(args[3]);
  if (fade === null) {
    return ["ERR ARG", null];
  }
  if (fade < 0 || fade > FADE_MAX) {
    return ["ERR RANGE", null];
  }
  const span = left.dur + right.dur;
  const bpm = Math.floor((left.bpm * left.dur + right.bpm * right.dur) / span);
  const gain = Math.floor((left.gain * left.dur + right.gain * right.dur) / span);
  let dur = left.dur + right.dur - fade;
  if (dur < 100) {
    dur = 100;
  }
  if (store.isFull()) {
    return ["ERR LIMIT", null];
  }
  const track = new Track(outId, bpm, left.pitch, gain, dur);
  return [null, track];
}

module.exports = { FADE_MAX, loadTrack, setTrack, deleteTrack, blendTracks };
