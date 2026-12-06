"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function dispatch(tokens, store, journal) {
  const command = tokens[0];
  if (command === "ADD" || command === "UPDATE") {
    if (tokens.length < 3) {
      return ["ERR ARG"];
    }
    const ident = parser.parsePositive(tokens[1]);
    if (ident === null) {
      return ["ERR ARG"];
    }
    const notes = parser.parseNotes(tokens.slice(2));
    if (notes === null) {
      return ["ERR NOTE"];
    }
    let error = null;
    if (command === "ADD") {
      error = mutations.addSession(store, journal, ident, notes);
    } else {
      error = mutations.updateSession(store, journal, ident, notes);
    }
    if (error !== null) {
      return ["ERR " + error];
    }
    return [`OK ${command} ${ident} ${notes.length}`];
  }
  if (command === "DELETE") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const ident = parser.parsePositive(tokens[1]);
    if (ident === null) {
      return ["ERR ARG"];
    }
    const error = mutations.deleteSession(store, journal, ident);
    if (error !== null) {
      return ["ERR " + error];
    }
    return [`OK DELETE ${ident}`];
  }
  if (command === "FIND") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const ident = parser.parsePositive(tokens[1]);
    if (ident === null) {
      return ["ERR ARG"];
    }
    const session = query.lookup(store, ident);
    if (session === null) {
      return ["ERR NO_ID"];
    }
    const result = ranking.analyze(session.notes);
    return ["KEY " + ranking.formatKey(result)];
  }
  if (command === "RANK") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const limit = parser.parsePositive(tokens[1]);
    if (limit === null) {
      return ["ERR ARG"];
    }
    const ranked = ranking.rankCollections(store, limit);
    const lines = ["RANK " + ranked.length];
    let position = 1;
    for (const item of ranked) {
      lines.push(`ITEM ${position} ${item.id} ${parser.pitchName(item.tonic)} ${item.mode} ${item.confidence}`);
      position += 1;
    }
    return lines;
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return [analytics.statsLine(analytics.statistics(store))];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    const undone = history.undo(journal, store);
    if (undone === null) {
      return ["ERR NO_UNDO"];
    }
    return [`UNDO ${undone[0]} ${undone[1]} ${store.count()}`];
  }
  return ["ERR CMD"];
}

function main() {
  const store = new Store();
  const journal = [];
  const data = fs.readFileSync(0, "utf8");
  for (const raw of data.split(/\r?\n/)) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = line.split(/\s+/);
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const output of dispatch(tokens, store, journal)) {
      process.stdout.write(output + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
