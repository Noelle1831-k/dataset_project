"use strict";

// Command router and stdin-to-stdout loop for Jigsaw Mania.
const fs = require("fs");
const {
  ProtocolError,
  UPDATE_KEYS,
  fail,
  tokenize,
  decodeId,
  decodeUint,
  decodeKeyValues,
  decodeFilters,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterBoards, leaderboard } = require("./search");
const { renderFilter, renderLeaderboard } = require("./metrics");

const TOP_KEYS = new Set(["top"]);

function decodeUpdates(tokens) {
  const raw = decodeKeyValues(tokens, UPDATE_KEYS);
  const fields = {};
  for (const key of Object.keys(raw)) {
    fields[key] = decodeUint(raw[key]);
  }
  return fields;
}

function handle(verb, args, operations, registry) {
  switch (verb) {
    case "REGISTER": {
      if (args.length !== 3) fail("SYNTAX");
      return operations.register(
        decodeId(args[0]),
        decodeUint(args[1], 1, 5),
        decodeUint(args[2], 4, 1000)
      );
    }
    case "UPDATE": {
      if (args.length < 2) fail("SYNTAX");
      return operations.update(decodeId(args[0]), decodeUpdates(args.slice(1)));
    }
    case "REMOVE": {
      if (args.length !== 1) fail("SYNTAX");
      return operations.remove(decodeId(args[0]));
    }
    case "ROLLBACK": {
      if (args.length !== 1) fail("SYNTAX");
      return operations.rollback(decodeUint(args[0], 1, 1000000));
    }
    case "FILTER": {
      return renderFilter(filterBoards(registry, decodeFilters(args)));
    }
    case "LEADERBOARD": {
      if (args.length > 1) fail("SYNTAX");
      let limit = 10;
      if (args.length === 1) {
        const raw = decodeKeyValues(args, TOP_KEYS);
        limit = decodeUint(raw.top, 1, 100);
      }
      return renderLeaderboard(leaderboard(registry, limit));
    }
    default:
      return fail("UNKNOWN");
  }
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const rawLine of input.split(/\r\n|\r|\n/)) {
    if (rawLine.trim() === "") continue;
    try {
      const { verb, args } = tokenize(rawLine);
      if (verb === "EXIT" || verb === "QUIT") {
        if (args.length > 0) fail("SYNTAX");
        break;
      }
      output.push(...handle(verb, args, operations, registry));
    } catch (error) {
      if (error instanceof ProtocolError) {
        output.push(`ERR ${error.code}`);
      } else {
        throw error;
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { decodeUpdates, handle, run };
