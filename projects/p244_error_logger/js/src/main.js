"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeOps = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MUTATORS = {
  ADD: mutations.mutAdd,
  UPDATE: mutations.mutUpdate,
  TAG: mutations.mutTag,
  UNTAG: mutations.mutUntag,
  RESOLVE: mutations.mutResolve,
  REOPEN: mutations.mutReopen,
  DEL: mutations.mutDel,
};

const READERS = {
  GET: query.cmdGet,
  QUERY: query.cmdQuery,
  RANK: ranking.cmdRank,
  STATS: analytics.cmdStats,
};

function dispatch(store, hist, tokens) {
  const verb = tokens[0];
  if (verb === "QUIT") {
    return null;
  }
  if (Object.prototype.hasOwnProperty.call(MUTATORS, verb)) {
    const outcome = MUTATORS[verb](store, tokens);
    if (outcome.err !== "") {
      return ["ERR " + outcome.err];
    }
    const res = outcome.res;
    hist.push(res.action, res.id, res.inverse);
    return [res.reply];
  }
  if (Object.prototype.hasOwnProperty.call(READERS, verb)) {
    return READERS[verb](store, tokens);
  }
  if (verb === "UNDO") {
    return history.cmdUndo(store, hist, tokens);
  }
  if (verb === "HISTORY") {
    return history.cmdHistory(store, hist, tokens);
  }
  if (verb === "DEPTH") {
    return history.cmdDepth(hist);
  }
  return ["ERR CMD"];
}

function runStream(text) {
  const store = new storeOps.Store();
  const hist = new history.History();
  const out = [];
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const raw = rows[i];
    if (raw.trim() === "") {
      continue;
    }
    const tokens = parser.splitTokens(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(store, hist, tokens);
    if (result === null) {
      break;
    }
    for (let j = 0; j < result.length; j += 1) {
      out.push(result[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = runStream(text);
  process.stdout.write(lines.join("\n"));
  if (lines.length > 0) {
    process.stdout.write("\n");
  }
}

main();

module.exports = { dispatch, runStream };
