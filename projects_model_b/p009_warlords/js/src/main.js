"use strict";
// Warlords module-closure CLI and stdin/stdout loop.
const fs = require("fs");
const { createJournal } = require("./journal");
const {
  inRange, parseInteger, parseTerrain, tokenize,
} = require("./lexer");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterEntries, leaderboardEntries } = require("./search");
const { renderFilter, renderLeaderboard } = require("./metrics");

function createCLI() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);

  function wrap(result) {
    if (!result.ok) {
      return { ok: false, lines: [`ERR ${result.code}`], stop: false };
    }
    return { ok: true, lines: result.lines, stop: false };
  }

  function resolveFilter(args) {
    if (args.length !== 2) {
      return { ok: false, lines: ["ERR ARGS"], stop: false };
    }
    const terrain = parseTerrain(args[0]);
    if (terrain === null) {
      return { ok: false, lines: ["ERR TERRAIN"], stop: false };
    }
    const minimum = parseInteger(args[1]);
    if (minimum === null) {
      return { ok: false, lines: ["ERR ARGS"], stop: false };
    }
    if (!inRange(minimum, 0, 100000000)) {
      return { ok: false, lines: ["ERR RANGE"], stop: false };
    }
    return {
      ok: true,
      lines: renderFilter(filterEntries(registry, terrain, minimum)),
      stop: false,
    };
  }

  function resolveLeaderboard(args) {
    if (args.length !== 1) {
      return { ok: false, lines: ["ERR ARGS"], stop: false };
    }
    const limit = parseInteger(args[0]);
    if (limit === null) {
      return { ok: false, lines: ["ERR ARGS"], stop: false };
    }
    if (!inRange(limit, 1, 10)) {
      return { ok: false, lines: ["ERR RANGE"], stop: false };
    }
    return {
      ok: true,
      lines: renderLeaderboard(registry, leaderboardEntries(registry, limit)),
      stop: false,
    };
  }

  function handle(tokens) {
    const command = tokens[0];
    const args = tokens.slice(1);
    if (command === "REGISTER") return wrap(operations.register(args));
    if (command === "RECRUIT") return wrap(operations.recruit(args));
    if (command === "UPGRADE") return wrap(operations.upgrade(args));
    if (command === "MARCH") return wrap(operations.march(args));
    if (command === "ROLLBACK") return wrap(operations.rollback(args));
    if (command === "FILTER") return resolveFilter(args);
    if (command === "LEADERBOARD") return resolveLeaderboard(args);
    return { ok: false, lines: ["ERR UNKNOWN"], stop: false };
  }

  function run(input) {
    const output = [];
    const sourceLines = input.split(/\r?\n/);
    for (const source of sourceLines) {
      const tokens = tokenize(source);
      if (tokens.length === 0) {
        continue;
      }
      if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
        break;
      }
      const result = handle(tokens);
      for (const line of result.lines) {
        output.push(line);
      }
      if (result.stop) {
        break;
      }
    }
    return output;
  }

  return { handle, run };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = createCLI().run(input);
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
}

if (require.main === module) {
  main();
}

module.exports = { createCLI, main };
