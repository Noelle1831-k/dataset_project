// Command router and stdin -> stdout execution loop.

const fs = require("fs");

const parser = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const hist = require("./history");
const { Store } = require("./store");

function applyEntry(state, entry) {
  if (entry === null || entry === undefined) {
    return false;
  }
  const ref = entry.after !== null ? entry.after : entry.before;
  if (ref === null) {
    return false;
  }
  const tid = ref.tid;
  if (entry.after === null) {
    state.dropTile(tid);
    return true;
  }
  const tile = entry.after.clone();
  state.tiles[tid] = tile;
  if (state.order.indexOf(tid) < 0) {
    state.order.push(tid);
  }
  return true;
}

function handleCanvas(state, tokens) {
  const args = parser.parseArgs(tokens, 1, tokens.length);
  if (args === null || args.length !== 2) {
    return "ERR ARG";
  }
  const code = mutations.doCanvas(state, args);
  return code === "OK" ? "OK" : "ERR " + code;
}

function handleCreate(state, journal, tokens) {
  if (tokens.length !== 9) {
    return "ERR ARG";
  }
  const args = parser.parseArgs(tokens, 2, 9);
  if (args === null || parser.parseId(tokens[1]) === null) {
    return "ERR ARG";
  }
  const tileId = tokens[1];
  const code = mutations.doCreate(state, [tileId].concat(args));
  if (code !== "OK") {
    return "ERR " + code;
  }
  journal.record("create", null, mutations.snapshot(state, tileId));
  return "OK";
}

function handleMove(state, journal, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARG";
  }
  const args = parser.parseArgs(tokens, 2, 4);
  if (args === null || parser.parseId(tokens[1]) === null) {
    return "ERR ARG";
  }
  const before = mutations.snapshot(state, tokens[1]);
  const code = mutations.doMove(state, [tokens[1]].concat(args));
  if (code !== "OK") {
    return "ERR " + code;
  }
  journal.record("move", before, mutations.snapshot(state, tokens[1]));
  return "OK";
}

function handleResize(state, journal, tokens) {
  if (tokens.length !== 5) {
    return "ERR ARG";
  }
  const args = parser.parseArgs(tokens, 2, 5);
  if (args === null || parser.parseId(tokens[1]) === null) {
    return "ERR ARG";
  }
  const before = mutations.snapshot(state, tokens[1]);
  const code = mutations.doResize(state, [tokens[1]].concat(args));
  if (code !== "OK") {
    return "ERR " + code;
  }
  journal.record("resize", before, mutations.snapshot(state, tokens[1]));
  return "OK";
}

function handleDelete(state, journal, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARG";
  }
  if (parser.parseId(tokens[1]) === null) {
    return "ERR ARG";
  }
  const before = mutations.snapshot(state, tokens[1]);
  const code = mutations.doDelete(state, [tokens[1]]);
  if (code !== "OK") {
    return "ERR " + code;
  }
  journal.record("delete", before, null);
  return "OK";
}

function dispatch(state, journal, tokens) {
  const cmd = tokens[0];
  if (cmd === "CANVAS") {
    return [handleCanvas(state, tokens)];
  }
  if (cmd === "CREATE") {
    return [handleCreate(state, journal, tokens)];
  }
  if (cmd === "MOVE") {
    return [handleMove(state, journal, tokens)];
  }
  if (cmd === "RESIZE") {
    return [handleResize(state, journal, tokens)];
  }
  if (cmd === "DELETE") {
    return [handleDelete(state, journal, tokens)];
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    let entry = journal.takeUndo();
    if (entry === null) {
      entry = journal.takeRedo();
    }
    if (entry === null) {
      return ["ERR EMPTY"];
    }
    applyEntry(state, entry);
    return ["OK"];
  }
  if (cmd === "LIST") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return query.listTiles(state);
  }
  if (cmd === "QUERY") {
    if (tokens.length !== 3) {
      return ["ERR ARG"];
    }
    const args = parser.parseArgs(tokens, 1, 3);
    if (args === null) {
      return ["ERR ARG"];
    }
    return [query.queryPoint(state, args[0], args[1])];
  }
  if (cmd === "RANK") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const args = parser.parseArgs(tokens, 1, 2);
    if (args === null) {
      return ["ERR ARG"];
    }
    if (args[0] < 0 || args[0] > 1000) {
      return ["ERR RANGE"];
    }
    return ranking.renderRank(state, args[0]);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return [analytics.statsLine(state)];
  }
  return ["ERR CMD"];
}

function runStream(text) {
  const state = new Store();
  const journal = new hist.History();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const out = dispatch(state, journal, tokens);
    for (let j = 0; j < out.length; j += 1) {
      console.log(out[j]);
    }
  }
  return 0;
}

function main(argv) {
  if (argv.length > 2 && argv[2] === "--help") {
    console.log("photo layout designer: stdin commands -> stdout records");
    return 0;
  }
  const text = fs.readFileSync(0, "utf8");
  return runStream(text);
}

if (require.main === module) {
  process.exit(main(process.argv));
}

module.exports = { applyEntry, dispatch, runStream, main };
