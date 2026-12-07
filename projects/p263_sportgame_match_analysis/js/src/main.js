"use strict";

const fs = require("fs");

const { formatStats, summarize } = require("./analytics");
const { History } = require("./history");
const {
  applyAdd,
  applyDelete,
  applyUndo,
  applyUpdate,
} = require("./mutations");
const {
  AppError,
  ParseError,
  parseAdd,
  parseId,
  parseList,
  parseStats,
  parseTop,
  parseUpdate,
} = require("./parser");
const { filterMatches, listMatches } = require("./query");
const { performanceScore, rankMatches } = require("./ranking");
const { Store } = require("./store");

function formatRecord(record) {
  return [
    "MATCH",
    record.id,
    record.sport,
    record.player,
    record.goals,
    record.assists,
    record.minutes,
    record.rating,
    performanceScore(record),
  ].join(" ");
}

function dispatch(tokens, store, history) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "ADD") {
    const result = applyAdd(store, history, parseAdd(args));
    return ["OK " + result.action + " " + result.id];
  }
  if (command === "UPDATE") {
    const result = applyUpdate(store, history, parseUpdate(args));
    return ["OK " + result.action + " " + result.id];
  }
  if (command === "DELETE") {
    const result = applyDelete(store, history, parseId(args));
    return ["OK " + result.action + " " + result.id];
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      throw new ParseError("SYNTAX");
    }
    const result = applyUndo(store, history);
    return ["OK UNDO " + result.action + " " + result.id];
  }
  if (command === "LIST") {
    const options = parseList(args);
    const matches = listMatches(store, options.sport, options.minimum);
    const lines = ["LIST " + matches.length];
    for (const record of matches) {
      lines.push(formatRecord(record));
    }
    return lines;
  }
  if (command === "TOP") {
    const options = parseTop(args);
    const matches = filterMatches(store, options.sport, null);
    const ranked = rankMatches(matches, options.limit);
    const lines = ["TOP " + ranked.length];
    for (let index = 0; index < ranked.length; index += 1) {
      lines.push("RANK " + (index + 1) + " " + ranked[index].record.id + " " +
        ranked[index].score);
    }
    return lines;
  }
  if (command === "STATS") {
    const sport = parseStats(args);
    return [formatStats(summarize(filterMatches(store, sport, null)))];
  }
  throw new ParseError("UNKNOWN");
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = line.split(/\s+/);
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    try {
      const output = dispatch(tokens, store, history);
      for (const item of output) {
        console.log(item);
      }
    } catch (error) {
      if (error instanceof AppError) {
        console.log("ERR " + error.code);
      } else {
        throw error;
      }
    }
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { dispatch, formatRecord, run };
