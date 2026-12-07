"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

const QUIT_TOKEN = "__QUIT__";

function handle(store, journal, line) {
  const parts = parser.tokenize(line);
  if (parts.length === 0) {
    return null;
  }
  const command = parts[0];
  switch (command) {
    case "ADD":
      return mutations.addRoom(store, journal, parts);
    case "OCC":
      return mutations.setOccupancy(store, journal, parts);
    case "DEL":
      return mutations.deleteRoom(store, journal, parts);
    case "UTIL":
      return query.scopeLine(store, parts);
    case "OVER":
      return query.overRooms(store, parts);
    case "ZONE":
      return query.zoneLine(store, parts);
    case "RANK":
      return ranking.rankLine(store, parts);
    case "STATS":
      return parts.length !== 1 ? "ERR ARG" : analytics.statsLine(store);
    case "UNDO":
      return parts.length !== 1 ? "ERR ARG" : history.undoLine(journal, store);
    case "QUIT":
      return QUIT_TOKEN;
    default:
      return "ERR CMD";
  }
}

function run(text, store, journal) {
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const result = handle(store, journal, line);
    if (result === null) {
      continue;
    }
    if (result === QUIT_TOKEN) {
      break;
    }
    process.stdout.write(result + "\n");
  }
}

function main() {
  const store = new Store();
  const journal = new history.History();
  const input = fs.readFileSync(0, "utf8");
  run(input, store, journal);
  return 0;
}

process.exitCode = main();
