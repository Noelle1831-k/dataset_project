"use strict";

const P = require("./parser");
const S = require("./store");

function ok(info) {
  return { err: null, info };
}

function fail(code) {
  return { err: code, info: null };
}

function cmdCreate(store, hist, args) {
  if (args.length !== 2) {
    return fail("ARGS");
  }
  const name = args[0];
  if (!P.isName(name)) {
    return fail("ARGS");
  }
  const cols = P.parseInteger(args[1]);
  if (cols === null) {
    return fail("ARGS");
  }
  if (cols < 1 || cols > P.MAX_COLS) {
    return fail("RANGE");
  }
  if (S.hasSet(store, name)) {
    return fail("DUP");
  }
  if (Object.keys(store.sets).length >= P.MAX_SETS) {
    return fail("LIMIT");
  }
  hist.push(store);
  S.createSet(store, name, cols);
  return ok({ name, cols });
}

function cmdAdd(store, hist, args) {
  if (args.length < 3) {
    return fail("ARGS");
  }
  const ds = S.getSet(store, args[0]);
  if (ds === null) {
    return fail("NOENT");
  }
  const rowId = P.parseInteger(args[1]);
  if (rowId === null) {
    return fail("ARGS");
  }
  if (rowId < 1 || rowId > P.MAX_ROW_ID) {
    return fail("RANGE");
  }
  if (args.length !== 2 + ds.cols) {
    return fail("ARITY");
  }
  const values = [];
  for (const tok of args.slice(2)) {
    const val = P.parseInteger(tok);
    if (val === null) {
      return fail("ARGS");
    }
    if (val < P.INT_MIN || val > P.INT_MAX) {
      return fail("RANGE");
    }
    values.push(val);
  }
  if (S.getRow(ds, rowId) !== null) {
    return fail("DUPROW");
  }
  if (S.rowCount(ds) >= P.MAX_ROWS) {
    return fail("LIMIT");
  }
  hist.push(store);
  S.addRow(ds, rowId, values);
  return ok({ name: ds.name, row: rowId });
}

function cmdSet(store, hist, args) {
  if (args.length !== 4) {
    return fail("ARGS");
  }
  const ds = S.getSet(store, args[0]);
  if (ds === null) {
    return fail("NOENT");
  }
  const rowId = P.parseInteger(args[1]);
  if (rowId === null) {
    return fail("ARGS");
  }
  if (S.getRow(ds, rowId) === null) {
    return fail("NOROW");
  }
  const col = P.parseInteger(args[2]);
  if (col === null) {
    return fail("ARGS");
  }
  if (col < 1 || col > ds.cols) {
    return fail("RANGE");
  }
  const val = P.parseInteger(args[3]);
  if (val === null) {
    return fail("ARGS");
  }
  if (val < P.INT_MIN || val > P.INT_MAX) {
    return fail("RANGE");
  }
  hist.push(store);
  S.setCell(ds, rowId, col, val);
  return ok({ name: ds.name, row: rowId, col, val });
}

function cmdDel(store, hist, args) {
  if (args.length !== 2) {
    return fail("ARGS");
  }
  const ds = S.getSet(store, args[0]);
  if (ds === null) {
    return fail("NOENT");
  }
  const rowId = P.parseInteger(args[1]);
  if (rowId === null) {
    return fail("ARGS");
  }
  if (S.getRow(ds, rowId) === null) {
    return fail("NOROW");
  }
  hist.push(store);
  S.delRow(ds, rowId);
  return ok({ name: ds.name, row: rowId });
}

function cmdUndo(store, hist, args) {
  if (args.length > 1) {
    return fail("ARGS");
  }
  let count = 1;
  if (args.length === 1) {
    count = P.parseCount(args[0]);
    if (count === null) {
      return fail("RANGE");
    }
  }
  if (count > hist.depth()) {
    return fail("EMPTY");
  }
  const before = hist.depth();
  const restored = hist.undo(store, count);
  store.sets = restored.sets;
  store.seq = restored.seq;
  return ok({ n: before - hist.depth(), depth: hist.depth() });
}

module.exports = { cmdCreate, cmdAdd, cmdSet, cmdDel, cmdUndo };
