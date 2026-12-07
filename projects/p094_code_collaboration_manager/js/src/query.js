"use strict";

const ps = require("./parser");

function handleQuery(store, tokens) {
  if (!ps.expect(tokens, 2)) {
    return "ERR SYNTAX";
  }
  const fid = tokens[1];
  if (!ps.validId(fid)) {
    return "ERR ARG";
  }
  const item = store.code(fid);
  if (item === undefined) {
    return "ERR NOTFOUND";
  }
  const holder = item.lock === null ? "-" : item.lock;
  return "FILE " + item.fid + " " + item.path + " " + item.owner + " " + item.lines +
    " v" + item.version + " lock=" + holder + " patches=" + item.patches.length;
}

function handleFind(store, tokens) {
  if (!ps.expect(tokens, 2)) {
    return "ERR SYNTAX";
  }
  const needle = tokens[1];
  if (!ps.validPath(needle)) {
    return "ERR ARG";
  }
  const rows = [];
  for (const item of store.files.values()) {
    if (item.path.indexOf(needle) >= 0) {
      rows.push(item);
    }
  }
  rows.sort((a, b) => {
    if (a.path !== b.path) {
      return a.path < b.path ? -1 : 1;
    }
    return a.fid < b.fid ? -1 : a.fid > b.fid ? 1 : 0;
  });
  const lines = ["FIND " + rows.length];
  for (const item of rows) {
    lines.push("F " + item.fid + " " + item.path + " " + item.lines + " " + item.owner);
  }
  return lines.join("\n");
}

module.exports = { handleQuery, handleFind };
