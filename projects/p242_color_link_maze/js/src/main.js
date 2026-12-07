"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const analytics = require("./analytics");

const KNOWN = ["INIT", "NODE", "LINK", "UNDO", "QUERY", "SCORE", "STATS"];

function dispatch(store, tokens) {
  const cmd = tokens[0];
  if (cmd === "INIT") {
    const values = parser.parse_args(tokens.slice(1), 2);
    if (values === null) {
      return ["ERR ARGS"];
    }
    const rows = values[0];
    const cols = values[1];
    if (!parser.dim_ok(rows) || !parser.dim_ok(cols)) {
      return ["ERR RANGE"];
    }
    store.reset(rows, cols);
    return ["OK INIT " + rows + " " + cols];
  }
  if (!KNOWN.includes(cmd)) {
    return ["ERR CMD"];
  }
  if (!store.inited) {
    return ["ERR NOINIT"];
  }
  if (cmd === "NODE") {
    const values = parser.parse_args(tokens.slice(1), 3);
    if (values === null) {
      return ["ERR ARGS"];
    }
    return mutations.apply_node(store, values[0], values[1], values[2])[1];
  }
  if (cmd === "LINK") {
    if (tokens.length < 3) {
      return ["ERR ARGS"];
    }
    const color = parser.parse_int(tokens[1]);
    const count = parser.parse_int(tokens[2]);
    if (color === null || count === null) {
      return ["ERR ARGS"];
    }
    if (count < 0 || count > 200000) {
      return ["ERR ARGS"];
    }
    const coords = parser.parse_path(tokens.slice(3), count * 2);
    if (coords === null) {
      return ["ERR ARGS"];
    }
    return mutations.apply_link(store, color, coords)[1];
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    const line = history.undo(store);
    if (line === null) {
      return ["ERR EMPTY"];
    }
    return [line];
  }
  if (cmd === "QUERY") {
    return query.handle_query(store, tokens)[1];
  }
  if (cmd === "SCORE") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return ["SCORE " + analytics.compute_score(store)];
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return [analytics.format_stats(store)];
  }
  return ["ERR CMD"];
}

function run_stream(text) {
  const store = new Store();
  const out = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const line of dispatch(store, tokens)) {
      out.push(line);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run_stream(text);
  process.stdout.write(out.length > 0 ? out.join("\n") + "\n" : "");
}

if (require.main === module) {
  main();
}

module.exports = { KNOWN, dispatch, run_stream, main };
