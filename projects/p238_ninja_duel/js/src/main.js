const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const st = require("./store");

function handleInit(store, hist, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const count = parser.parseIntStrict(args[0]);
  if (count === null) {
    return "ERR ARGS";
  }
  if (count < 1 || count > st.MAX_DUELS) {
    return "ERR RANGE";
  }
  st.initDuels(store, count);
  history.clear(hist);
  return "OK INIT " + count;
}

function dispatch(store, hist, cmd, args) {
  if (cmd === "INIT") {
    return handleInit(store, hist, args);
  }
  if (cmd === "SPAWN") {
    return mutations.spawnDuelist(store, hist, args);
  }
  if (cmd === "MOVE") {
    return mutations.moveDuelist(store, hist, args);
  }
  if (cmd === "STRIKE") {
    return mutations.strikeTarget(store, hist, args);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return history.handleUndo(store, hist);
  }
  if (cmd === "STATE") {
    return query.handleState(store, args);
  }
  if (cmd === "TOP") {
    return ranking.handleTop(store, args);
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return analytics.handleStats(store, hist);
  }
  if (cmd === "RESET") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return mutations.resetDuel(store, hist);
  }
  return "ERR CMD";
}

function run(text) {
  const store = st.createStore();
  const hist = history.createHistory();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const toks = parser.tokenize(lines[i]);
    if (toks.length === 0) {
      continue;
    }
    const cmd = toks[0].toUpperCase();
    if (cmd === "QUIT") {
      break;
    }
    out.push(dispatch(store, hist, cmd, toks.slice(1)));
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  for (let i = 0; i < lines.length; i += 1) {
    process.stdout.write(lines[i] + "\n");
  }
}

main();
