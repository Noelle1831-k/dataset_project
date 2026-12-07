"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const px = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const st = require("./store");

function dispatch(store, hist, tokens) {
  const name = tokens[0].toUpperCase();
  if (name === "CONFIG") {
    return mutations.cmdConfig(store, hist, tokens);
  }
  if (name === "ADD") {
    return mutations.cmdAdd(store, hist, tokens);
  }
  if (name === "UPDATE") {
    return mutations.cmdUpdate(store, hist, tokens);
  }
  if (name === "DEL") {
    return mutations.cmdDel(store, hist, tokens);
  }
  if (name === "UNDO") {
    return history.cmdUndo(store, hist, tokens);
  }
  if (name === "BUILD") {
    return ranking.cmdBuild(store, tokens);
  }
  if (name === "LIST") {
    return query.cmdList(store, tokens);
  }
  if (name === "STATS") {
    return analytics.cmdStats(store, tokens);
  }
  return ["ERR CMD"];
}

function run(rawLines) {
  const store = st.newStore();
  const hist = history.newHistory();
  const out = [];
  for (const raw of rawLines) {
    const tokens = px.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const line of dispatch(store, hist, tokens)) {
      out.push(line);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  const out = run(lines);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
