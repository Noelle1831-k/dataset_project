"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

const CAP_LIMIT = 256;

function resolveField(token) {
  if (token === "score") {
    return "score";
  }
  return parser.normalizeField(token);
}

function cmdList(store, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR SYNTAX"];
  }
  const minScore = parser.parseBounded(args[0], 0, 10000);
  if (minScore === null) {
    return ["ERR BAD_ARG"];
  }
  let limit = CAP_LIMIT;
  if (args.length === 2) {
    limit = parser.parseBounded(args[1], 1, CAP_LIMIT);
    if (limit === null) {
      return ["ERR BAD_ARG"];
    }
  }
  const chosen = ranking.rankItems(query.filterByScore(store.allItems(), minScore), limit);
  const lines = ["LIST " + chosen.length];
  for (const item of chosen) {
    lines.push(query.formatMod(item));
  }
  return lines;
}

function cmdRank(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = parser.parseBounded(args[0], 1, CAP_LIMIT);
  if (limit === null) {
    return ["ERR BAD_ARG"];
  }
  const chosen = ranking.rankItems(store.allItems(), limit);
  const lines = ["RANK " + chosen.length];
  let position = 1;
  for (const item of chosen) {
    lines.push(ranking.rankLine(position, item));
    position += 1;
  }
  return lines;
}

function cmdStats(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const field = resolveField(args[0]);
  if (field === null || parser.NUMERIC_FIELDS.indexOf(field) < 0) {
    return ["ERR BAD_ARG"];
  }
  return [analytics.formatStats(field, store.allItems())];
}

function cmdScan(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const field = resolveField(args[0]);
  if (field === null || parser.NUMERIC_FIELDS.indexOf(field) < 0) {
    return ["ERR BAD_ARG"];
  }
  const low = parser.parseBounded(args[1], 0, 10000);
  const high = parser.parseBounded(args[2], 0, 10000);
  if (low === null || high === null || low > high) {
    return ["ERR BAD_ARG"];
  }
  const hits = query.scanRange(store.allItems(), field, low, high);
  const lines = ["SCAN " + hits.length];
  for (const item of hits) {
    lines.push(query.formatMod(item));
  }
  return lines;
}

function cmdRecommend(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const ident = args[0];
  if (!parser.validIdent(ident)) {
    return ["ERR BAD_ARG"];
  }
  const item = store.get(ident);
  if (item === null) {
    return ["ERR NO_ENTITY"];
  }
  const tips = ranking.recommendations(item);
  const lines = ["RECOMMEND " + ident + " " + tips.length];
  for (const tip of tips) {
    lines.push("- " + tip[0] + " gain=" + tip[1]);
  }
  return lines;
}

function dispatch(store, mutator, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  switch (cmd) {
    case "ADD":
      return [mutator.add(args)];
    case "UPDATE":
      return [mutator.update(args)];
    case "DEL":
    case "REMOVE":
      return [mutator.delete(args)];
    case "UNDO":
      return [mutator.undo(args)];
    case "SHOW": {
      if (args.length !== 1) {
        return ["ERR SYNTAX"];
      }
      const item = store.get(args[0]);
      if (item === null) {
        return ["ERR NO_ENTITY"];
      }
      return [query.formatMod(item)];
    }
    case "LIST":
      return cmdList(store, args);
    case "RANK":
      return cmdRank(store, args);
    case "STATS":
      return cmdStats(store, args);
    case "SCAN":
      return cmdScan(store, args);
    case "RECOMMEND":
      return cmdRecommend(store, args);
    case "REPORT":
      if (args.length !== 0) {
        return ["ERR SYNTAX"];
      }
      return [analytics.formatReport(store.allItems())];
    default:
      return ["ERR SYNTAX"];
  }
}

function main() {
  const store = new storeModule.Store();
  const mutator = new mutations.Mutator(store, new historyModule.History());
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  for (const row of rows) {
    if (parser.isBlank(row)) {
      continue;
    }
    const tokens = parser.splitFields(row);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const lines = dispatch(store, mutator, tokens);
    for (const line of lines) {
      process.stdout.write(line + "\n");
    }
  }
  return 0;
}

main();
