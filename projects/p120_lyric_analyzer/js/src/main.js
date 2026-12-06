"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const parser = require("./parser");
const { History } = require("./history");
const { Store } = require("./store");

function report(store, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const songId = args[0];
  if (!parser.validId(songId)) {
    return ["ERR ID"];
  }
  const song = store.find(songId);
  if (song === undefined) {
    return ["ERR NO_SONG"];
  }
  const limit = parser.positiveInt(args[1]);
  if (limit === null || limit > 20) {
    return ["ERR RANGE"];
  }
  return analytics.buildReport(song, limit);
}

function dispatch(line, store, history) {
  const [command, args] = parser.parseCommand(line);
  if (command.length === 0) {
    return [];
  }
  if (command === "CREATE") {
    return [mutations.create(store, history, args)];
  }
  if (command === "ADD") {
    return [mutations.add(store, history, args)];
  }
  if (command === "SET") {
    return [mutations.update(store, history, args)];
  }
  if (command === "DEL") {
    return [mutations.remove(store, history, args)];
  }
  if (command === "UNDO") {
    return args.length === 0 ? [history.undo(store)] : ["ERR ARGS"];
  }
  if (command === "SHOW") {
    return query.show(store, args);
  }
  if (command === "REPORT") {
    return report(store, args);
  }
  return ["ERR CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const store = new Store();
  const history = new History();
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index].trim();
    if (line.length === 0) {
      continue;
    }
    if (line.toUpperCase() === "QUIT") {
      break;
    }
    const result = dispatch(line, store, history);
    for (let part = 0; part < result.length; part += 1) {
      output.push(result[part]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
