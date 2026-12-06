"use strict";

const fs = require("fs");
const par = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addScale, delScale, transposeScale, playScale } = require("./mutations");
const { listScales } = require("./query");
const { topK } = require("./ranking");
const { formatStats } = require("./analytics");

function requireArity(tokens, expected) {
  return tokens.length === expected + 1;
}

function boundedInt(token, low, high) {
  const value = par.parseInteger(token);
  if (value === null) {
    return { value: null, err: "ERR ARG" };
  }
  if (value < low || value > high) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value, err: null };
}

function handleAdd(store, history, tokens) {
  if (!requireArity(tokens, 4)) {
    return ["ERR SYNTAX"];
  }
  const sid = tokens[1];
  const name = tokens[2];
  if (!par.isIdent(sid, 8)) {
    return ["ERR ARG"];
  }
  if (!par.isIdent(name, 12)) {
    return ["ERR ARG"];
  }
  const root = boundedInt(tokens[3], 0, 11);
  if (root.err !== null) {
    return [root.err];
  }
  const degrees = par.parseDegrees(tokens[4]);
  if (degrees === null) {
    return ["ERR ARG"];
  }
  if (!par.checkDegrees(degrees)) {
    return ["ERR RANGE"];
  }
  const result = addScale(store, sid, name, root.value, degrees);
  if (result.ok) {
    history.push(result.record);
  }
  return [result.text];
}

function handleDel(store, history, tokens) {
  if (!requireArity(tokens, 1)) {
    return ["ERR SYNTAX"];
  }
  if (!par.isIdent(tokens[1], 8)) {
    return ["ERR ARG"];
  }
  const result = delScale(store, tokens[1]);
  if (result.ok) {
    history.push(result.record);
  }
  return [result.text];
}

function handleTranspose(store, history, tokens) {
  if (!requireArity(tokens, 2)) {
    return ["ERR SYNTAX"];
  }
  if (!par.isIdent(tokens[1], 8)) {
    return ["ERR ARG"];
  }
  const delta = boundedInt(tokens[2], -11, 11);
  if (delta.err !== null) {
    return [delta.err];
  }
  const result = transposeScale(store, tokens[1], delta.value);
  if (result.ok) {
    history.push(result.record);
  }
  return [result.text];
}

function handlePlay(store, history, tokens) {
  if (!requireArity(tokens, 2)) {
    return ["ERR SYNTAX"];
  }
  if (!par.isIdent(tokens[1], 8)) {
    return ["ERR ARG"];
  }
  const n = boundedInt(tokens[2], 1, 32);
  if (n.err !== null) {
    return [n.err];
  }
  const result = playScale(store, tokens[1], n.value);
  if (result.ok) {
    history.push(result.record);
  }
  return [result.text];
}

function handleList(store, tokens) {
  if (!requireArity(tokens, 2)) {
    return ["ERR SYNTAX"];
  }
  const low = boundedInt(tokens[1], 3, 8);
  if (low.err !== null) {
    return [low.err];
  }
  const high = boundedInt(tokens[2], 3, 8);
  if (high.err !== null) {
    return [high.err];
  }
  if (low.value > high.value) {
    return ["ERR RANGE"];
  }
  return listScales(store, low.value, high.value).lines;
}

function handleTop(store, tokens) {
  if (!requireArity(tokens, 1)) {
    return ["ERR SYNTAX"];
  }
  const k = boundedInt(tokens[1], 1, 10);
  if (k.err !== null) {
    return [k.err];
  }
  return topK(store, k.value).lines;
}

function handleUndo(store, history, tokens) {
  if (!requireArity(tokens, 1)) {
    return ["ERR SYNTAX"];
  }
  const steps = boundedInt(tokens[1], 1, 64);
  if (steps.err !== null) {
    return [steps.err];
  }
  const applied = history.undo(store, steps.value);
  return ["UNDO " + String(applied) + " " + String(history.depth())];
}

function handleStats(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  return [formatStats(store)];
}

function dispatch(store, history, tokens) {
  const cmd = tokens[0];
  if (cmd === "QUIT") {
    return { lines: [], done: true };
  }
  if (cmd === "STATS") {
    return { lines: handleStats(store, tokens), done: false };
  }
  if (cmd === "ADD") {
    return { lines: handleAdd(store, history, tokens), done: false };
  }
  if (cmd === "DEL") {
    return { lines: handleDel(store, history, tokens), done: false };
  }
  if (cmd === "TRANSPOSE") {
    return { lines: handleTranspose(store, history, tokens), done: false };
  }
  if (cmd === "PLAY") {
    return { lines: handlePlay(store, history, tokens), done: false };
  }
  if (cmd === "LIST") {
    return { lines: handleList(store, tokens), done: false };
  }
  if (cmd === "TOP") {
    return { lines: handleTop(store, tokens), done: false };
  }
  if (cmd === "UNDO") {
    return { lines: handleUndo(store, history, tokens), done: false };
  }
  return { lines: ["ERR UNKNOWN_CMD"], done: false };
}

function runStream(text) {
  const store = new Store();
  const history = new History();
  const rows = text.split("\n");
  for (const raw of rows) {
    const tokens = par.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(store, history, tokens);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.done) {
      return 0;
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return runStream(text);
}

process.exit(main());
