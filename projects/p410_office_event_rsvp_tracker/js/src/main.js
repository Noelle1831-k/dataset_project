"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(state, line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return [];
  }
  const command = parts[0];
  if (command === "EVENT") {
    return [mutations.handleEvent(state, parts)];
  }
  if (command === "INVITE") {
    return [mutations.handleInvite(state, parts)];
  }
  if (command === "RSVP") {
    return [mutations.handleRsvp(state, parts)];
  }
  if (command === "UNDO") {
    return [history.handleUndo(state, parts)];
  }
  if (command === "LIST") {
    return query.handleList(state, parts);
  }
  if (command === "RANK") {
    return ranking.handleRank(state, parts);
  }
  if (command === "STATS") {
    return analytics.handleStats(state, parts);
  }
  if (command === "CAL") {
    return analytics.handleCal(state, parts);
  }
  return ["ERR UNKNOWN_CMD"];
}

function isBlank(line) {
  for (let i = 0; i < line.length; i += 1) {
    const ch = line.charAt(i);
    if (ch !== " " && ch !== "\t" && ch !== "\r") {
      return false;
    }
  }
  return true;
}

function run(lines, state) {
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const raw = lines[i];
    if (isBlank(raw)) {
      continue;
    }
    const parts = tokenize(raw);
    if (parts[0] === "QUIT") {
      break;
    }
    const rows = dispatch(state, raw);
    for (let j = 0; j < rows.length; j += 1) {
      out.push(rows[j]);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const state = store.newState();
  const out = run(data.split("\n"), state);
  for (let i = 0; i < out.length; i += 1) {
    console.log(out[i]);
  }
}

main();
