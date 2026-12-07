"use strict";

const fs = require("fs");
const { InputError, parse_line } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const {
  add_player, update_player, delete_player, reset_state, perform_undo
} = require("./mutations");
const { query_range } = require("./query");
const { rank_players } = require("./ranking");
const { format_stats } = require("./analytics");

const QUIT_MARKER = "__QUIT__";

function dispatch(store, history, command, args) {
  if (command === "INIT") {
    return [reset_state(store, history, args)];
  }
  if (command === "ADD") {
    return [add_player(store, history, args)];
  }
  if (command === "UPDATE") {
    return [update_player(store, history, args)];
  }
  if (command === "DEL") {
    return [delete_player(store, history, args)];
  }
  if (command === "UNDO") {
    return [perform_undo(store, history, args)];
  }
  if (command === "QUERY") {
    return query_range(store, args);
  }
  if (command === "RANK") {
    return rank_players(store, args);
  }
  if (command === "STATS") {
    return format_stats(store, args);
  }
  if (command === "QUIT") {
    if (args.length !== 0) {
      throw new InputError("ERR SYNTAX");
    }
    return [QUIT_MARKER];
  }
  throw new InputError("ERR SYNTAX");
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = [];
  for (const raw_line of lines) {
    try {
      const parsed = parse_line(raw_line);
      if (parsed === null) {
        continue;
      }
      const result = dispatch(store, history, parsed.command, parsed.args);
      if (result.length > 0 && result[0] === QUIT_MARKER) {
        break;
      }
      for (const line of result) {
        output.push(line);
      }
    } catch (error) {
      if (error instanceof InputError) {
        output.push(error.code);
      } else {
        throw error;
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
module.exports = { dispatch, run, QUIT_MARKER };
