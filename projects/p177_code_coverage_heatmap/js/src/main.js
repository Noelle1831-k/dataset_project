"use strict";

const fs = require("fs");
const store = require("./store");
const history = require("./history");
const parser = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(db, journal, command, args) {
  if (command === "ADD") {
    return mutations.handleAdd(db, journal, args);
  }
  if (command === "UPD") {
    return mutations.handleUpd(db, journal, args);
  }
  if (command === "DEL") {
    return mutations.handleDel(db, journal, args);
  }
  if (command === "LIST") {
    return query.handleList(db, args);
  }
  if (command === "RANK") {
    return ranking.handleRank(db, args);
  }
  if (command === "STATS") {
    return analytics.handleStats(db, args);
  }
  if (command === "HEAT") {
    return analytics.handleHeat(db, args);
  }
  if (command === "UNDO") {
    if (!parser.expectArgs(args, 1, 1)) {
      return ["ERR SYNTAX"];
    }
    const count = store.parsePositive(args[0]);
    if (count < 0) {
      return ["ERR ARG"];
    }
    const applied = history.undo(db, journal, count);
    return ["OK UNDO " + String(applied)];
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const db = new store.Store();
  const journal = [];
  const rows = text.split("\n");
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    const parsed = parser.parseCommand(rows[i]);
    if (parsed.command === "") {
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    const lines = dispatch(db, journal, parsed.command, parsed.args);
    for (let j = 0; j < lines.length; j += 1) {
      out.push(lines[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();
