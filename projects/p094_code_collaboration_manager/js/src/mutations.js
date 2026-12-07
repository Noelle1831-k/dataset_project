"use strict";

const history = require("./history");
const ps = require("./parser");
const st = require("./store");

function mergePatches(patches) {
  const ordered = patches.slice().sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    if (a.end !== b.end) {
      return a.end - b.end;
    }
    return a.seq - b.seq;
  });
  const clusters = [];
  let curStart = 0;
  let curEnd = 0;
  let curNew = 0;
  for (const patch of ordered) {
    if (curStart === 0) {
      curStart = patch.start;
      curEnd = patch.end;
      curNew = patch.newlines;
    } else if (patch.start <= curEnd + 1) {
      if (patch.end > curEnd) {
        curEnd = patch.end;
      }
      curNew += patch.newlines;
    } else {
      clusters.push({ start: curStart, end: curEnd, newlines: curNew });
      curStart = patch.start;
      curEnd = patch.end;
      curNew = patch.newlines;
    }
  }
  if (curStart !== 0) {
    clusters.push({ start: curStart, end: curEnd, newlines: curNew });
  }
  return clusters;
}

function handleDev(store, tokens) {
  if (!ps.expect(tokens, 4)) {
    return "ERR SYNTAX";
  }
  const did = tokens[1];
  const name = tokens[2];
  if (!ps.validId(did) || !ps.validText(name, 16, ps.ID_CHARS)) {
    return "ERR ARG";
  }
  const skill = ps.inRange(tokens[3], 1, 10);
  if (skill === null) {
    return "ERR ARG";
  }
  if (store.devs.size >= st.MAX_DEVS) {
    return "ERR FULL";
  }
  if (store.dev(did) !== undefined || store.nameTaken(name)) {
    return "ERR DUP";
  }
  store.devs.set(did, new st.Dev(did, name, skill));
  history.record(store, history.KIND_DEV, did, did, 0, 0, 0);
  return "OK DEV " + did;
}

function handleFile(store, tokens) {
  if (!ps.expect(tokens, 5)) {
    return "ERR SYNTAX";
  }
  const fid = tokens[1];
  const path = tokens[2];
  const owner = tokens[3];
  if (!ps.validId(fid) || !ps.validPath(path) || !ps.validId(owner)) {
    return "ERR ARG";
  }
  const size = ps.inRange(tokens[4], 1, 100000);
  if (size === null) {
    return "ERR ARG";
  }
  if (store.files.size >= st.MAX_FILES) {
    return "ERR FULL";
  }
  if (store.code(fid) !== undefined || store.pathTaken(path)) {
    return "ERR DUP";
  }
  if (store.dev(owner) === undefined) {
    return "ERR NOTFOUND";
  }
  store.files.set(fid, new st.CodeFile(fid, path, owner, size));
  history.record(store, history.KIND_FILE, fid, owner, size, 1, 0);
  return "OK FILE " + fid + " " + size;
}

function handleOpen(store, tokens) {
  if (!ps.expect(tokens, 3)) {
    return "ERR SYNTAX";
  }
  const fid = tokens[1];
  const did = tokens[2];
  if (!ps.validId(fid) || !ps.validId(did)) {
    return "ERR ARG";
  }
  const item = store.code(fid);
  if (item === undefined || store.dev(did) === undefined) {
    return "ERR NOTFOUND";
  }
  if (item.lock !== null) {
    if (item.lock === did) {
      return "ERR DUP";
    }
    return "ERR BUSY";
  }
  item.lock = did;
  item.patches = [];
  return "OK OPEN " + fid + " " + did + " v" + item.version;
}

function handleEdit(store, tokens) {
  if (!ps.expect(tokens, 6)) {
    return "ERR SYNTAX";
  }
  const fid = tokens[1];
  const did = tokens[2];
  if (!ps.validId(fid) || !ps.validId(did)) {
    return "ERR ARG";
  }
  const start = ps.inRange(tokens[3], 1, 100000);
  const end = ps.inRange(tokens[4], 1, 100000);
  const added = ps.inRange(tokens[5], 0, 100000);
  if (start === null || end === null || added === null) {
    return "ERR ARG";
  }
  const item = store.code(fid);
  if (item === undefined || store.dev(did) === undefined) {
    return "ERR NOTFOUND";
  }
  if (item.lock !== did) {
    return "ERR LOCK";
  }
  if (start > end || end > item.lines) {
    return "ERR RANGE";
  }
  if (item.patches.length >= st.MAX_PATCHES) {
    return "ERR FULL";
  }
  item.patches.push({ start: start, end: end, newlines: added, seq: item.patches.length + 1 });
  return "OK EDIT " + fid + " " + item.patches.length;
}

function handleCommit(store, tokens) {
  if (!ps.expect(tokens, 3)) {
    return "ERR SYNTAX";
  }
  const fid = tokens[1];
  const did = tokens[2];
  if (!ps.validId(fid) || !ps.validId(did)) {
    return "ERR ARG";
  }
  const item = store.code(fid);
  const dev = store.dev(did);
  if (item === undefined || dev === undefined) {
    return "ERR NOTFOUND";
  }
  if (item.lock !== did) {
    return "ERR LOCK";
  }
  if (item.patches.length === 0) {
    return "ERR EMPTY";
  }
  const clusters = mergePatches(item.patches);
  let removed = 0;
  let added = 0;
  for (const cluster of clusters) {
    removed += cluster.end - cluster.start + 1;
    added += cluster.newlines;
  }
  const delta = added - removed;
  const prevLines = item.lines;
  const prevVersion = item.version;
  if (prevLines + delta < 1) {
    return "ERR RANGE";
  }
  item.lines = prevLines + delta;
  item.version = prevVersion + 1;
  item.lock = null;
  item.patches = [];
  dev.commits += 1;
  dev.linesChanged += added;
  store.totalCommits += 1;
  history.record(store, history.KIND_COMMIT, fid, did, prevLines, prevVersion, added);
  const sign = delta >= 0 ? "+" : "-";
  return "OK COMMIT " + fid + " v" + item.version + " " + item.lines + " d" + sign + Math.abs(delta);
}

module.exports = { mergePatches, handleDev, handleFile, handleOpen, handleEdit, handleCommit };
