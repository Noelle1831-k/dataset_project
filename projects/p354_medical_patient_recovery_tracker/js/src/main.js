"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, history, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "ADD") {
    const res = mutations.cmdAdd(store, args);
    if (res.status !== "OK") {
      return res.status;
    }
    history.push(res.entry);
    return "OK";
  }
  if (verb === "MILESTONE") {
    const res = mutations.cmdMilestone(store, args);
    if (res.status !== "OK") {
      return res.status;
    }
    history.push(res.entry);
    return "OK";
  }
  if (verb === "UPDATE") {
    const res = mutations.cmdUpdate(store, args);
    if (res.status !== "OK") {
      return res.status;
    }
    history.push(res.entry);
    return "OK";
  }
  if (verb === "DEL") {
    const res = mutations.cmdDelete(store, args);
    if (res.status !== "OK") {
      return res.status;
    }
    history.push(res.entry);
    return "OK";
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    const code = history.undo(store);
    if (code !== null) {
      return code;
    }
    return "OK";
  }
  if (verb === "QUERY") {
    return query.runQuery(store, args);
  }
  if (verb === "RANK") {
    return ranking.runRank(store, args);
  }
  if (verb === "STATS") {
    return analytics.runStats(store, args);
  }
  return "ERR CMD";
}

function main() {
  const store = new Store();
  const history = new History();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  const out = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT" || tokens[0] === "EOF") {
      break;
    }
    const text = dispatch(store, history, tokens);
    if (text === "") {
      continue;
    }
    out.push(text);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
