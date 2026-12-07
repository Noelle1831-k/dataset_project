"use strict";

const { parseBounded, validKind } = require("./parser");

function top(store, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR ARGS"];
  }
  const limit = parseBounded(args[0], 1, 100);
  if (limit === null) {
    return ["ERR BAD_K"];
  }
  let kind = null;
  if (args.length === 2) {
    if (!validKind(args[1])) {
      return ["ERR BAD_KIND"];
    }
    kind = args[1];
  }
  let rows = store.active();
  if (kind !== null) {
    rows = rows.filter((item) => item.kind === kind);
  }
  rows.sort((a, b) => {
    if (a.risk !== b.risk) {
      return b.risk - a.risk;
    }
    if (a.obs !== b.obs) {
      return b.obs - a.obs;
    }
    return a.id < b.id ? -1 : (a.id > b.id ? 1 : 0);
  });
  if (rows.length > limit) {
    rows = rows.slice(0, limit);
  }
  const lines = ["OK TOP " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const item = rows[i];
    lines.push((i + 1) + " " + item.id + " " + item.kind + " " +
      item.risk + " " + item.obs);
  }
  return lines;
}

module.exports = { top };
