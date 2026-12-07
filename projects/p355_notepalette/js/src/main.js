"use strict";

const fs = require("fs");

const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { aggregate, paletteStats } = require("./analytics");
const { History } = require("./history");
const { arity, parseUint, tokenize } = require("./parser");
const { Store } = require("./store");

const MUTATING = ["PALETTE", "ADD", "DEL", "MOVE", "DUP"];
const PID_MIN = 1;
const PID_MAX = 999999;

function statsLines(store, toks) {
  if (!arity(toks, 1, 1)) {
    return ["ERR ARGS"];
  }
  if (toks[1].toUpperCase() === "ALL") {
    const agg = aggregate(store);
    return ["SA " + agg.palettes + " " + agg.colors + " " + agg.avg + " " + agg.buckets];
  }
  const pid = parseUint(toks[1], PID_MIN, PID_MAX);
  if (pid === null) {
    return ["ERR ARGS"];
  }
  const pal = store.get(pid);
  if (pal === undefined) {
    return ["ERR NOENT"];
  }
  const st = paletteStats(pal.colors);
  return ["S " + pid + " " + st.n + " " + st.avg + " " + st.min + " " +
          st.max + " " + st.buckets + " " + st.contrast];
}

function run(text) {
  const store = new Store();
  const history = new History();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const toks = tokenize(lines[i]);
    if (toks.length === 0) {
      continue;
    }
    const cmd = toks[0].toUpperCase();
    if (cmd === "QUIT") {
      break;
    }
    if (MUTATING.includes(cmd)) {
      const snapshot = history.begin(store);
      const result = mutations.dispatch(store, cmd, toks);
      if (result.ok) {
        history.commit(snapshot, cmd);
      }
      out.push(result.line);
      continue;
    }
    if (cmd === "UNDO") {
      out.push(history.handle(store, toks).line);
      continue;
    }
    if (cmd === "SHOW") {
      const rows = query.handle(store, toks);
      for (let j = 0; j < rows.length; j += 1) {
        out.push(rows[j]);
      }
      continue;
    }
    if (cmd === "RANK") {
      const rows = ranking.handle(store, toks);
      for (let j = 0; j < rows.length; j += 1) {
        out.push(rows[j]);
      }
      continue;
    }
    if (cmd === "STATS") {
      const rows = statsLines(store, toks);
      for (let j = 0; j < rows.length; j += 1) {
        out.push(rows[j]);
      }
      continue;
    }
    out.push("ERR CMD");
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exit(main());
