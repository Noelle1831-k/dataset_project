"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function handleAddvid(st, tokens) {
  if (tokens.length !== 5) {
    return "ERR ARGS";
  }
  const vid = tokens[1];
  const camera = tokens[2];
  const kind = parser.parseKind(tokens[3]);
  const duration = parser.parseRange(tokens[4], 1, 86400000);
  if (!parser.validName(vid) || !parser.validName(camera)) {
    return "ERR ARGS";
  }
  if (kind === null || duration === null) {
    return "ERR ARGS";
  }
  if (st.exists(vid)) {
    return "ERR DUP_VID";
  }
  const video = new store.Video(vid, camera, kind, duration);
  st.insert(video);
  history.recordMutation(st, "ADDVID", vid, false, null);
  return "OK ADDVID " + vid;
}

function handleAddseg(st, tokens) {
  if (tokens.length !== 7) {
    return "ERR ARGS";
  }
  const vid = tokens[1];
  const action = tokens[2];
  const obj = tokens[3];
  const count = parser.parseRange(tokens[4], 1, 1000);
  const start = parser.parseRange(tokens[5], 0, 86400000);
  const end = parser.parseRange(tokens[6], 0, 86400000);
  if (!parser.validName(vid)) {
    return "ERR ARGS";
  }
  if (!parser.validName(action) || !parser.validName(obj)) {
    return "ERR ARGS";
  }
  if (count === null || start === null || end === null) {
    return "ERR ARGS";
  }
  const video = st.find(vid);
  if (video === null) {
    return "ERR NO_VID";
  }
  if (start >= end || end > video.duration) {
    return "ERR RANGE";
  }
  const snapshot = store.cloneVideo(video);
  const sid = st.allocateSid();
  video.segs.push(store.makeSegment(sid, action, obj, count, start, end));
  history.recordMutation(st, "ADDSEG", vid, true, snapshot);
  return "OK SEG " + String(sid);
}

function handleMove(st, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const vid = tokens[1];
  const dx = parser.parseRange(tokens[2], -100000, 100000);
  const dy = parser.parseRange(tokens[3], -100000, 100000);
  if (!parser.validName(vid)) {
    return "ERR ARGS";
  }
  if (dx === null || dy === null) {
    return "ERR ARGS";
  }
  const video = st.find(vid);
  if (video === null) {
    return "ERR NO_VID";
  }
  const snapshot = store.cloneVideo(video);
  const step = Math.abs(dx) + Math.abs(dy);
  video.path = video.path + step;
  video.posx = video.posx + dx;
  video.posy = video.posy + dy;
  video.moves = video.moves + 1;
  history.recordMutation(st, "MOVE", vid, true, snapshot);
  return "OK MOVE " + vid + " " + String(video.path) + " " + String(video.posx) + " " + String(video.posy);
}

function handleDelvid(st, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const vid = tokens[1];
  if (!parser.validName(vid)) {
    return "ERR ARGS";
  }
  const video = st.find(vid);
  if (video === null) {
    return "ERR NO_VID";
  }
  const snapshot = store.cloneVideo(video);
  const removed = video.segmentCount();
  st.remove(vid);
  history.recordMutation(st, "DELVID", vid, true, snapshot);
  return "OK DEL " + vid + " " + String(removed);
}

function handleUndo(st, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const n = parser.parseRange(tokens[1], 1, 100000);
  if (n === null) {
    return "ERR ARGS";
  }
  const applied = history.applyUndo(st, n);
  return "OK UNDO " + String(applied);
}

function dispatchMutation(st, tokens) {
  const command = tokens[0];
  if (command === "ADDVID") {
    return handleAddvid(st, tokens);
  }
  if (command === "ADDSEG") {
    return handleAddseg(st, tokens);
  }
  if (command === "MOVE") {
    return handleMove(st, tokens);
  }
  if (command === "DELVID") {
    return handleDelvid(st, tokens);
  }
  if (command === "UNDO") {
    return handleUndo(st, tokens);
  }
  return null;
}

module.exports = { dispatchMutation };
