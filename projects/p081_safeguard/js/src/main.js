"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const History = require("./history").History;
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function execute(state, hist, tokens) {
  const command = tokens[0];
  if (command === "DEVICE") {
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const deviceId = tokens[1];
    const trust = parser.parseRanged(tokens[2], 0, 1000, false);
    if (!parser.isId(deviceId) || trust === null) {
      return "ERR ARG";
    }
    const saved = store.snapshot(state);
    const outcome = mutations.createDevice(state, deviceId, trust);
    if (outcome.ok) {
      hist.push(saved);
    }
    return outcome.line;
  }
  if (command === "SCAN") {
    if (tokens.length !== 4) {
      return "ERR SYNTAX";
    }
    const deviceId = tokens[1];
    const severity = parser.parseRanged(tokens[2], 1, 100, false);
    const duration = parser.parseRanged(tokens[3], 0, 10000, false);
    if (!parser.isId(deviceId) || severity === null || duration === null) {
      return "ERR ARG";
    }
    const saved = store.snapshot(state);
    const outcome = mutations.scanDevice(state, deviceId, severity, duration);
    if (outcome.ok) {
      hist.push(saved);
    }
    return outcome.line;
  }
  if (command === "PATCH") {
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const deviceId = tokens[1];
    const delta = parser.parseRanged(tokens[2], -500, 500, true);
    if (!parser.isId(deviceId) || delta === null) {
      return "ERR ARG";
    }
    const saved = store.snapshot(state);
    const outcome = mutations.patchTrust(state, deviceId, delta);
    if (outcome.ok) {
      hist.push(saved);
    }
    return outcome.line;
  }
  if (command === "LIST") {
    if (tokens.length !== 2) {
      return "ERR SYNTAX";
    }
    const minimum = parser.parseRanged(tokens[1], 0, 1000, false);
    if (minimum === null) {
      return "ERR ARG";
    }
    const chosen = ranking.sortDevices(query.atRisk(state, minimum));
    const lines = chosen.map(store.formatDevice);
    lines.push("END " + chosen.length);
    return lines;
  }
  if (command === "TOP") {
    if (tokens.length !== 2) {
      return "ERR SYNTAX";
    }
    const limit = parser.parseRanged(tokens[1], 1, 256, false);
    if (limit === null) {
      return "ERR ARG";
    }
    const chosen = ranking.topDevices(query.allDevices(state), limit);
    const lines = chosen.map(store.formatDevice);
    lines.push("END " + chosen.length);
    return lines;
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    return analytics.statsLine(state);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    if (!hist.hasUndo()) {
      return "ERR NO_UNDO";
    }
    return "OK UNDO " + hist.undo(state);
  }
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    return "QUIT";
  }
  return "ERR UNKNOWN";
}

function run() {
  const data = fs.readFileSync(0, "utf8");
  const state = store.newState();
  const hist = new History();
  const output = [];
  const lines = data.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = execute(state, hist, tokens);
    if (result === "QUIT") {
      break;
    }
    if (Array.isArray(result)) {
      for (let j = 0; j < result.length; j += 1) {
        output.push(result[j]);
      }
    } else if (result !== null) {
      output.push(result);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
