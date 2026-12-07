"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const journal = require("./journal");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

function handleRollback(tokens, reg, jrn) {
  let n = 1;
  if (tokens.length > 1) {
    return { ok: false, lines: ["ERR BAD_ARG"] };
  }
  if (tokens.length === 1 && !tokens[0].includes("=")) {
    const value = lexer.decodeInt(tokens[0]);
    if (value === null) {
      return { ok: false, lines: ["ERR BAD_INT"] };
    }
    n = value;
  } else if (tokens.length === 1) {
    const parsed = lexer.parsePairs(tokens);
    if (parsed.error) {
      return { ok: false, lines: ["ERR " + parsed.error] };
    }
    const bad = lexer.rejectUnknownKeys(parsed.pairs, ["n"]);
    if (bad) {
      return { ok: false, lines: ["ERR " + bad] };
    }
    if (!("n" in parsed.pairs)) {
      return { ok: false, lines: ["ERR MISSING_FIELD"] };
    }
    const value = lexer.decodeInt(parsed.pairs.n);
    if (value === null) {
      return { ok: false, lines: ["ERR BAD_INT"] };
    }
    n = value;
  }
  if (n < 1 || n > 99) {
    return { ok: false, lines: ["ERR RANGE"] };
  }
  const err = jrn.rollback(reg, n);
  if (err) {
    return { ok: false, lines: ["ERR " + err] };
  }
  return { ok: true, lines: ["OK ROLLED_BACK n=" + n + " journal=" + jrn.size()] };
}

function handleReport(pairs, reg) {
  const bad = lexer.rejectUnknownKeys(pairs, ["scope", "match"]);
  if (bad) {
    return { ok: false, lines: ["ERR " + bad] };
  }
  const scope = (pairs.scope || "all").toLowerCase();
  if (scope === "all") {
    return metrics.reportAll(reg);
  }
  if (scope !== "match") {
    return { ok: false, lines: ["ERR BAD_ARG"] };
  }
  if (!("match" in pairs)) {
    return { ok: false, lines: ["ERR MISSING_FIELD"] };
  }
  if (!lexer.validId(pairs.match)) {
    return { ok: false, lines: ["ERR BAD_ARG"] };
  }
  const match = reg.get(lexer.normalizeId(pairs.match));
  if (match === undefined) {
    return { ok: false, lines: ["ERR NOT_FOUND"] };
  }
  return metrics.reportMatch(reg, match);
}

const ROUTES = {
  REGISTER: ops.register,
  RECORD: ops.record,
  UPDATE: ops.update,
  REMOVE: ops.remove,
  FILTER: search.runFilter,
};

function execute(tokens, reg, jrn) {
  const command = lexer.commandOf(tokens);
  if (command === "EXIT" || command === "QUIT") {
    return { stop: true, lines: ["BYE"] };
  }
  if (command === "ROLLBACK") {
    const result = handleRollback(tokens.slice(1), reg, jrn);
    return { stop: false, lines: result.lines };
  }
  const handler = ROUTES[command];
  if (handler === undefined && command !== "REPORT") {
    return { stop: false, lines: ["ERR UNKNOWN_COMMAND"] };
  }
  const parsed = lexer.parsePairs(tokens.slice(1));
  if (parsed.error) {
    return { stop: false, lines: ["ERR " + parsed.error] };
  }
  if (command === "REPORT") {
    const result = handleReport(parsed.pairs, reg);
    return { stop: false, lines: result.lines };
  }
  const result = handler(reg, jrn, parsed.pairs);
  return { stop: false, lines: result.lines };
}

function run(text) {
  const reg = registry.createRegistry();
  const jrn = journal.createJournal();
  const output = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const scanned = lexer.tokenize(raw);
    if (scanned.error) {
      output.push("ERR " + scanned.error);
      continue;
    }
    if (scanned.tokens.length === 0) {
      continue;
    }
    const result = execute(scanned.tokens, reg, jrn);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { execute, run, handleReport, handleRollback, ROUTES };
