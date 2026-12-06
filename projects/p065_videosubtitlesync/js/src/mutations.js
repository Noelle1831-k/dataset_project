"use strict";

const { parseBoundedInt, parseIdent, arity } = require("./parser");
const { MAX_OFFSET, MIN_BP, MAX_BP, Cue, effectiveDuration } = require("./store");

const HASH_MAX = 1000000000;
const TIME_MAX = 1000000000;
const OFFSET_LIMIT = 1000000;

function doLoad(store, log, args) {
  if (!arity(args, 4)) {
    return "ERR ARGS";
  }
  const tid = parseIdent(args[0]);
  const videoHash = parseBoundedInt(args[1], 1, HASH_MAX);
  const fps = parseBoundedInt(args[2], 1, 120);
  const cap = parseBoundedInt(args[3], 0, 2000);
  if (tid === null || videoHash === null || fps === null || cap === null) {
    return "ERR ARGS";
  }
  if (store.tracks.has(tid)) {
    return "ERR DUP";
  }
  const track = store.acquire(tid, videoHash, fps, cap);
  if (track === null) {
    return "ERR CAP";
  }
  log.push("load", tid, 0, 0);
  return "OK " + tid;
}

function doCue(store, log, args) {
  if (!arity(args, 4)) {
    return "ERR ARGS";
  }
  const tid = parseIdent(args[0]);
  const start = parseBoundedInt(args[1], 0, TIME_MAX);
  const end = parseBoundedInt(args[2], 1, TIME_MAX);
  const text = parseBoundedInt(args[3], 1, HASH_MAX);
  if (tid === null || start === null || end === null || text === null) {
    return "ERR ARGS";
  }
  if (start >= end) {
    return "ERR RANGE";
  }
  const track = store.find(tid);
  if (track === null) {
    return "ERR NOENT";
  }
  if (track.roomLeft() <= 0) {
    return "ERR CAP";
  }
  track.cues.push(new Cue(start, end, text));
  log.push("cue", tid, 0, 0);
  return "OK " + track.cues.length;
}

function doShift(store, log, args) {
  if (!arity(args, 2)) {
    return "ERR ARGS";
  }
  const tid = parseIdent(args[0]);
  const delta = parseBoundedInt(args[1], -OFFSET_LIMIT, OFFSET_LIMIT);
  if (tid === null || delta === null) {
    return "ERR ARGS";
  }
  const track = store.find(tid);
  if (track === null) {
    return "ERR NOENT";
  }
  const total = track.offset + delta;
  if (total < -MAX_OFFSET || total > MAX_OFFSET) {
    return "ERR RANGE";
  }
  const previous = track.offset;
  track.offset = total;
  log.push("shift", tid, previous, track.bp);
  return "OK " + total;
}

function doDrift(store, log, args) {
  if (!arity(args, 2)) {
    return "ERR ARGS";
  }
  const tid = parseIdent(args[0]);
  const factor = parseBoundedInt(args[1], MIN_BP, MAX_BP);
  if (tid === null || factor === null) {
    return "ERR ARGS";
  }
  const track = store.find(tid);
  if (track === null) {
    return "ERR NOENT";
  }
  if (track.bp === factor) {
    return "OK " + factor;
  }
  const previous = track.bp;
  track.bp = factor;
  log.push("drift", tid, track.offset, previous);
  return "OK " + factor;
}

function doDrop(store, log, args) {
  if (!arity(args, 1)) {
    return "ERR ARGS";
  }
  const tid = parseIdent(args[0]);
  if (tid === null) {
    return "ERR ARGS";
  }
  const track = store.find(tid);
  if (track === null) {
    return "ERR NOENT";
  }
  track.state = 0;
  log.push("drop", tid, 0, 0);
  return "OK " + store.activeCount();
}

module.exports = { doLoad, doCue, doShift, doDrift, doDrop };
