// Command router and stdin -> stdout execution loop.

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function doInit(w, hist, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const width = parser.parseIntArg(tokens, 1, 1, 99);
  const height = parser.parseIntArg(tokens, 2, 1, 99);
  if (!width.ok || !height.ok) {
    return ["ERR RANGE"];
  }
  w.reset(width.value, height.value);
  hist.clear();
  return [`OK INIT ${width.value} ${height.value}`];
}

function mutate(w, hist, fn, tokens) {
  hist.push(w);
  const line = fn(w, tokens);
  if (line.startsWith("ERR")) {
    hist.stack.pop();
    return [line];
  }
  return [line];
}

function doUndo(w, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const n = parser.parseIntArg(tokens, 1, 1, 50);
  if (!n.ok) {
    return ["ERR RANGE"];
  }
  return [history.undo(w, hist, n.value)];
}

function dispatch(w, hist, tokens) {
  const cmd = tokens[0];
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "INIT") {
    return doInit(w, hist, tokens);
  }
  if (!w.inited) {
    return ["ERR NOINIT"];
  }
  if (cmd === "ADD") {
    return mutate(w, hist, mutations.addEntity, tokens);
  }
  if (cmd === "MOVE") {
    return mutate(w, hist, mutations.moveEntity, tokens);
  }
  if (cmd === "SHOOT") {
    return mutate(w, hist, mutations.shoot, tokens);
  }
  if (cmd === "STEP") {
    return mutate(w, hist, mutations.step, tokens);
  }
  if (cmd === "UNDO") {
    return doUndo(w, hist, tokens);
  }
  if (cmd === "QUERY") {
    return query.dispatchQuery(w, tokens);
  }
  if (cmd === "RANK") {
    return ranking.rank(w, tokens);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return analytics.stats(w, hist);
  }
  if (cmd === "STATE") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return analytics.state(w, hist);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const world = new store.World();
  const hist = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const out = dispatch(world, hist, tokens);
    if (out === null) {
      break;
    }
    for (const line of out) {
      console.log(line);
    }
  }
  return 0;
}

process.exitCode = main();
