"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handle(cmd, args, store) {
  if (cmd === "LOAD") {
    if (args.length !== 4) {
      return "ERR ARGS";
    }
    const values = parser.parseInts(args.slice(1), 3);
    if (values === null) {
      return "ERR INT";
    }
    return mutations.loadImage(store, args[0], values[0], values[1], values[2]);
  }
  if (cmd === "SET") {
    if (args.length !== 4) {
      return "ERR ARGS";
    }
    const values = parser.parseInts(args.slice(1), 3);
    if (values === null) {
      return "ERR INT";
    }
    return mutations.setPixel(store, args[0], values[0], values[1], values[2]);
  }
  if (cmd === "ENHANCE") {
    if (args.length !== 3) {
      return "ERR ARGS";
    }
    const values = parser.parseInts(args.slice(1), 2);
    if (values === null) {
      return "ERR INT";
    }
    return mutations.enhanceImage(store, args[0], values[0], values[1]);
  }
  if (cmd === "UNDO") {
    if (args.length !== 1) {
      return "ERR ARGS";
    }
    return history.undoLast(store, args[0]);
  }
  if (cmd === "SCAN") {
    if (args.length !== 3) {
      return "ERR ARGS";
    }
    const values = parser.parseInts(args.slice(1), 2);
    if (values === null) {
      return "ERR INT";
    }
    return query.scanRange(store, args[0], values[0], values[1]);
  }
  if (cmd === "STATS") {
    if (args.length !== 1) {
      return "ERR ARGS";
    }
    return analytics.statsCommand(store, args[0]);
  }
  if (cmd === "RANK") {
    if (args.length !== 1) {
      return "ERR ARGS";
    }
    const values = parser.parseInts(args, 1);
    if (values === null) {
      return "ERR INT";
    }
    return ranking.rankImages(store, values[0]);
  }
  return "ERR UNKNOWN";
}

function runText(text) {
  const store = new storeModule.Store();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const parsed = parser.parseLine(line);
    if (parsed === null) {
      continue;
    }
    if (parsed.cmd === "QUIT") {
      break;
    }
    output.push(handle(parsed.cmd, parsed.args, store));
  }
  if (output.length === 0) {
    return "";
  }
  return output.join("\n") + "\n";
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  process.stdout.write(runText(text));
  return 0;
}

module.exports = { handle, runText, main };

if (require.main === module) {
  main();
}
