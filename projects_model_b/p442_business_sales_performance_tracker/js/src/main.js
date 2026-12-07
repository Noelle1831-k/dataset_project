"use strict";
const fs = require("fs");
const { OPEN, ANY } = require("./domain");
const lex = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const ops = require("./ops");
const { filterSales, leaderboardRows } = require("./search");
const { reportLine, boardLine } = require("./metrics");

const MAX_ID = 16, MAX_REP = 12, MAX_REGION = 8, MAX_AMOUNT = 1000000000, MAX_TARGET = 1000000000;

function renderRecords(rows) {
  if (rows.length === 0) return "NONE count=0";
  return rows.map((sale) => "REC id=" + sale.id + " rep=" + sale.rep + " region=" + sale.region +
    " status=" + sale.status + " amount=" + sale.amount).join("\n");
}

function handle(tokens, registry, journal) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "REGISTER") {
    if (args.length !== 4) return "ERR SYNTAX";
    const ident = lex.parseIdent(args[0], MAX_ID);
    const rep = lex.parseIdent(args[1], MAX_REP);
    const region = lex.parseIdent(args[2], MAX_REGION);
    const amount = lex.parseInteger(args[3], 0, MAX_AMOUNT);
    if (ident === null || rep === null || region === null || amount === null) return "ERR ARG";
    return ops.applyRegister(registry, journal, ident, rep, region, amount, MAX_AMOUNT);
  }
  if (command === "UPDATE" || command === "CLOSE" || command === "REMOVE" || command === "REPORT") {
    const expected = command === "UPDATE" ? 2 : 1;
    if (args.length !== expected) return "ERR SYNTAX";
    const ident = lex.parseIdent(args[0], command === "REPORT" ? MAX_REP : MAX_ID);
    if (ident === null) return "ERR ARG";
    if (command === "REPORT") return reportLine(registry, ident);
    if (command === "CLOSE") return ops.applyClose(registry, journal, ident);
    if (command === "REMOVE") return ops.applyRemove(registry, journal, ident);
    const amount = lex.parseInteger(args[1], 0, MAX_AMOUNT);
    if (amount === null) return "ERR ARG";
    return ops.applyUpdate(registry, journal, ident, amount, MAX_AMOUNT);
  }
  if (command === "GOAL") {
    if (args.length !== 2) return "ERR SYNTAX";
    const rep = lex.parseIdent(args[0], MAX_REP);
    const target = lex.parseInteger(args[1], 1, MAX_TARGET);
    if (rep === null || target === null) return "ERR ARG";
    return ops.applyGoal(registry, journal, rep, target, 1, MAX_TARGET);
  }
  if (command === "FILTER") {
    const options = lex.parseOptions(args, ["region", "status", "min", "max"]);
    if (options === null) return "ERR ARG";
    const region = options.region === undefined ? ANY : lex.parseIdent(options.region, MAX_REGION);
    const status = options.status === undefined ? ANY : lex.parseStatus(options.status);
    const low = lex.parseInteger(options.min === undefined ? "0" : options.min, 0, MAX_AMOUNT);
    const high = lex.parseInteger(options.max === undefined ? String(MAX_AMOUNT) : options.max, 0, MAX_AMOUNT);
    if (region === null || status === null || low === null || high === null) return "ERR ARG";
    if (low > high) return "ERR RANGE";
    return renderRecords(filterSales(registry, region, status, low, high));
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) return "ERR SYNTAX";
    const limit = lex.parseInteger(args[0], 1, 100);
    if (limit === null) return "ERR ARG";
    const rows = leaderboardRows(registry, limit);
    if (rows.length === 0) return "NONE count=0";
    return rows.map((row, index) => boardLine(registry, index + 1, row)).join("\n");
  }
  if (command === "ROLLBACK") {
    if (args.length !== 1) return "ERR SYNTAX";
    const steps = lex.parseInteger(args[0], 1, 1000);
    if (steps === null) return "ERR ARG";
    if (!journal.canRollback(steps)) return "ERR RANGE";
    const remaining = journal.rollback(registry, steps);
    if (remaining === null) return "ERR RANGE";
    return "OK ROLLBACK n=" + steps + " remaining=" + remaining;
  }
  return "ERR CMD";
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const raw of lines) {
    const tokens = lex.tokenize(raw);
    if (tokens === null) {
      console.log("ERR SYNTAX");
      continue;
    }
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length === 1) break;
      console.log("ERR SYNTAX");
      continue;
    }
    console.log(handle(tokens, registry, journal));
  }
}

if (require.main === module) run();
module.exports = { handle, run };
