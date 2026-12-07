"use strict";

const { InputError, MAX_ID, MAX_METRIC, parse_int, valid_name } = require("./parser");

function read_metrics(args, offset) {
  if (args.length !== offset + 3) {
    throw new InputError("ERR SYNTAX");
  }
  const goals = parse_int(args[offset], 0, MAX_METRIC);
  const assists = parse_int(args[offset + 1], 0, MAX_METRIC);
  const saves = parse_int(args[offset + 2], 0, MAX_METRIC);
  return { goals, assists, saves };
}

function add_player(store, history, args) {
  if (args.length !== 5) {
    throw new InputError("ERR SYNTAX");
  }
  const player_id = parse_int(args[0], 1, MAX_ID);
  if (!valid_name(args[1])) {
    throw new InputError("ERR ARG");
  }
  const values = read_metrics(args, 2);
  if (store.has(player_id)) {
    throw new InputError("ERR DUP");
  }
  history.record(store.snapshot());
  store.add(player_id, args[1], values.goals, values.assists, values.saves);
  return `OK ADD ${player_id}`;
}

function update_player(store, history, args) {
  if (args.length !== 4) {
    throw new InputError("ERR SYNTAX");
  }
  const player_id = parse_int(args[0], 1, MAX_ID);
  const values = read_metrics(args, 1);
  if (!store.has(player_id)) {
    throw new InputError("ERR ID");
  }
  history.record(store.snapshot());
  store.update(player_id, values.goals, values.assists, values.saves);
  return `OK UPDATE ${player_id}`;
}

function delete_player(store, history, args) {
  if (args.length !== 1) {
    throw new InputError("ERR SYNTAX");
  }
  const player_id = parse_int(args[0], 1, MAX_ID);
  if (!store.has(player_id)) {
    throw new InputError("ERR ID");
  }
  history.record(store.snapshot());
  store.remove(player_id);
  return `OK DEL ${player_id}`;
}

function reset_state(store, history, args) {
  if (args.length !== 0) {
    throw new InputError("ERR SYNTAX");
  }
  store.reset();
  history.clear();
  return "OK INIT";
}

function perform_undo(store, history, args) {
  if (args.length !== 0) {
    throw new InputError("ERR SYNTAX");
  }
  const snapshot = history.undo();
  if (snapshot === null) {
    throw new InputError("ERR UNDO");
  }
  store.restore(snapshot);
  return "OK UNDO";
}

module.exports = {
  read_metrics, add_player, update_player, delete_player,
  reset_state, perform_undo
};
