"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { Store } = require("./store");

function run(store, hist, tokens) {
  if (tokens.length === 0) {
    return [];
  }
  const verb = tokens[0];
  const rest = tokens.slice(1);
  if (verb === "ADD" || verb === "INCOME") {
    const kind = verb === "ADD" ? "exp" : "inc";
    if (rest.length < 2 || rest.length > 3) {
      return ["ERR SYNTAX"];
    }
    const category = parser.parseWord(rest[0]);
    const amount = parser.parsePositive(rest[1]);
    const note = rest.length === 3 ? parser.parseWord(rest[2]) : null;
    return [mutations.addEntry(store, hist, kind, category, amount, note)];
  }
  if (verb === "DEL") {
    if (rest.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [mutations.deleteEntry(store, hist, parser.parsePositive(rest[0]))];
  }
  if (verb === "UPD") {
    if (rest.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const eid = parser.parsePositive(rest[0]);
    const amount = parser.parsePositive(rest[1]);
    return [mutations.updateAmount(store, hist, eid, amount)];
  }
  if (verb === "LIMIT") {
    if (rest.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [mutations.setLimit(store, hist, parser.parsePositive(rest[0]))];
  }
  if (verb === "UNDO") {
    if (rest.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [mutations.undo(store, hist)];
  }
  if (verb === "LIST") {
    if (rest.length > 1) {
      return ["ERR SYNTAX"];
    }
    const category = rest.length === 1 ? parser.parseWord(rest[0]) : null;
    return query.listLines(store.entries, category);
  }
  if (verb === "TOP") {
    if (rest.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return ranking.topK(store.entries, parser.parsePositive(rest[0]));
  }
  if (verb === "STATS") {
    if (rest.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.statsLines(store.entries, store.limit, ranking.bestCategory(store.entries));
  }
  if (verb === "BALANCE") {
    if (rest.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [analytics.balanceLine(store.entries, store.limit)];
  }
  return ["ERR SYNTAX"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const hist = new History();
  const out = [];
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.splitLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    let produced;
    try {
      produced = run(store, hist, tokens);
    } catch (err) {
      const code = err instanceof parser.ParseError ? err.code : "SYNTAX";
      produced = ["ERR " + code];
    }
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
