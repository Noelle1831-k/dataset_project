"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(st, cmd, rest) {
  if (cmd === "VIDEO") {
    return mutations.handleVideo(st, rest);
  }
  if (cmd === "CAP") {
    return mutations.handleCap(st, rest);
  }
  if (cmd === "DROP") {
    return mutations.handleDrop(st, rest);
  }
  if (cmd === "STYLE") {
    return mutations.handleStyle(st, rest);
  }
  if (cmd === "LIST") {
    return query.handleList(st, rest);
  }
  if (cmd === "FIND") {
    return query.handleFind(st, rest);
  }
  if (cmd === "RANK") {
    return ranking.handleRank(st, rest);
  }
  if (cmd === "STATS") {
    return analytics.handleStats(st, rest);
  }
  if (cmd === "EXPORT") {
    return analytics.handleExport(st, rest);
  }
  if (cmd === "UNDO") {
    return history.handleUndo(st);
  }
  return ["ERR CMD"];
}

function main() {
  const st = store.newStore();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  const out = [];
  for (const raw of rows) {
    const line = raw.trim();
    if (parser.isBlank(line)) {
      continue;
    }
    const words = line.split(/\s+/);
    const cmd = words[0].toUpperCase();
    if (cmd === "QUIT") {
      break;
    }
    const rest = line.slice(words[0].length).trim();
    const lines = dispatch(st, cmd, rest);
    for (const text of lines) {
      out.push(text);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
