"use strict";

const store = require("./store");
const parser = require("./parser");

function compareRows(left, right) {
  if (left.bp !== right.bp) {
    return left.bp - right.bp;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankRows(db, module, limit) {
  const ids = store.moduleIds(db, module);
  const rows = [];
  for (let i = 0; i < ids.length; i += 1) {
    const rec = db.find(ids[i]);
    if (rec === null) {
      continue;
    }
    rows.push({ bp: store.recordBp(rec), id: rec.fileId, module: rec.module });
  }
  rows.sort(compareRows);
  const selected = [];
  let index = 0;
  while (index < rows.length && index < limit) {
    selected.push({ pos: index + 1, bp: rows[index].bp, id: rows[index].id, module: rows[index].module });
    index += 1;
  }
  return selected;
}

function handleRank(db, args) {
  if (!parser.expectArgs(args, 1, 2)) {
    return ["ERR SYNTAX"];
  }
  const limit = store.parsePositive(args[0]);
  if (limit < 0) {
    return ["ERR ARG"];
  }
  const module = store.parseModule(args, 1);
  if (module === null) {
    return ["ERR ARG"];
  }
  const rows = rankRows(db, module, limit);
  const lines = ["RANK " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(String(row.pos) + " " + row.id + " " + row.module + " " + String(row.bp));
  }
  return lines;
}

module.exports = { handleRank, rankRows };
