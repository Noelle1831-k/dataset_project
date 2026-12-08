"use strict";
const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { OpError, createOps } = require("./ops");

function dispatch(ops, command, args) {
  const table = {
    INIT: ops.handleInit, MOVE: ops.handleMove, UNDO: ops.handleUndo,
    EVAL: ops.handleEval, FILTER: ops.handleFilter, REPORT: ops.handleReport
  };
  const handler = table[command];
  if (handler === undefined) throw new OpError("CMD");
  return handler(args);
}

function runCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    if (raw.trim() === "") continue;
    const tokens = tokenize(raw);
    const command = tokens[0];
    const args = tokens.slice(1);
    if (command === "QUIT" || command === "EXIT") return;
    let lines;
    try {
      lines = dispatch(ops, command, args);
    } catch (error) {
      if (error instanceof LexError || error instanceof OpError) lines = [`ERR ${error.code}`];
      else throw error;
    }
    for (const line of lines) process.stdout.write(`${line}\n`);
  }
}

runCli();
