"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { doAdd, doUpdate, doDelete } = require("./mutations");
const { cmdQuery, cmdScan, cmdAlerts } = require("./query");
const { cmdTop } = require("./ranking");
const { cmdStats } = require("./analytics");

function fail(code) {
  return [code];
}

function handle(tokens, store, history) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    if (tokens.length !== 6) {
      return fail("ERR SYNTAX");
    }
    const iid = parser.parseId(tokens[1]);
    if (iid.err !== null) {
      return fail(iid.err);
    }
    const sev = parser.parseSev(tokens[2]);
    if (sev.err !== null) {
      return fail(sev.err);
    }
    const risk = parser.parseRisk(tokens[3]);
    if (risk.err !== null) {
      return fail(risk.err);
    }
    const asset = parser.parseAsset(tokens[4]);
    if (asset.err !== null) {
      return fail(asset.err);
    }
    const state = parser.parseState(tokens[5]);
    if (state.err !== null) {
      return fail(state.err);
    }
    return [doAdd(store, history, iid.value, sev.value, risk.value, asset.value, state.value)];
  }
  if (cmd === "UPDATE") {
    if (tokens.length !== 5) {
      return fail("ERR SYNTAX");
    }
    const iid = parser.parseId(tokens[1]);
    if (iid.err !== null) {
      return fail(iid.err);
    }
    const sev = parser.parseSev(tokens[2]);
    if (sev.err !== null) {
      return fail(sev.err);
    }
    const risk = parser.parseRisk(tokens[3]);
    if (risk.err !== null) {
      return fail(risk.err);
    }
    const state = parser.parseState(tokens[4]);
    if (state.err !== null) {
      return fail(state.err);
    }
    return [doUpdate(store, history, iid.value, sev.value, risk.value, state.value)];
  }
  if (cmd === "DEL") {
    if (tokens.length !== 2) {
      return fail("ERR SYNTAX");
    }
    const iid = parser.parseId(tokens[1]);
    if (iid.err !== null) {
      return fail(iid.err);
    }
    return [doDelete(store, history, iid.value)];
  }
  if (cmd === "QUERY") {
    if (tokens.length !== 3) {
      return fail("ERR SYNTAX");
    }
    const state = parser.parseFilterState(tokens[1]);
    if (state.err !== null) {
      return fail(state.err);
    }
    const low = parser.parseRisk(tokens[2]);
    if (low.err !== null) {
      return fail(low.err);
    }
    return cmdQuery(store, state.value, low.value);
  }
  if (cmd === "SCAN") {
    if (tokens.length !== 3) {
      return fail("ERR SYNTAX");
    }
    const asset = parser.parseAsset(tokens[1]);
    if (asset.err !== null) {
      return fail(asset.err);
    }
    const low = parser.parseRisk(tokens[2]);
    if (low.err !== null) {
      return fail(low.err);
    }
    return cmdScan(store, asset.value, low.value);
  }
  if (cmd === "TOP") {
    if (tokens.length !== 2) {
      return fail("ERR SYNTAX");
    }
    const k = parser.parseSignedInt(tokens[1]);
    if (k === null) {
      return fail("ERR ARG");
    }
    if (k < 0 || k > 1000000) {
      return fail("ERR RANGE");
    }
    return cmdTop(store, k);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return fail("ERR SYNTAX");
    }
    return cmdStats(store);
  }
  if (cmd === "ALERTS") {
    if (tokens.length !== 1) {
      return fail("ERR SYNTAX");
    }
    return cmdAlerts(store);
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return fail("ERR SYNTAX");
    }
    return [history.undo(store)];
  }
  return fail("ERR SYNTAX");
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].trim();
    if (line === "") {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens[0] === "QUIT") {
      break;
    }
    const lines = handle(tokens, store, history);
    for (const text of lines) {
      out.push(text);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
