"use strict";

const history = require("./history");
const {
  inRange,
  parseInteger,
  validId,
  validStyle,
  validTitle,
} = require("./parser");
const {
  MAX_PUSH,
  MAX_SAMPLES,
  addTrack,
  amplitudeOk,
  dropTrack,
  getTrack,
  hasTrack,
  makeTrack,
} = require("./store");

function opDef(store, hist, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const tid = args[0];
  const title = args[1];
  const style = args[3];
  if (!validId(tid) || !validTitle(title) || !validStyle(style)) {
    return "ERR ARG";
  }
  const rate = parseInteger(args[2]);
  if (!inRange(rate, 8000, 192000)) {
    return "ERR ARG";
  }
  if (hasTrack(store, tid)) {
    return "ERR DUPLICATE";
  }
  if (!addTrack(store, makeTrack(tid, title, rate, style))) {
    return "ERR FULL";
  }
  history.recordDef(hist, tid);
  return "OK DEF " + tid;
}

function opPush(store, hist, args) {
  if (args.length < 2 || args.length > MAX_PUSH + 1) {
    return "ERR SYNTAX";
  }
  const tid = args[0];
  const values = [];
  for (let index = 1; index < args.length; index += 1) {
    const value = parseInteger(args[index]);
    if (value === null) {
      return "ERR ARG";
    }
    values.push(value);
  }
  for (const value of values) {
    if (!amplitudeOk(value)) {
      return "ERR RANGE";
    }
  }
  const track = getTrack(store, tid);
  if (track === null) {
    return "ERR NOT_FOUND";
  }
  if (track.samples.length + values.length > MAX_SAMPLES) {
    return "ERR FULL";
  }
  const prev = track.samples.length;
  track.samples.push(...values);
  history.recordPush(hist, tid, prev);
  return "OK PUSH " + tid + " " + values.length + " " + track.samples.length;
}

function opView(store, hist, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const tid = args[0];
  const zoom = parseInteger(args[1]);
  const pan = parseInteger(args[2]);
  const rot = parseInteger(args[3]);
  if (
    !inRange(zoom, 100, 1600) ||
    !inRange(pan, 0, 100000) ||
    !inRange(rot, -180, 180)
  ) {
    return "ERR RANGE";
  }
  const track = getTrack(store, tid);
  if (track === null) {
    return "ERR NOT_FOUND";
  }
  history.recordView(hist, tid, track.zoom, track.pan, track.rot);
  track.zoom = zoom;
  track.pan = pan;
  track.rot = rot;
  return "OK VIEW " + tid + " " + zoom + " " + pan + " " + rot;
}

function opDrop(store, hist, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const tid = args[0];
  const track = getTrack(store, tid);
  if (track === null) {
    return "ERR NOT_FOUND";
  }
  history.recordDrop(hist, track);
  dropTrack(store, tid);
  return "OK DROP " + tid;
}

module.exports = {
  opDef,
  opPush,
  opView,
  opDrop,
};
