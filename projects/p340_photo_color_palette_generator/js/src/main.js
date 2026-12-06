"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, verb, args) {
  if (verb === "IMG") {
    return mutations.cmdImg(state, args);
  }
  if (verb === "SET") {
    return mutations.cmdSet(state, args);
  }
  if (verb === "SHADE") {
    return mutations.cmdShade(state, args);
  }
  if (verb === "UNDO") {
    return mutations.cmdUndo(state, args);
  }
  if (verb === "PALETTE") {
    return ranking.cmdPalette(state, args, false);
  }
  if (verb === "COMP") {
    return ranking.cmdPalette(state, args, true);
  }
  if (verb === "STATS") {
    return analytics.cmdStats(state, args);
  }
  return ["ERR SYNTAX"];
}

function splitLines(text) {
  const normalized = text.replace(/\r\n/g, "\n").replace(/\r/g, "\n");
  return normalized.split("\n");
}

function run(text) {
  const state = store.newStore();
  const lines = splitLines(text);
  const output = [];
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = parser.splitCommand(lines[i]);
    if (parsed.verb === null) {
      continue;
    }
    if (parsed.verb === "QUIT" || parsed.verb === "EOF") {
      break;
    }
    const results = dispatch(state, parsed.verb, parsed.args);
    for (let j = 0; j < results.length; j += 1) {
      output.push(results[j]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
