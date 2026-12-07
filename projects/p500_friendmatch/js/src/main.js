"use strict";
const fs = require("fs");
const { computeStats, formatStats } = require("./analytics");
const { History, performUndo } = require("./history");
const { addProfile, deleteProfile, updateProfile } = require("./mutations");
const { parseId, parseInteger, parseInterests, tokenize } = require("./parser");
const { searchCandidates } = require("./query");
const { rankMatches, rankSearch } = require("./ranking");
const { Store } = require("./store");

function handleMatch(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const profileId = parseId(args[0]);
  const limit = parseInteger(args[1]);
  if (profileId === null) {
    return ["ERR ID"];
  }
  if (limit === null || limit < 1 || limit > 10) {
    return ["ERR K"];
  }
  const target = store.get(profileId);
  if (target === undefined) {
    return ["ERR NO_USER"];
  }
  const rows = rankMatches(store, target, limit);
  const lines = ["MATCH " + profileId + " " + rows.length];
  rows.forEach((row, index) => {
    lines.push("M " + (index + 1) + " " + row.id + " " + row.score + " " +
      row.shared + " " + row.same_city + " " + row.age_gap);
  });
  lines.push("END");
  return lines;
}

function handleSearch(store, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const tags = parseInterests(args[0]);
  const minAge = parseInteger(args[1]);
  const maxAge = parseInteger(args[2]);
  if (tags === null) {
    return ["ERR INTERESTS"];
  }
  if (minAge === null || maxAge === null || minAge < 0 || maxAge > 120) {
    return ["ERR RANGE"];
  }
  if (minAge > maxAge) {
    return ["ERR RANGE"];
  }
  const rows = rankSearch(searchCandidates(store, tags, minAge, maxAge));
  const lines = ["SEARCH " + rows.length];
  rows.forEach((row, index) => {
    lines.push("S " + (index + 1) + " " + row.id + " " + row.shared + " " +
      row.age + " " + row.city);
  });
  lines.push("END");
  return lines;
}

function dispatch(line, store, history) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], quit: false };
  }
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "QUIT") {
    return { lines: args.length === 0 ? [] : ["ERR ARG"], quit: args.length === 0 };
  }
  if (command === "ADD") {
    return { lines: [addProfile(store, history, args)], quit: false };
  }
  if (command === "UPDATE") {
    return { lines: [updateProfile(store, history, args)], quit: false };
  }
  if (command === "DELETE") {
    return { lines: [deleteProfile(store, history, args)], quit: false };
  }
  if (command === "MATCH") {
    return { lines: handleMatch(store, args), quit: false };
  }
  if (command === "SEARCH") {
    return { lines: handleSearch(store, args), quit: false };
  }
  if (command === "UNDO") {
    const lines = args.length === 0 ? [performUndo(history, store)] : ["ERR ARG"];
    return { lines, quit: false };
  }
  if (command === "STATS") {
    const lines = args.length === 0
      ? [formatStats(computeStats(store))]
      : ["ERR ARG"];
    return { lines, quit: false };
  }
  return { lines: ["ERR CMD"], quit: false };
}

function run() {
  const store = new Store();
  const history = new History();
  const source = fs.readFileSync(0, "utf8");
  const output = [];
  for (const line of source.split(/\r?\n/)) {
    const result = dispatch(line, store, history);
    for (const text of result.lines) {
      output.push(text);
    }
    if (result.quit) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
