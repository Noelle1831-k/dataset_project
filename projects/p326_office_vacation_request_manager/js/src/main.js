"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeLib = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, hist, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return mutations.cmd_add(store, hist, tokens);
  }
  if (cmd === "UPDATE") {
    return mutations.cmd_update(store, hist, tokens);
  }
  if (cmd === "DEL") {
    return mutations.cmd_del(store, hist, tokens);
  }
  if (cmd === "APPROVE") {
    return mutations.cmd_approve(store, hist, tokens);
  }
  if (cmd === "REJECT") {
    return mutations.cmd_reject(store, hist, tokens);
  }
  if (cmd === "SETLIMIT") {
    return mutations.cmd_setlimit(store, hist, tokens);
  }
  if (cmd === "GET") {
    return query.cmd_get(store, tokens);
  }
  if (cmd === "LIST") {
    return query.cmd_list(store, tokens);
  }
  if (cmd === "STATUS") {
    return query.cmd_status(store, tokens);
  }
  if (cmd === "BALANCE") {
    return query.cmd_balance(store, tokens);
  }
  if (cmd === "TOP") {
    return ranking.cmd_top(store, tokens);
  }
  if (cmd === "STATS") {
    return analytics.cmd_stats(store, tokens);
  }
  if (cmd === "WINDOW") {
    return analytics.cmd_window(store, tokens);
  }
  if (cmd === "HISTORY") {
    return history.cmd_history(store, hist, tokens);
  }
  if (cmd === "UNDO") {
    return history.apply_undo(store, hist);
  }
  if (cmd === "QUIT" || cmd === "EOF") {
    return null;
  }
  return ["ERR CMD"];
}

function runStream(text) {
  const store = new storeLib.Store();
  const hist = new history.History();
  const out = [];
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const reply = dispatch(store, hist, tokens);
    if (reply === null) {
      break;
    }
    for (let j = 0; j < reply.length; j += 1) {
      out.push(reply[j]);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = runStream(data);
  for (let i = 0; i < lines.length; i += 1) {
    console.log(lines[i]);
  }
  return 0;
}

main();
