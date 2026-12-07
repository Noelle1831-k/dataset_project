"use strict";

const fs = require("fs");
const { MAX_DEPTH, MAX_SCORE, MAX_TOP } = require("./domain");
const { createJournal } = require("./journal");
const {
  LexError,
  tokenize,
  validName,
  parseUint,
  requireArity,
  commandName,
} = require("./lexer");
const { renderReport } = require("./metrics");
const { success, failure, createOps } = require("./ops");
const { createRegistry } = require("./registry");
const { filterNotes, traverse } = require("./search");

function validId(token) {
  return validName(token, 16);
}

function handle(engine, tokens) {
  const command = commandName(tokens);
  if (command === "ADD") {
    requireArity(tokens, 5);
    if (!validId(tokens[1]) || !validName(tokens[2]) || !validName(tokens[3])) {
      return failure("BAD_ARG");
    }
    const score = parseUint(tokens[4], 0, MAX_SCORE);
    return engine.add(tokens[1], tokens[2], tokens[3], score);
  }
  if (command === "LINK") {
    requireArity(tokens, 3);
    if (!validId(tokens[1]) || !validId(tokens[2])) {
      return failure("BAD_ARG");
    }
    return engine.link(tokens[1], tokens[2]);
  }
  if (command === "UPDATE") {
    requireArity(tokens, 4);
    if (!validId(tokens[1]) || !validName(tokens[2])) {
      return failure("BAD_ARG");
    }
    const score = parseUint(tokens[3], 0, MAX_SCORE);
    return engine.update(tokens[1], tokens[2], score);
  }
  if (command === "REMOVE") {
    requireArity(tokens, 2);
    if (!validId(tokens[1])) {
      return failure("BAD_ARG");
    }
    return engine.remove(tokens[1]);
  }
  if (command === "ROLLBACK") {
    requireArity(tokens, 2);
    const steps = parseUint(tokens[1], 1, 10000);
    return engine.rollback(steps);
  }
  if (command === "CONNECT") {
    requireArity(tokens, 3);
    if (!validId(tokens[1])) {
      return failure("BAD_ARG");
    }
    const depth = parseUint(tokens[2], 0, MAX_DEPTH);
    if (!engine.registry.has(tokens[1])) {
      return failure("NOT_FOUND");
    }
    const result = traverse(engine.registry, tokens[1], depth);
    const lines = [
      `OK CONNECT ${tokens[1]}`,
      `NETWORK nodes=${result.nodes} edges=${result.edges}`,
    ];
    for (const [level, ids] of result.levels) {
      lines.push(`LEVEL ${level} ${ids.join(" ")}`);
    }
    return success(...lines);
  }
  if (command === "REPORT") {
    requireArity(tokens, 4);
    if (!validName(tokens[1])) {
      return failure("BAD_ARG");
    }
    const minimum = parseUint(tokens[2], 0, MAX_SCORE);
    const limit = parseUint(tokens[3], 1, MAX_TOP);
    const selected = filterNotes(engine.registry, tokens[1], minimum);
    const lines = [`OK REPORT count=${selected.length}`, ...renderReport(selected, limit)];
    return success(...lines);
  }
  return failure("UNKNOWN");
}

function run(input) {
  const engine = createOps(createRegistry(), createJournal());
  const sourceLines = input.split(/\r?\n/);
  for (let index = 0; index < sourceLines.length; index += 1) {
    const line = sourceLines[index].trim();
    if (!line) {
      continue;
    }
    const upper = line.toUpperCase();
    if (upper === "EXIT" || upper === "QUIT") {
      break;
    }
    let result;
    try {
      result = handle(engine, tokenize(line));
    } catch (error) {
      result = failure(error instanceof LexError ? error.code : "BAD_ARG");
    }
    if (result.code) {
      console.log(`ERR ${result.code}`);
    } else {
      for (const outputLine of result.lines) {
        console.log(outputLine);
      }
    }
  }
}

run(fs.readFileSync(0, "utf8"));
