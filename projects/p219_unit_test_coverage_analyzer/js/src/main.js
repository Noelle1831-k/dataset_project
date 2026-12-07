"use strict";

const fs = require("fs");
const { splitLine } = require("./parser");
const { Store } = require("./store");
const { Journal, undo } = require("./history");
const { cmdFile, cmdTest, cmdDrop } = require("./mutations");
const { coverageReport, gapReport } = require("./query");
const { rankReport } = require("./ranking");

function handle(store, journal, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "FILE") {
    return [cmdFile(store, journal, args)];
  }
  if (verb === "TEST") {
    return [cmdTest(store, journal, args)];
  }
  if (verb === "DROP") {
    return [cmdDrop(store, journal, args)];
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    return [undo(store, journal)];
  }
  if (verb === "COVERAGE") {
    return coverageReport(store, args);
  }
  if (verb === "GAPS") {
    return gapReport(store, args);
  }
  if (verb === "RANK") {
    return rankReport(store, args);
  }
  return ["ERR CMD"];
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const store = new Store();
  const journal = new Journal();
  const out = [];
  const rows = text.split("\n");
  for (const raw of rows) {
    const tokens = splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const lines = handle(store, journal, tokens);
    for (const line of lines) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
