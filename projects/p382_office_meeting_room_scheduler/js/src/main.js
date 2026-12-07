"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function writeLine(line) {
  process.stdout.write(line + "\n");
}

function emitError(code) {
  writeLine("ERR " + code);
}

function finishMutation(undoStack, result) {
  if (result.error !== null) {
    undoStack.discard();
    emitError(result.error);
    return;
  }
  writeLine(result.line);
}

function handleQuery(store, tokens) {
  const args = parser.parseUintArgs(tokens, 3);
  if (args === null) {
    emitError(tokens.length !== 4 ? "SYNTAX" : "ARG");
    return true;
  }
  if (store.room(args[0]) === undefined) {
    emitError("ROOM_NOT_FOUND");
    return true;
  }
  const timeError = mutations.validateInterval(args[1], args[2]);
  if (timeError !== null) {
    emitError(timeError);
    return true;
  }
  for (const line of query.formatQuery(query.queryBookings(store, args[0], args[1], args[2]))) {
    writeLine(line);
  }
  return true;
}

function dispatch(store, undoStack, tokens) {
  const command = parser.commandOf(tokens);
  if (command === null) {
    return true;
  }
  if (command === "QUIT") {
    return false;
  }
  if (command === "ROOM") {
    const args = parser.parseUintArgs(tokens, 3);
    if (args === null) {
      emitError(tokens.length !== 4 ? "SYNTAX" : "ARG");
      return true;
    }
    undoStack.record(store, "ROOM");
    finishMutation(undoStack, mutations.roomCommand(store, args[0], args[1], args[2]));
    return true;
  }
  if (command === "BOOK") {
    const args = parser.parseUintArgs(tokens, 5);
    if (args === null) {
      emitError(tokens.length !== 6 ? "SYNTAX" : "ARG");
      return true;
    }
    undoStack.record(store, "BOOK");
    finishMutation(
      undoStack,
      mutations.bookCommand(store, args[0], args[1], args[2], args[3], args[4])
    );
    return true;
  }
  if (command === "CANCEL") {
    const args = parser.parseUintArgs(tokens, 1);
    if (args === null) {
      emitError(tokens.length !== 2 ? "SYNTAX" : "ARG");
      return true;
    }
    undoStack.record(store, "CANCEL");
    finishMutation(undoStack, mutations.cancelCommand(store, args[0]));
    return true;
  }
  if (command === "MOVE") {
    const args = parser.parseUintArgs(tokens, 4);
    if (args === null) {
      emitError(tokens.length !== 5 ? "SYNTAX" : "ARG");
      return true;
    }
    undoStack.record(store, "MOVE");
    finishMutation(
      undoStack,
      mutations.moveCommand(store, args[0], args[1], args[2], args[3])
    );
    return true;
  }
  if (command === "QUERY") {
    return handleQuery(store, tokens);
  }
  if (command === "RANK") {
    const args = parser.parseUintArgs(tokens, 1);
    if (args === null) {
      emitError(tokens.length !== 2 ? "SYNTAX" : "ARG");
      return true;
    }
    if (args[0] <= 0) {
      emitError("RANGE");
      return true;
    }
    for (const line of ranking.formatRank(ranking.rankedRooms(store, args[0]))) {
      writeLine(line);
    }
    return true;
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      emitError("SYNTAX");
      return true;
    }
    writeLine(analytics.formatStats(analytics.collectStats(store)));
    return true;
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      emitError("SYNTAX");
      return true;
    }
    const action = undoStack.undo(store);
    if (action === null) {
      emitError("NO_UNDO");
    } else {
      writeLine("OK UNDO " + action);
    }
    return true;
  }
  emitError("UNKNOWN");
  return true;
}

function run() {
  const store = new Store();
  const undoStack = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const rawLine of lines) {
    const tokens = parser.tokenize(rawLine);
    if (tokens === null) {
      continue;
    }
    if (!dispatch(store, undoStack, tokens)) {
      break;
    }
  }
  return 0;
}

process.exitCode = run();
