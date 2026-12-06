"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function cmdScan(state, toks) {
  if (!parser.argCount(toks, 1)) {
    return ["ERR ARGS"];
  }
  const devId = toks[0];
  if (!parser.isIdent(devId)) {
    return ["ERR ARGS"];
  }
  const dev = store.findDevice(state, devId);
  if (dev === null) {
    return ["ERR NO_DEVICE"];
  }
  const score = ranking.scoreDevice(state, dev);
  const opens = store.openCount(state, devId);
  const patched = store.patchedCount(state, devId);
  const blocked = store.verdictCount(state, devId, "BLOCK");
  return [
    "SCAN " + devId + " " + score + " " + opens + " " + patched + " " + blocked,
  ];
}

function cmdRank(state, toks) {
  if (!parser.argCount(toks, 1)) {
    return ["ERR ARGS"];
  }
  const k = parser.parseInteger(toks[0], 0, 1000);
  if (k === null) {
    return ["ERR RANGE"];
  }
  const pairs = ranking.rankDevices(state, k);
  const lines = ["RANK " + pairs.length];
  for (let i = 0; i < pairs.length; i += 1) {
    lines.push(pairs[i][0] + " " + pairs[i][1]);
  }
  return lines;
}

function cmdList(state, toks) {
  if (!parser.argCount(toks, 1)) {
    return ["ERR ARGS"];
  }
  const cls = toks[0];
  if (cls !== "ALL" && !parser.isClass(cls)) {
    return ["ERR CLASS"];
  }
  return query.renderList(state, cls);
}

function cmdOpen(state, toks) {
  if (!parser.argCount(toks, 1)) {
    return ["ERR ARGS"];
  }
  const devId = toks[0];
  if (!parser.isIdent(devId)) {
    return ["ERR ARGS"];
  }
  if (store.findDevice(state, devId) === null) {
    return ["ERR NO_DEVICE"];
  }
  return query.renderOpen(state, devId);
}

function cmdUndo(state, toks) {
  if (!parser.argCount(toks, 0)) {
    return ["ERR ARGS"];
  }
  const kind = history.undo(state);
  if (kind === null) {
    return ["ERR EMPTY_UNDO"];
  }
  return ["OK UNDO " + kind];
}

function dispatch(state, tokens) {
  if (tokens.length === 0) {
    return [];
  }
  const head = tokens[0];
  const rest = tokens.slice(1);
  if (head === "DEV") {
    return mutations.cmdDev(state, rest);
  }
  if (head === "VULN") {
    return mutations.cmdVuln(state, rest);
  }
  if (head === "PATCH") {
    return mutations.cmdPatch(state, rest);
  }
  if (head === "ACCESS") {
    return mutations.cmdAccess(state, rest);
  }
  if (head === "SCAN") {
    return cmdScan(state, rest);
  }
  if (head === "RANK") {
    return cmdRank(state, rest);
  }
  if (head === "LIST") {
    return cmdList(state, rest);
  }
  if (head === "OPEN") {
    return cmdOpen(state, rest);
  }
  if (head === "STATS") {
    if (!parser.argCount(rest, 0)) {
      return ["ERR ARGS"];
    }
    return analytics.renderStats(state);
  }
  if (head === "UNDO") {
    return cmdUndo(state, rest);
  }
  return ["ERR CMD"];
}

function runText(text) {
  const state = store.newState();
  const lines = text.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const produced = dispatch(state, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = runText(text);
  for (let i = 0; i < out.length; i += 1) {
    process.stdout.write(out[i] + "\n");
  }
  return 0;
}

process.exitCode = main();

module.exports = { runText, dispatch };
