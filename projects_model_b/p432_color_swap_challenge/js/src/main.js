"use strict";

const fs = require("fs");
const { commandArity, parseLine } = require("./lexer");
const { createJournal } = require("./journal");
const { renderBoard, renderFilter, renderInit, renderStats, renderSwap, renderUndo } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPositions, leaderboard } = require("./search");

function handleCommand(parsed, registry, operations, emit) {
  const command = parsed.command;
  const args = parsed.args;
  if (command === "QUIT" || command === "EXIT") {
    return true;
  }
  if (command === "INIT") {
    const result = operations.start(args);
    emit(result.ok ? renderInit(result.payload) : `ERR ${result.payload}`);
    return false;
  }
  if (command === "SWAP") {
    const result = operations.swap(args[0], args[1], args[2], args[3]);
    emit(result.ok ? renderSwap(result.payload) : `ERR ${result.payload}`);
    return false;
  }
  if (command === "UNDO") {
    const result = operations.undo();
    emit(result.ok ? renderUndo(result.payload) : `ERR ${result.payload}`);
    return false;
  }
  if (command === "FILTER") {
    const result = operations.filterColor(args[0]);
    if (!result.ok) {
      emit(`ERR ${result.payload}`);
    } else {
      for (const line of renderFilter(result.payload, filterPositions(registry.board, result.payload))) {
        emit(line);
      }
    }
    return false;
  }
  if (command === "BOARD") {
    if (!registry.hasGame()) {
      emit("ERR NO_GAME");
    } else {
      for (const line of renderBoard(registry)) {
        emit(line);
      }
    }
    return false;
  }
  if (command === "STATS") {
    if (!registry.hasGame()) {
      emit("ERR NO_GAME");
    } else {
      emit(renderStats(registry, leaderboard(registry.board)));
    }
    return false;
  }
  emit("ERR UNKNOWN_CMD");
  return false;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = [];
  const emit = (line) => output.push(line);
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  let stopped = false;
  for (const raw of lines) {
    if (stopped) {
      break;
    }
    const parsed = parseLine(raw);
    if (parsed.blank) {
      continue;
    }
    if (parsed.error !== null) {
      emit(`ERR ${parsed.error}`);
      continue;
    }
    const expected = commandArity(parsed.command);
    if (expected >= 0 && parsed.args.length !== expected) {
      emit("ERR SYNTAX");
      continue;
    }
    stopped = handleCommand(parsed, registry, operations, emit);
  }
  process.stdout.write(output.length > 0 ? output.join("\n") + "\n" : "");
}

if (require.main === module) {
  main();
}

module.exports = { handleCommand, main };
