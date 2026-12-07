"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const ranking = require("./ranking");

function cmdAdd(table, journal, args) {
  if (args.length !== 5) {
    console.log("ERR SYNTAX");
    return;
  }
  const rid = args[0];
  const name = args[1];
  if (!parser.validId(rid) || !parser.validName(name)) {
    console.log("ERR ARG");
    return;
  }
  const n = parser.parseInteger(args[2]);
  const ops = parser.parseInteger(args[3]);
  const space = parser.parseInteger(args[4]);
  if (n === null || ops === null || space === null) {
    console.log("ERR ARG");
    return;
  }
  if (!parser.inMetricBounds("n", n) || !parser.inMetricBounds("ops", ops) ||
      !parser.inMetricBounds("space", space)) {
    console.log("ERR ARG");
    return;
  }
  const record = new store.Record(rid, name, n, ops, space);
  if (!table.insert(record)) {
    console.log("ERR DUP");
    return;
  }
  journal.push(history.recordAdd(rid));
  console.log(`OK ADD ${rid} ${ranking.scoreOf(record)} ${ranking.bandOf(record)}`);
}

function cmdUpdate(table, journal, args) {
  if (args.length !== 3) {
    console.log("ERR SYNTAX");
    return;
  }
  const rid = args[0];
  if (!parser.validId(rid)) {
    console.log("ERR ARG");
    return;
  }
  const field = parser.fieldOf(args[1]);
  if (field === null) {
    console.log("ERR ARG");
    return;
  }
  const value = parser.parseInteger(args[2]);
  if (value === null || !parser.inMetricBounds(field, value)) {
    console.log("ERR ARG");
    return;
  }
  const record = table.find(rid);
  if (record === null) {
    console.log("ERR NOTFOUND");
    return;
  }
  const oldValue = record.get(field);
  if (oldValue !== value) {
    record.set(field, value);
    journal.push(history.recordUpdate(rid, field, oldValue));
  }
  console.log(`OK UPDATE ${rid} ${field} ${value} ${ranking.scoreOf(record)}`);
}

function cmdDel(table, journal, args) {
  if (args.length !== 1) {
    console.log("ERR SYNTAX");
    return;
  }
  const rid = args[0];
  if (!parser.validId(rid)) {
    console.log("ERR ARG");
    return;
  }
  const index = table.findIndex(rid);
  if (index < 0) {
    console.log("ERR NOTFOUND");
    return;
  }
  const record = table.removeAt(index);
  journal.push(history.recordDelete(record));
  console.log(`OK DEL ${rid} ${table.count()}`);
}

function cmdUndo(table, journal, args) {
  if (args.length !== 0) {
    console.log("ERR SYNTAX");
    return;
  }
  const entry = journal.pop();
  if (entry === null) {
    console.log("ERR STATE");
    return;
  }
  if (entry.kind === history.KIND_ADD) {
    const index = table.findIndex(entry.rid);
    if (index >= 0) {
      table.removeAt(index);
    }
  } else if (entry.kind === history.KIND_UPDATE) {
    const record = table.find(entry.rid);
    if (record !== null) {
      record.set(entry.field, entry.oldValue);
    }
  } else {
    table.restore(entry.record.copy());
  }
  console.log(`OK UNDO ${entry.kind} ${entry.rid} ${table.count()}`);
}

module.exports = { cmdAdd, cmdUpdate, cmdDel, cmdUndo };
