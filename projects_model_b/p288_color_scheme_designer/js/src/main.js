"use strict";

const fs = require("fs");
const { renderColor } = require("./domain");
const { checkArity, classify, decodeInt, decodeRole, splitTokens } = require("./lexer");
const { createJournal } = require("./journal");
const { renderReport } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPalette, leaderboard } = require("./search");

function queryFilter(engine, args) {
  const roleToken = args[0].toUpperCase();
  const role = roleToken === "ALL" ? "ALL" : decodeRole(args[0]);
  if (role === undefined) {
    return { lines: ["ERR BAD_ROLE"], stop: false };
  }
  const low = decodeInt(args[1], 0, 10000);
  const high = decodeInt(args[2], 0, 10000);
  if (low === undefined || high === undefined || low > high) {
    return { lines: ["ERR BAD_ARG"], stop: false };
  }
  const rows = filterPalette(engine.registry.values(), role, low, high);
  return { lines: rows.length ? rows.map(renderColor) : ["NONE"], stop: false };
}

function queryLeaderboard(engine, args) {
  const limit = decodeInt(args[0], 1, 1000000);
  if (limit === undefined) {
    return { lines: ["ERR BAD_ARG"], stop: false };
  }
  const ranked = leaderboard(engine.registry.values(), limit);
  if (ranked.length === 0) {
    return { lines: ["NONE"], stop: false };
  }
  return {
    lines: ranked.map((color, index) =>
      `RANK rank=${index + 1} id=${color.ident} score=${color.score}`),
    stop: false,
  };
}

function route(line, engine) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const { command, args } = classify(tokens);
  if (command === "EXIT" || command === "QUIT") {
    return args.length === 0
      ? { lines: [], stop: true }
      : { lines: ["ERR ARITY"], stop: false };
  }
  const handlers = {
    DEFINE: engine.ops.define,
    UPDATE: engine.ops.update,
    REMOVE: engine.ops.remove,
    ROLLBACK: engine.ops.rollback,
    FILTER: (rest) => queryFilter(engine, rest).lines,
    LEADERBOARD: (rest) => queryLeaderboard(engine, rest).lines,
    REPORT: () => renderReport(engine.registry.values()),
  };
  if (!Object.prototype.hasOwnProperty.call(handlers, command)) {
    return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  }
  if (!checkArity(command, args.length)) {
    return { lines: ["ERR ARITY"], stop: false };
  }
  return { lines: handlers[command](args), stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOperations(registry, journal);
  const engine = { registry, journal, ops };
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    const result = route(line, engine);
    for (const output of result.lines) {
      console.log(output);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { route, run };
