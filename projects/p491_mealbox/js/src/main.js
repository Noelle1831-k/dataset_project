"use strict";

// MealBox command router and stdin -> stdout execution loop.

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, toks) {
  const cmd = toks[0];
  if (cmd === "DISH") {
    const code = mutations.add_dish(state, toks);
    if (code === null) {
      return ["OK DISH " + String(parser.parse_int(toks[1]))];
    }
    return ["ERR " + code];
  }
  if (cmd === "BOX") {
    const code = mutations.add_box(state, toks);
    if (code === null) {
      return ["OK BOX " + String(parser.parse_int(toks[1]))];
    }
    return ["ERR " + code];
  }
  if (cmd === "PICK" || cmd === "DROP") {
    let code = null;
    if (cmd === "PICK") {
      code = mutations.pick_dish(state, toks);
    } else {
      code = mutations.drop_dish(state, toks);
    }
    if (code !== null) {
      return ["ERR " + code];
    }
    const box = store.find_box(state, parser.parse_int(toks[1]));
    return ["OK " + cmd + " " + String(box.id) + " " +
      String(parser.parse_int(toks[2])) + " " + String(box.picks.length)];
  }
  if (cmd === "CONFIRM") {
    const code = mutations.confirm_box(state, toks);
    if (code !== null) {
      return ["ERR " + code];
    }
    const box = store.find_box(state, parser.parse_int(toks[1]));
    const discount = box.subtotal - box.total;
    return ["OK CONFIRM " + String(box.id) + " subtotal=" + String(box.subtotal) +
      " discount=" + String(discount) + " total=" + String(box.total) +
      " prep=" + String(box.prep) + " slot=" + String(box.slot)];
  }
  if (cmd === "CANCEL") {
    const code = mutations.cancel_box(state, toks);
    if (code === null) {
      return ["OK CANCEL " + String(parser.parse_int(toks[1]))];
    }
    return ["ERR " + code];
  }
  if (cmd === "UNDO") {
    if (toks.length !== 1) {
      return ["ERR ARGS"];
    }
    const kind = history.undo_last(state);
    if (kind === null) {
      return ["ERR NOUNDO"];
    }
    return ["OK UNDO " + kind];
  }
  if (cmd === "LIST") {
    if (toks.length !== 2) {
      return ["ERR ARGS"];
    }
    const status = query.resolve_status(toks[1]);
    if (status === null) {
      return ["ERR ARGS"];
    }
    const rows = query.list_rows(state, status);
    if (rows.length === 0) {
      return ["EMPTY"];
    }
    return rows;
  }
  if (cmd === "RANK") {
    if (toks.length !== 2) {
      return ["ERR ARGS"];
    }
    const limit = parser.parse_int(toks[1]);
    if (limit === null) {
      return ["ERR ARGS"];
    }
    if (limit < ranking.RANK_MIN || limit > ranking.RANK_MAX) {
      return ["ERR RANGE"];
    }
    const rows = ranking.rank_confirmed(state, limit);
    if (rows.length === 0) {
      return ["EMPTY"];
    }
    return rows;
  }
  if (cmd === "STATS") {
    if (toks.length !== 1) {
      return ["ERR ARGS"];
    }
    return analytics.summary_lines(state);
  }
  return ["ERR CMD"];
}

function run(text) {
  const state = store.init_state();
  const out = [];
  const lines = text.split(/\r\n|\r|\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const toks = parser.parse_command(lines[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    const rows = dispatch(state, toks);
    for (let j = 0; j < rows.length; j += 1) {
      out.push(rows[j]);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const out = run(data);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();

module.exports = { dispatch, run, main };
