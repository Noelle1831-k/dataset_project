"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const RANK_MIN = 1;
const RANK_MAX = 1000;

function emitError(code) {
  console.log("ERR " + code);
}

function emitRows(rows) {
  for (let i = 0; i < rows.length; i += 1) {
    console.log(rows[i]);
  }
}

function runRank(state, args) {
  if (args.length !== 1) {
    return "BAD_ARGS";
  }
  const limit = parser.parseInteger(args[0]);
  if (!parser.inRange(limit, RANK_MIN, RANK_MAX)) {
    return "BAD_ARGS";
  }
  emitRows(ranking.topK(state, limit));
  return null;
}

function handle(state, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return true;
  }
  const word = tokens[0];
  const args = tokens.slice(1);
  let code = null;
  if (word === "QUIT") {
    if (args.length > 0) {
      emitError("BAD_ARGS");
      return true;
    }
    return false;
  }
  if (word === "ADD") {
    code = mutations.doAdd(state, args);
  } else if (word === "UPD") {
    code = mutations.doUpd(state, args);
  } else if (word === "DEL") {
    code = mutations.doDel(state, args);
  } else if (word === "PLAN") {
    code = mutations.doPlan(state, args);
  } else if (word === "DONE") {
    code = mutations.doDone(state, args);
  } else if (word === "UNDO") {
    code = args.length > 0 ? "BAD_ARGS" : history.undo(state);
  } else if (word === "LIST") {
    code = args.length > 0 ? "BAD_ARGS" : null;
    if (code === null) {
      emitRows(query.listTasks(state));
    }
  } else if (word === "RANK") {
    code = runRank(state, args);
  } else if (word === "STATS") {
    code = args.length > 0 ? "BAD_ARGS" : null;
    if (code === null) {
      console.log(analytics.statsLine(state));
    }
  } else {
    emitError("UNKNOWN");
    return true;
  }
  if (code !== null) {
    emitError(code);
  }
  return true;
}

function run(text) {
  const state = store.newStore();
  const lines = text.split("\n");
  let active = true;
  let index = 0;
  while (active && index < lines.length) {
    active = handle(state, lines[index]);
    index += 1;
    if (active && state.hist.length > history.MAX_HISTORY) {
      history.clear(state);
    }
  }
  return 0;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  const code = run(text);
  return code;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = {
  RANK_MIN,
  RANK_MAX,
  emitError,
  emitRows,
  runRank,
  handle,
  run,
  main,
};
