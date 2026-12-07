"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyMod = require("./history");
const mutations = require("./mutations");
const { formatErr, tokenize } = require("./parser");
const query = require("./query");
const ranking = require("./ranking");

const KNOWN = [
  "INIT", "BUILD", "UPGRADE", "DEMOLISH", "STEP", "UNDO", "QUERY",
  "LIST", "RANK", "STATS", "QUIT",
];
const MUTATING = ["BUILD", "UPGRADE", "DEMOLISH", "STEP"];

function applyMutation(state, cmd, args) {
  historyMod.record(state.hist, state.city);
  let text = "";
  if (cmd === "BUILD") {
    text = mutations.doBuild(state.city, args);
  } else if (cmd === "UPGRADE") {
    text = mutations.doUpgrade(state.city, args);
  } else if (cmd === "DEMOLISH") {
    text = mutations.doDemolish(state.city, args);
  } else {
    text = mutations.doStep(state.city, args);
  }
  if (text.slice(0, 4) === "ERR ") {
    historyMod.rollback(state.hist, state.city);
  }
  return text;
}

function dispatch(state, cmd, args) {
  if (MUTATING.includes(cmd)) {
    return applyMutation(state, cmd, args);
  }
  if (cmd === "UNDO") {
    if (!historyMod.rollback(state.hist, state.city)) {
      return formatErr("UNDO");
    }
    return "OK UNDO " + String(state.city.tick) + " " + String(state.city.buildings.length);
  }
  if (cmd === "QUERY") {
    return query.doQuery(state.city, args);
  }
  if (cmd === "LIST") {
    return query.doList(state.city, args);
  }
  if (cmd === "RANK") {
    return ranking.doRank(state.city, args);
  }
  return analytics.doStats(state.city, null);
}

function run(text) {
  const state = { city: null, hist: historyMod.makeHistory() };
  const lines = text.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = tokenize(line);
    const cmd = tokens[0];
    const args = tokens.slice(1);
    if (!KNOWN.includes(cmd)) {
      out.push(formatErr("CMD"));
      continue;
    }
    if (cmd === "QUIT") {
      break;
    }
    if (cmd === "INIT") {
      const result = mutations.doInit(args);
      if (result.city !== null) {
        state.city = result.city;
        historyMod.clearHistory(state.hist);
      }
      out.push(result.text);
      continue;
    }
    if (state.city === null) {
      out.push(formatErr("STATE"));
      continue;
    }
    out.push(dispatch(state, cmd, args));
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const out = run(input);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
