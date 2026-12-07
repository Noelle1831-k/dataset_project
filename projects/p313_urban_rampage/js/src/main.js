const fs = require("fs");
const store = require("./store");
const parser = require("./parser");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleInit(world, hist, tokens) {
  if (tokens.length !== 4) {
    return ["ERR INIT_ARGS"];
  }
  const seed = parser.parseRange(tokens[1], -1000000, 1000000000);
  const cap = parser.parseRange(tokens[2], 1, 64);
  const limit = parser.parseRange(tokens[3], 0, store.MAX_HEAT);
  if (seed === null) {
    return ["ERR INIT_ARGS"];
  }
  if (cap === null || limit === null) {
    return ["ERR INIT_RANGE"];
  }
  world.reset(seed, cap, limit);
  hist.clear();
  return ["OK INIT " + cap + " " + limit];
}

function handleUndo(world, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR UNDO_ARGS"];
  }
  const count = parser.parseRange(tokens[1], 1, history.UNDO_MAX);
  if (count === null) {
    return ["ERR UNDO_RANGE"];
  }
  if (hist.depth() === 0) {
    return ["ERR UNDO_EMPTY"];
  }
  const applied = hist.undo(count, world);
  return ["OK UNDO " + applied + " " + hist.depth()];
}

function dispatch(world, hist, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const cmd = tokens[0];
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "INIT") {
    return handleInit(world, hist, tokens);
  }
  if (!world.hasInit) {
    return ["ERR NO_INIT"];
  }
  if (cmd === "ADD") {
    const parsed = mutations.parseAdd(tokens.slice(1));
    if (parsed.code !== null) {
      return [parsed.code];
    }
    const res = mutations.applyAdd(world, parsed.fields, hist);
    world.tick += res.ticks;
    return res.lines;
  }
  if (cmd === "ACT") {
    const parsed = mutations.parseAct(tokens.slice(1));
    if (parsed.code !== null) {
      return [parsed.code];
    }
    const res = mutations.applyAct(world, parsed.args, hist);
    world.tick += res.ticks;
    return res.lines;
  }
  if (cmd === "UNDO") {
    return handleUndo(world, hist, tokens);
  }
  if (cmd === "QUERY") {
    return query.dispatch(world, tokens);
  }
  if (cmd === "RANK") {
    return ranking.rank(world, tokens);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR STATS_ARGS"];
    }
    return [analytics.stats(world)];
  }
  if (cmd === "STATE") {
    if (tokens.length !== 1) {
      return ["ERR STATE_ARGS"];
    }
    return [analytics.state(world, hist)];
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(text) {
  const world = new store.World();
  const hist = new history.History();
  const rawLines = text.split("\n");
  const out = [];
  for (let i = 0; i < rawLines.length; i += 1) {
    let line = rawLines[i];
    if (line.endsWith("\r")) {
      line = line.slice(0, line.length - 1);
    }
    const lines = dispatch(world, hist, line);
    if (lines === null) {
      break;
    }
    for (let j = 0; j < lines.length; j += 1) {
      out.push(lines[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  process.exit(0);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, handleInit, handleUndo, run };
