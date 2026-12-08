"use strict";
/** Command router and deterministic stdin-to-stdout engine loop. */
const fs = require("fs");
const { QUALITIES } = require("./domain");
const { createJournal } = require("./journal");
const { InputError, expectArity, parseInteger, parseLoopId, parseQuality, tokenize } = require("./lexer");
const { renderReport } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterEvents, leaderboard } = require("./search");

function dispatch(tokens, registry, operations) {
  if (tokens.length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    expectArity(tokens, 1);
    return { ok: true, lines: [], stop: true };
  }
  if (command === "CREATE") {
    expectArity(tokens, 4);
    return { ok: true, lines: [operations.create(parseLoopId(tokens[1]),
      parseInteger(tokens[2], 20, 300), parseInteger(tokens[3], 0, 11))], stop: false };
  }
  if (command === "SET") {
    expectArity(tokens, 6);
    return { ok: true, lines: [operations.setChord(parseLoopId(tokens[1]),
      parseInteger(tokens[2], 0, 31), parseInteger(tokens[3], 0, 11),
      parseQuality(tokens[4], QUALITIES), parseInteger(tokens[5], 1, 16))], stop: false };
  }
  if (command === "REMOVE") {
    expectArity(tokens, 3);
    return { ok: true, lines: [operations.removeChord(parseLoopId(tokens[1]),
      parseInteger(tokens[2], 0, 31))], stop: false };
  }
  if (command === "ROLLBACK") {
    expectArity(tokens, 3);
    return { ok: true, lines: [operations.rollback(parseLoopId(tokens[1]),
      parseInteger(tokens[2], 1, 64))], stop: false };
  }
  if (command === "FILTER") {
    expectArity(tokens, 4);
    const quality = parseQuality(tokens[1], QUALITIES);
    const low = parseInteger(tokens[2], 0, 16);
    const high = parseInteger(tokens[3], 0, 16);
    if (low > high) {
      throw new InputError("ERR ARG");
    }
    return { ok: true, lines: filterEvents(registry, quality, low, high), stop: false };
  }
  if (command === "REPORT") {
    expectArity(tokens, 2);
    const loop = registry.get(parseLoopId(tokens[1]));
    if (loop === undefined) {
      throw new InputError("ERR NOT_FOUND");
    }
    if (Object.keys(loop.chords).length === 0) {
      throw new InputError("ERR EMPTY");
    }
    return { ok: true, lines: [renderReport(loop)], stop: false };
  }
  if (command === "LEADERBOARD") {
    expectArity(tokens, 2);
    return { ok: true, lines: leaderboard(registry, parseInteger(tokens[1], 1, 100)), stop: false };
  }
  throw new InputError("ERR SYNTAX");
}

function run() {
  const registry = createRegistry();
  const operations = createOperations(registry, createJournal());
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    try {
      const result = dispatch(tokens, registry, operations);
      for (const line of result.lines) {
        console.log(line);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (error instanceof InputError) {
        console.log(error.code);
      } else {
        console.log("ERR SYNTAX");
      }
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { dispatch, run };
