"use strict";

const history = require("./history");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function doAdd(state, args) {
  if (args.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const fid = parser.parseId(args[0]);
  const parent = parser.parseParent(args[1]);
  const size = parser.parseNonneg(args[3]);
  const files = parser.parseNonneg(args[4]);
  if (fid === null || parent === null || size === null || files === null) {
    return ["ERR ARG"];
  }
  if (!parser.validName(args[2])) {
    return ["ERR ARG"];
  }
  if (state.folders.length >= store.MAX_FOLDERS) {
    return ["ERR LIMIT"];
  }
  if (store.findFolder(state, fid) !== null) {
    return ["ERR DUP_ID"];
  }
  if (parent !== 0 && store.findFolder(state, parent) === null) {
    return ["ERR PARENT"];
  }
  const record = { id: fid, parent: parent, name: args[2], size: size, files: files };
  const path = store.folderPath(state, record);
  if (store.pathExists(state, path) !== null) {
    return ["ERR DUP_PATH"];
  }
  store.insertFolder(state, record);
  history.record(state, { kind: "ADD", ids: [fid] });
  return ["OK ADD " + fid + " " + path];
}

function doUpdate(state, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const fid = parser.parseId(args[0]);
  const size = parser.parseNonneg(args[1]);
  const files = parser.parseNonneg(args[2]);
  if (fid === null || size === null || files === null) {
    return ["ERR ARG"];
  }
  const folder = store.findFolder(state, fid);
  if (folder === null) {
    return ["ERR NOT_FOUND"];
  }
  history.record(state, { kind: "UPD", id: fid, size: folder.size, files: folder.files });
  folder.size = size;
  folder.files = files;
  const totals = ranking.subtreeTotals(state);
  return ["OK UPD " + fid + " " + totals.get(fid)[0]];
}

function doDelete(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const fid = parser.parseId(args[0]);
  if (fid === null) {
    return ["ERR ARG"];
  }
  const folder = store.findFolder(state, fid);
  if (folder === null) {
    return ["ERR NOT_FOUND"];
  }
  const rows = store.descendantRows(state, fid);
  const snapshot = [{ ...folder }];
  for (const row of rows) {
    snapshot.push({ ...row });
  }
  for (let i = snapshot.length - 1; i >= 0; i -= 1) {
    const live = store.findFolder(state, snapshot[i].id);
    if (live !== null) {
      store.removeFolder(state, live);
    }
  }
  history.record(state, { kind: "DEL", records: snapshot });
  return ["OK DEL " + fid + " " + snapshot.length];
}

module.exports = { doAdd, doUpdate, doDelete };
