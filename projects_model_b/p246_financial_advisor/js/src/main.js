"use strict";

const fs = require("fs");
const { MAX_BUDGET, MAX_ID, PRODUCTS, RISK_TIERS, scoreOf } = require("./domain");
const { createJournal } = require("./journal");
const lex = require("./lexer");
const { renderClientLine, renderReport, renderStats, scoreStats } = require("./metrics");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterClients, topClients } = require("./search");

const ALLOWED = {
  REGISTER: ["client", "name", "budget", "risk"],
  ADVISE: ["client", "product", "amount"],
  REPORT: ["client"],
  FILTER: ["risk", "min_budget", "max_budget", "product", "sort", "limit"],
  LEADERBOARD: ["k"],
  ROLLBACK: ["steps"],
  EXIT: [],
  QUIT: [],
};

function createApp() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  return { registry, journal, engine };
}

function handleFilter(app, fields) {
  const criteria = { sort: "id" };
  if (typeof fields.risk !== "undefined") {
    if (!Object.prototype.hasOwnProperty.call(RISK_TIERS, fields.risk)) {
      throw new lex.LexError("ARG");
    }
    criteria.risk = fields.risk;
  }
  if (typeof fields.product !== "undefined") {
    if (!Object.prototype.hasOwnProperty.call(PRODUCTS, fields.product)) {
      throw new lex.LexError("PRODUCT");
    }
    criteria.product = fields.product;
  }
  if (typeof fields.min_budget !== "undefined") {
    criteria.minBudget = lex.parseInteger(fields.min_budget, 0, MAX_BUDGET);
  }
  if (typeof fields.max_budget !== "undefined") {
    criteria.maxBudget = lex.parseInteger(fields.max_budget, 0, MAX_BUDGET);
  }
  if (typeof criteria.minBudget !== "undefined" && typeof criteria.maxBudget !== "undefined"
      && criteria.minBudget > criteria.maxBudget) {
    throw new lex.LexError("ARG");
  }
  if (typeof fields.sort !== "undefined") {
    if (!["id", "budget", "score"].includes(fields.sort)) {
      throw new lex.LexError("ARG");
    }
    criteria.sort = fields.sort;
  }
  if (typeof fields.limit !== "undefined") {
    criteria.limit = lex.parseInteger(fields.limit, 1, 1000);
  }
  const rows = filterClients(app.registry, criteria);
  const lines = rows.length === 0 ? ["EMPTY"] : [];
  rows.forEach((client) => lines.push(renderClientLine(client)));
  lines.push(`COUNT ${rows.length}`);
  return lines;
}

function handleLeaderboard(app, fields) {
  const k = typeof fields.k === "undefined" ? 10 : lex.parseInteger(fields.k, 1, 1000);
  const rows = topClients(app.registry, k);
  const lines = rows.length === 0 ? ["EMPTY"] : [];
  rows.forEach((client, index) => {
    lines.push(`RANK ${index + 1} ${client.cid} ${scoreOf(client)}`);
  });
  lines.push(renderStats(scoreStats(app.registry.ordered())));
  lines.push(`COUNT ${rows.length}`);
  return lines;
}

function handleCommand(app, command, fields) {
  if (command === "EXIT" || command === "QUIT") {
    return { lines: ["BYE"], stop: true };
  }
  if (command === "REGISTER") {
    lex.requireFields(fields, ["client", "name", "budget", "risk"]);
    const result = app.engine.register(fields);
    return { lines: result.code ? [`ERR ${result.code}`] : result.lines, stop: false };
  }
  if (command === "ADVISE") {
    lex.requireFields(fields, ["client", "product", "amount"]);
    const result = app.engine.advise(fields);
    return { lines: result.code ? [`ERR ${result.code}`] : result.lines, stop: false };
  }
  if (command === "REPORT") {
    lex.requireFields(fields, ["client"]);
    const cid = lex.checkIdent(fields.client, MAX_ID, false);
    const client = app.registry.find(cid);
    return { lines: client === undefined ? ["ERR NOT_FOUND"] : renderReport(client), stop: false };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(app, fields), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: handleLeaderboard(app, fields), stop: false };
  }
  if (command === "ROLLBACK") {
    const steps = typeof fields.steps === "undefined"
      ? 1 : lex.parseInteger(fields.steps, 1, 1000);
    if (app.journal.isEmpty()) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    const reverted = app.journal.rollback(app.registry, steps);
    return {
      lines: [`OK ROLLBACK reverted=${reverted} remaining=${app.journal.size()}`],
      stop: false,
    };
  }
  throw new lex.LexError("SYNTAX");
}

function main() {
  const app = createApp();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  const rows = input.split(/\r?\n/);
  for (let index = 0; index < rows.length; index += 1) {
    const raw = rows[index];
    if (raw.trim().length === 0) {
      continue;
    }
    let result;
    try {
      const tokens = lex.tokenize(raw);
      const command = lex.commandName(tokens);
      if (!Object.prototype.hasOwnProperty.call(ALLOWED, command)) {
        throw new lex.LexError("SYNTAX");
      }
      const fields = lex.parseFields(tokens.slice(1), ALLOWED[command]);
      result = handleCommand(app, command, fields);
    } catch (error) {
      const code = error instanceof lex.LexError ? error.code : "SYNTAX";
      result = { lines: [`ERR ${code}`], stop: false };
    }
    result.lines.forEach((line) => output.push(line));
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}
