"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function err(code, field) {
  return field === undefined ? `ERR ${code}` : `ERR ${code} ${field}`;
}

function handleMutation(engine, tokens) {
  const command = tokens[0];
  if (command === "BUDGET") {
    if (tokens.length !== 3) {
      return err("SYNTAX");
    }
    if (!lexer.validPeriod(tokens[1])) {
      return err("RANGE", "period");
    }
    const limit = lexer.parseInteger(tokens[2]);
    if (limit === undefined) {
      return err("TYPE", "limit");
    }
    if (!lexer.inRange(limit, 0, lexer.MAX_CENTS)) {
      return err("RANGE", "limit");
    }
    return engine.setBudget(tokens[1], limit);
  }
  if (command === "ADD") {
    if (tokens.length !== 7) {
      return err("SYNTAX");
    }
    const ident = lexer.parseInteger(tokens[1]);
    if (ident === undefined) {
      return err("TYPE", "id");
    }
    if (!lexer.inRange(ident, 1, lexer.MAX_ID)) {
      return err("RANGE", "id");
    }
    if (!lexer.validPeriod(tokens[2])) {
      return err("RANGE", "period");
    }
    const category = lexer.normalizeCategory(tokens[3]);
    if (category === undefined) {
      return err("RANGE", "category");
    }
    const amount = lexer.parseInteger(tokens[4]);
    if (amount === undefined) {
      return err("TYPE", "amount");
    }
    if (!lexer.inRange(amount, 0, lexer.MAX_CENTS)) {
      return err("RANGE", "amount");
    }
    const day = lexer.parseInteger(tokens[5]);
    if (day === undefined) {
      return err("TYPE", "day");
    }
    if (!lexer.inRange(day, 1, 31)) {
      return err("RANGE", "day");
    }
    const essential = lexer.parseInteger(tokens[6]);
    if (essential === undefined) {
      return err("TYPE", "essential");
    }
    if (essential !== 0 && essential !== 1) {
      return err("RANGE", "essential");
    }
    return engine.add(domain.makeExpense(ident, tokens[2], category, amount, day, essential));
  }
  if (command === "UPDATE") {
    if (tokens.length !== 6) {
      return err("SYNTAX");
    }
    const ident = lexer.parseInteger(tokens[1]);
    if (ident === undefined) {
      return err("TYPE", "id");
    }
    if (!lexer.inRange(ident, 1, lexer.MAX_ID)) {
      return err("RANGE", "id");
    }
    const amount = lexer.parseInteger(tokens[2]);
    if (amount === undefined) {
      return err("TYPE", "amount");
    }
    if (!lexer.inRange(amount, 0, lexer.MAX_CENTS)) {
      return err("RANGE", "amount");
    }
    const day = lexer.parseInteger(tokens[3]);
    if (day === undefined) {
      return err("TYPE", "day");
    }
    if (!lexer.inRange(day, 1, 31)) {
      return err("RANGE", "day");
    }
    const category = lexer.normalizeCategory(tokens[4]);
    if (category === undefined) {
      return err("RANGE", "category");
    }
    const essential = lexer.parseInteger(tokens[5]);
    if (essential === undefined) {
      return err("TYPE", "essential");
    }
    if (essential !== 0 && essential !== 1) {
      return err("RANGE", "essential");
    }
    return engine.update(ident, amount, day, category, essential);
  }
  if (command === "REMOVE") {
    if (tokens.length !== 2) {
      return err("SYNTAX");
    }
    const ident = lexer.parseInteger(tokens[1]);
    if (ident === undefined) {
      return err("TYPE", "id");
    }
    if (!lexer.inRange(ident, 1, lexer.MAX_ID)) {
      return err("RANGE", "id");
    }
    return engine.remove(ident);
  }
  return err("SYNTAX");
}

function handleFilter(repo, tokens) {
  if (tokens.length < 2) {
    return [err("SYNTAX")];
  }
  if (!lexer.validPeriod(tokens[1])) {
    return [err("RANGE", "period")];
  }
  const parsed = lexer.parseFilterOptions(tokens.slice(2));
  if (parsed.options === null) {
    const code = parsed.bad === "SYNTAX" ? "SYNTAX" : "ARG";
    const field = parsed.bad === "SYNTAX" ? undefined : parsed.bad;
    return [err(code, field)];
  }
  const low = parsed.options.min;
  const high = parsed.options.max;
  if (low !== undefined && !lexer.inRange(low, 0, lexer.MAX_CENTS)) {
    return [err("RANGE", "min")];
  }
  if (high !== undefined && !lexer.inRange(high, 0, lexer.MAX_CENTS)) {
    return [err("RANGE", "max")];
  }
  if (low !== undefined && high !== undefined && low > high) {
    return [err("RANGE", "range")];
  }
  const cap = parsed.options.limit;
  if (cap !== undefined && !lexer.inRange(cap, 1, lexer.MAX_FILTER_LIMIT)) {
    return [err("RANGE", "limit")];
  }
  return search.applyFilter(repo, tokens[1], parsed.options);
}

function route(tokens, engine, repo, log) {
  const command = tokens[0];
  if (["BUDGET", "ADD", "UPDATE", "REMOVE"].includes(command)) {
    return { lines: [handleMutation(engine, tokens)], stop: false };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(repo, tokens), stop: false };
  }
  if (command === "REPORT") {
    if (tokens.length !== 2) {
      return { lines: [err("SYNTAX")], stop: false };
    }
    if (!lexer.validPeriod(tokens[1])) {
      return { lines: [err("RANGE", "period")], stop: false };
    }
    return { lines: metrics.evaluateMetrics(repo, tokens[1]), stop: false };
  }
  if (command === "ROLLBACK") {
    if (tokens.length !== 2) {
      return { lines: [err("SYNTAX")], stop: false };
    }
    const steps = lexer.parseInteger(tokens[1]);
    if (steps === undefined) {
      return { lines: [err("TYPE", "steps")], stop: false };
    }
    if (!lexer.inRange(steps, 1, lexer.MAX_STEPS)) {
      return { lines: [err("RANGE", "steps")], stop: false };
    }
    return { lines: log.rollback(repo, steps).lines, stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  return { lines: [err("SYNTAX")], stop: false };
}

function run(text) {
  const repo = registry.createRegistry();
  const log = journal.createJournal();
  const engine = ops.createOps(repo, log);
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = route(tokens, engine, repo, log);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  return output.length === 0 ? "" : `${output.join("\n")}\n`;
}

if (require.main === module) {
  process.stdout.write(run(fs.readFileSync(0, "utf8")));
}

module.exports = { run, route, handleMutation, handleFilter, err };
