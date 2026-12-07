"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(tracker, tokens) {
  const name = tokens[0];
  if (name === "INIT") {
    parser.expectArity(tokens, 1);
    return [mutations.resetAll(tracker)];
  }
  if (name === "ADD") {
    parser.expectArity(tokens, 7);
    return [mutations.addEntry(tracker, tokens)];
  }
  if (name === "UPD") {
    parser.expectArity(tokens, 5);
    return [mutations.updateEntry(tracker, tokens)];
  }
  if (name === "DEL") {
    parser.expectArity(tokens, 2);
    return [mutations.deleteEntry(tracker, tokens)];
  }
  if (name === "UNDO") {
    parser.expectArity(tokens, 1);
    return [history.undoLast(tracker)];
  }
  if (name === "RANK") {
    if (tokens.length !== 3 && tokens.length !== 4) {
      throw new parser.CommandError("ERR SYNTAX");
    }
    return ranking.rankCommand(tracker, tokens);
  }
  if (name === "STATS") {
    parser.expectArity(tokens, 2);
    return [analytics.statsCommand(tracker, tokens)];
  }
  throw new parser.CommandError("ERR UNKNOWN");
}

function runStream(text, out) {
  const tracker = store.newTracker();
  const rows = text.split("\n");
  for (const raw of rows) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.splitTokens(line);
    if (tokens[0] === "QUIT") {
      break;
    }
    try {
      const produced = dispatch(tracker, tokens);
      for (const textLine of produced) {
        out.push(textLine);
      }
    } catch (err) {
      if (err instanceof parser.CommandError) {
        out.push(err.code);
      } else {
        out.push("ERR ARG");
      }
    }
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const out = [];
  runStream(input, out);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
