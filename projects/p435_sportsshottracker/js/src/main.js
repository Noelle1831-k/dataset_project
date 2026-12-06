const fs = require("fs");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const mutations = require("./mutations");
const historyModule = require("./history");
const { History } = require("./history");
const { Store } = require("./store");

function emitError(code) {
  console.log("ERR " + code);
}

function handleAdd(store, record, tokens) {
  if (tokens.length !== 6) {
    emitError("BAD_ARG");
    return;
  }
  const values = parser.parseShotArgs(tokens.slice(1));
  if (values === null) {
    emitError("BAD_ARG");
    return;
  }
  const error = mutations.addShot(store, record, values);
  if (error !== null) {
    emitError(error);
    return;
  }
  console.log("OK ADD " + values.id);
}

function handleUpdate(store, record, tokens) {
  if (tokens.length !== 6) {
    emitError("BAD_ARG");
    return;
  }
  const values = parser.parseShotArgs(tokens.slice(1));
  if (values === null) {
    emitError("BAD_ARG");
    return;
  }
  const error = mutations.updateShot(store, record, values);
  if (error !== null) {
    emitError(error);
    return;
  }
  console.log("OK UPDATE " + values.id);
}

function handleDelete(store, record, tokens) {
  if (tokens.length !== 2 || !parser.validName(tokens[1])) {
    emitError("BAD_ARG");
    return;
  }
  const error = mutations.deleteShot(store, record, tokens[1]);
  if (error !== null) {
    emitError(error);
    return;
  }
  console.log("OK DEL " + tokens[1]);
}

function handleUndo(store, record, tokens) {
  if (tokens.length !== 1) {
    emitError("BAD_ARG");
    return;
  }
  const entry = historyModule.undo(store, record);
  if (entry === null) {
    emitError("NO_HISTORY");
    return;
  }
  console.log(`UNDO ${entry.kind} ${entry.id}`);
}

function handleList(store, tokens) {
  if (tokens.length !== 3) {
    emitError("BAD_ARG");
    return;
  }
  const player = tokens[1];
  const status = parser.parseStatus(tokens[2]);
  if ((player !== "*" && !parser.validName(player)) || status === null) {
    emitError("BAD_ARG");
    return;
  }
  query.listShots(store, player, status);
}

function handleRank(store, tokens) {
  if (tokens.length !== 3) {
    emitError("BAD_ARG");
    return;
  }
  const metric = parser.parseMetric(tokens[1]);
  const topN = parser.parseUint(tokens[2], 1, 50);
  if (metric === null || topN === null) {
    emitError("BAD_ARG");
    return;
  }
  ranking.rankPlayers(store, metric, topN);
}

function handleStats(store, tokens) {
  if (tokens.length > 2) {
    emitError("BAD_ARG");
    return;
  }
  const scope = tokens.length === 1 ? "*" : tokens[1];
  if (scope !== "*" && !parser.validName(scope)) {
    emitError("BAD_ARG");
    return;
  }
  const stats = analytics.statsForScope(store, scope);
  if (stats === null) {
    emitError("NOT_FOUND");
    return;
  }
  analytics.printStats(scope, stats);
}

function dispatch(store, record, tokens) {
  const command = tokens[0];
  if (command === "ADD") {
    handleAdd(store, record, tokens);
  } else if (command === "UPDATE") {
    handleUpdate(store, record, tokens);
  } else if (command === "DEL") {
    handleDelete(store, record, tokens);
  } else if (command === "UNDO") {
    handleUndo(store, record, tokens);
  } else if (command === "LIST") {
    handleList(store, tokens);
  } else if (command === "RANK") {
    handleRank(store, tokens);
  } else if (command === "STATS") {
    handleStats(store, tokens);
  } else {
    emitError("BAD_CMD");
  }
}

function main() {
  const store = new Store();
  const record = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        return 0;
      }
      emitError("BAD_ARG");
      continue;
    }
    dispatch(store, record, tokens);
  }
  return 0;
}

if (require.main === module) {
  const result = main();
  process.exitCode = result;
}

module.exports = { main };
