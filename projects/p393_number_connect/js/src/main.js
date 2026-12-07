const fs = require("fs");
const parser = require("./parser");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");

function doInit(store, hist, parts) {
  const args = parser.parseInit(parts);
  if (args === null) {
    console.log("ERR BAD_ARGS");
    return;
  }
  if (args.rows < 1 || args.rows > 20 || args.cols < 1 || args.cols > 20) {
    console.log("ERR RANGE");
    return;
  }
  if (args.target < 1 || args.target > args.rows * args.cols) {
    console.log("ERR RANGE");
    return;
  }
  store.reset(args.rows, args.cols, args.target);
  hist.clear();
  console.log(`OK INIT ${args.rows} ${args.cols} ${args.target}`);
}

function doSet(store, hist, parts) {
  const args = parser.parseSet(parts);
  if (args === null) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const error = mutations.applySet(store, hist, args.r, args.c, args.value);
  if (error !== null) {
    console.log(error);
    return;
  }
  console.log(`OK SET ${args.r} ${args.c} ${args.value}`);
}

function doStep(store, hist, parts) {
  const args = parser.parseStep(parts);
  if (args === null) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const error = mutations.applyStep(store, hist, args.r, args.c);
  if (error !== null) {
    console.log(error);
    return;
  }
  const complete = analytics.isComplete(store) ? 1 : 0;
  console.log(`OK STEP ${store.path.length} ${analytics.pathScore(store)} ${complete}`);
}

function doUndo(store, hist, parts) {
  if (parts.length !== 1) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const result = history.undoLast(store, hist);
  if (result.startsWith("ERR")) {
    console.log(result);
    return;
  }
  console.log(`OK UNDO ${result}`);
}

function doQuery(store, parts) {
  const args = parser.parseQuery(parts);
  if (args === null) {
    console.log("ERR BAD_ARGS");
    return;
  }
  if (!store.initialized) {
    console.log("ERR NO_INIT");
    return;
  }
  const result = query.rangeStats(store, args[0], args[1], args[2], args[3]);
  if (result === null) {
    console.log("ERR RANGE");
    return;
  }
  console.log(`QUERY ${result[0]} ${result[1]} ${result[2]} ${result[3]}`);
}

function doTop(store, parts) {
  const limit = parser.parseTop(parts);
  if (limit === null) {
    console.log("ERR BAD_ARGS");
    return;
  }
  if (!store.initialized) {
    console.log("ERR NO_INIT");
    return;
  }
  if (limit <= 0) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const result = ranking.rankCandidates(store, limit);
  console.log(`TOP ${result.length}`);
  for (let index = 0; index < result.length; index += 1) {
    const item = result[index];
    console.log(`CAND ${item.rank} ${item.r} ${item.c} ${item.value} ${item.mobility}`);
  }
}

function doStats(store, hist, parts) {
  if (parts.length !== 1) {
    console.log("ERR BAD_ARGS");
    return;
  }
  if (!store.initialized) {
    console.log("ERR NO_INIT");
    return;
  }
  const values = analytics.statsLine(store, hist);
  console.log(`STATS ${values.join(" ")}`);
}

function main() {
  const store = new Store();
  const hist = new history.History();
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const parts = parser.tokenize(lines[index]);
    if (parts.length === 0) {
      continue;
    }
    const command = parts[0];
    if (command === "QUIT") {
      break;
    }
    if (command === "INIT") {
      doInit(store, hist, parts);
    } else if (command === "SET") {
      doSet(store, hist, parts);
    } else if (command === "STEP") {
      doStep(store, hist, parts);
    } else if (command === "UNDO") {
      doUndo(store, hist, parts);
    } else if (command === "QUERY") {
      doQuery(store, parts);
    } else if (command === "TOP") {
      doTop(store, parts);
    } else if (command === "STATS") {
      doStats(store, hist, parts);
    } else {
      console.log("ERR UNKNOWN");
    }
  }
}

main();
