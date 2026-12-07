"use strict";

const store = require("./store");
const parser = require("./parser");

function handleList(db, args) {
  if (!parser.expectArgs(args, 3, 3)) {
    return ["ERR SYNTAX"];
  }
  const module = store.parseModule(args, 0);
  if (module === null) {
    return ["ERR ARG"];
  }
  const minBp = store.parseBounded(args[1], 0, 10000);
  const maxBp = store.parseBounded(args[2], 0, 10000);
  if (minBp < 0 || maxBp < 0) {
    return ["ERR ARG"];
  }
  if (minBp > maxBp) {
    return ["ERR DOMAIN"];
  }
  const ids = store.moduleIds(db, module);
  const rows = [];
  for (let i = 0; i < ids.length; i += 1) {
    const rec = db.find(ids[i]);
    if (rec === null) {
      continue;
    }
    const bp = store.recordBp(rec);
    if (bp < minBp || bp > maxBp) {
      continue;
    }
    rows.push(rec.fileId + " " + rec.module + " " + String(rec.total) + " " + String(rec.covered) + " " + String(bp));
  }
  const lines = ["LIST " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rows[i]);
  }
  return lines;
}

module.exports = { handleList };
