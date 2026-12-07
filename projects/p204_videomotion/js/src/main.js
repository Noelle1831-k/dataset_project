"use strict";

const fs = require("fs");
const {
  MAX_TIME,
  CommandError,
  tokens,
  requireCount,
  parseIntStrict,
  parseEventArgs,
} = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { Mutations } = require("./mutations");
const { queryRange } = require("./query");
const { topEvents } = require("./ranking");
const { summarize } = require("./analytics");

function dispatch(line, store, mutations) {
  const items = tokens(line);
  const command = items[0];
  if (command === "ADD") {
    const args = parseEventArgs(items);
    if (!mutations.add(args.ident, args.start, args.end, args.score)) {
      return ["ERR DUP_ID"];
    }
    return ["OK ADD " + args.ident];
  }
  if (command === "UPDATE") {
    const args = parseEventArgs(items);
    if (!mutations.update(args.ident, args.start, args.end, args.score)) {
      return ["ERR NOT_FOUND"];
    }
    return ["OK UPDATE " + args.ident];
  }
  if (command === "DELETE") {
    requireCount(items, 2);
    const ident = parseIntStrict(items[1], 1, 1000000000);
    if (!mutations.delete(ident)) {
      return ["ERR NOT_FOUND"];
    }
    return ["OK DELETE " + ident];
  }
  if (command === "UNDO") {
    requireCount(items, 1);
    const ident = mutations.undo();
    if (ident === null) {
      return ["ERR NO_UNDO"];
    }
    return ["OK UNDO " + ident];
  }
  if (command === "QUERY") {
    requireCount(items, 3);
    const low = parseIntStrict(items[1], 0, MAX_TIME);
    const high = parseIntStrict(items[2], 0, MAX_TIME);
    if (low >= high) {
      throw new CommandError("ERR ARG");
    }
    const selected = queryRange(store, low, high);
    const output = ["OK QUERY " + selected.length];
    for (const event of selected) {
      output.push("E " + event.ident + " " + event.start + " " + event.end + " " + event.score);
    }
    return output;
  }
  if (command === "RANK") {
    requireCount(items, 2);
    const limit = parseIntStrict(items[1], 1, 1000000);
    const selected = topEvents(store, limit);
    const output = ["OK RANK " + selected.length];
    for (const event of selected) {
      output.push("R " + event.ident + " " + event.score);
    }
    return output;
  }
  if (command === "STATS") {
    requireCount(items, 1);
    const stats = summarize(store);
    return ["OK STATS " + stats.join(" ")];
  }
  return ["ERR CMD"];
}

function main() {
  const store = new Store();
  const history = new History();
  const mutations = new Mutations(store, history);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    if (line === "QUIT") {
      break;
    }
    try {
      const output = dispatch(line, store, mutations);
      for (const record of output) {
        console.log(record);
      }
    } catch (failure) {
      if (failure instanceof CommandError) {
        console.log(failure.code);
      } else {
        throw failure;
      }
    }
  }
}

main();
