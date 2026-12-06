"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeMod = require("./store");

class App {
  constructor() {
    this.store = new storeMod.Store();
    this.history = new history.History();
  }
}

function commit(app, result) {
  history.record(app, result[0], result[1], result[2]);
}

function handleAdd(app, argv, out) {
  commit(app, mutations.addGame(app, argv));
  out.push("OK ADD");
}

function handleUpdate(app, argv, out) {
  commit(app, mutations.updateGame(app, argv));
  out.push("OK UPDATE");
}

function handleDelete(app, argv, out) {
  commit(app, mutations.deleteGame(app, argv));
  out.push("OK DELETE");
}

function handleGoal(app, argv, out) {
  commit(app, mutations.scoreGoals(app, argv));
  out.push("OK GOAL");
}

function handleQuery(app, argv, out) {
  if (argv.length !== 2) {
    out.push("ERR SYNTAX");
    return;
  }
  const gid = parser.parsePositive(argv[1]);
  if (gid === null) {
    out.push("ERR ARG");
    return;
  }
  const game = query.byId(app, gid);
  if (game === null) {
    out.push("ERR NO_ID");
    return;
  }
  out.push(analytics.formatGame(game));
}

function handleTop(app, argv, out) {
  if (argv.length < 2 || argv.length > 3) {
    out.push("ERR SYNTAX");
    return;
  }
  const k = parser.parseInteger(argv[1]);
  if (k === null || k <= 0) {
    out.push("ERR ARG");
    return;
  }
  let floor = 0;
  if (argv.length === 3) {
    floor = parser.parseNonNegative(argv[2]);
    if (floor === null) {
      out.push("ERR ARG");
      return;
    }
  }
  const rows = query.filterMinGoals(app, floor);
  const pairs = ranking.rankPositions(rows, k);
  if (pairs.length === 0) {
    out.push("TOP empty");
    return;
  }
  for (let i = 0; i < pairs.length; i += 1) {
    out.push(analytics.formatRank(pairs[i][0], pairs[i][1]));
  }
}

function handleStats(app, argv, out) {
  if (argv.length > 2) {
    out.push("ERR SYNTAX");
    return;
  }
  let team = null;
  if (argv.length === 2) {
    team = parser.parseTeam(argv[1]);
    if (team === null) {
      out.push("ERR ARG");
      return;
    }
  }
  const rows = analytics.collect(app, team);
  out.push(analytics.formatStats(rows, team));
}

function handleUndo(app, argv, out) {
  if (argv.length !== 1) {
    out.push("ERR SYNTAX");
    return;
  }
  const gid = history.rollback(app);
  out.push("OK UNDO " + gid);
}

const HANDLERS = {
  ADD: handleAdd,
  UPDATE: handleUpdate,
  DELETE: handleDelete,
  GOAL: handleGoal,
  QUERY: handleQuery,
  TOP: handleTop,
  STATS: handleStats,
  UNDO: handleUndo,
};

function dispatch(app, line, out) {
  const argv = parser.tokenize(line);
  if (argv.length === 0) {
    return true;
  }
  const name = argv[0];
  if (name === "QUIT") {
    return false;
  }
  const handler = HANDLERS[name];
  if (handler === undefined) {
    out.push("ERR SYNTAX");
    return true;
  }
  try {
    handler(app, argv, out);
  } catch (err) {
    const code = err && err.code ? err.code : "ERR SYNTAX";
    out.push(code);
  }
  return true;
}

function main() {
  const app = new App();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    if (!dispatch(app, lines[i], out)) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { App, dispatch, main, HANDLERS };
