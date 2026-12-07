"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { newStore } = require("./store");
const { History } = require("./history");
const { cmdCreate, cmdAdd, cmdSet, cmdDel, cmdUndo } = require("./mutations");
const { cmdCompare, cmdDiffs, cmdDump } = require("./query");
const { cmdRank } = require("./ranking");
const { cmdStats } = require("./analytics");

function renderCompare(a, b, info) {
  const lines = [
    `CMP ${a} ${b} common=${info.common} miss_a=${info.missA} miss_b=${info.missB} cols=${info.cols} diffs=${info.diffs} delta=${info.delta}`,
  ];
  for (const item of info.detail) {
    lines.push(`COL ${item.col} diffs=${item.diffs} delta=${item.delta} max=${item.max}`);
  }
  lines.push("END");
  return lines;
}

function handle(word, args, store, hist) {
  if (word === "CREATE") {
    const res = cmdCreate(store, hist, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    return [`OK CREATE ${res.info.name} cols=${res.info.cols}`];
  }
  if (word === "ADD") {
    const res = cmdAdd(store, hist, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    return [`OK ADD ${res.info.name} row=${res.info.row}`];
  }
  if (word === "SET") {
    const res = cmdSet(store, hist, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    return [`OK SET ${res.info.name} row=${res.info.row} col=${res.info.col} val=${res.info.val}`];
  }
  if (word === "DEL") {
    const res = cmdDel(store, hist, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    return [`OK DEL ${res.info.name} row=${res.info.row}`];
  }
  if (word === "UNDO") {
    const res = cmdUndo(store, hist, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    return [`OK UNDO n=${res.info.n} depth=${res.info.depth}`];
  }
  if (word === "COMPARE") {
    const res = cmdCompare(store, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    return renderCompare(args[0], args[1], res.info);
  }
  if (word === "DIFFS") {
    const res = cmdDiffs(store, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    const lines = [`DIFFS ${args[0]} ${args[1]} col=${res.info.col} n=${res.info.rows.length} delta=${res.info.delta}`];
    for (const item of res.info.rows) {
      lines.push(`D row=${item.row} d=${item.d} a=${item.a} b=${item.b}`);
    }
    lines.push("END");
    return lines;
  }
  if (word === "RANK") {
    const res = cmdRank(store, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    const lines = [`RANK col=${res.info.col} k=${res.info.k} n=${res.info.n}`];
    for (const item of res.info.rows) {
      lines.push(`R row=${item.row} d=${item.d} a=${item.a} b=${item.b}`);
    }
    lines.push("END");
    return lines;
  }
  if (word === "STATS") {
    const res = cmdStats(store, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    const info = res.info;
    return [`STATS ${args[0]} rows=${info.rows} cols=${info.cols} cells=${info.cells} sum=${info.sum} mean=${info.mean} min=${info.min} max=${info.max} distinct=${info.distinct}`];
  }
  if (word === "DUMP") {
    const res = cmdDump(store, args);
    if (res.err !== null) {
      return [`ERR ${res.err}`];
    }
    const lines = [`DUMP ${res.info.name} rows=${res.info.rows.length}`];
    for (const item of res.info.rows) {
      lines.push(`ROW ${item.row} ${item.v.join(" ")}`);
    }
    lines.push("END");
    return lines;
  }
  return ["ERR CMD"];
}

function main() {
  const store = newStore();
  const hist = new History();
  const data = fs.readFileSync(0, "utf8");
  const out = [];
  for (const raw of data.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = tokenize(line);
    const word = tokens[0].toUpperCase();
    if (word === "QUIT") {
      break;
    }
    for (const line of handle(word, tokens.slice(1), store, hist)) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
