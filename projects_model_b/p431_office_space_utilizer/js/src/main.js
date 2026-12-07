"use strict";

const fs = require("fs");
const { DomainError, renderWorkspace, utilizationBps } = require("./domain");
const { LexError, tokenize, validIdentifier, parseInteger, parseKeyValues, ensureArity } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterWorkspaces, leaderboard, validateCriteria } = require("./search");
const { evaluateMetrics } = require("./metrics");

function parseFilter(fields) {
  if (fields.zone !== undefined && !validIdentifier(fields.zone)) {
    throw new LexError("BAD_ID");
  }
  return validateCriteria(fields);
}

function handle(line, registry, engine) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    ensureArity(args, 0, 0);
    return { ok: true, lines: [], stop: true };
  }
  if (command === "REGISTER") {
    ensureArity(args, 4, 4);
    const workspace = engine.register(args[0], args[1], args[2], args[3]);
    return { ok: true, lines: ["OK REGISTER " + renderWorkspace(workspace)], stop: false };
  }
  if (command === "UPDATE") {
    ensureArity(args, 2, 5);
    if (!validIdentifier(args[0])) throw new LexError("BAD_ID");
    const fields = parseKeyValues(args.slice(1));
    const workspace = engine.update(args[0], fields);
    return { ok: true, lines: ["OK UPDATE " + renderWorkspace(workspace)], stop: false };
  }
  if (command === "REMOVE") {
    ensureArity(args, 1, 1);
    if (!validIdentifier(args[0])) throw new LexError("BAD_ID");
    const old = engine.remove(args[0]);
    return {
      ok: true,
      lines: [`OK REMOVE id=${old.wid} seats=${old.seats} occupied=${old.occupied}`],
      stop: false
    };
  }
  if (command === "ROLLBACK") {
    ensureArity(args, 0, 1);
    const steps = args.length === 0 ? 1 : parseInteger(args[0], 1, 1000);
    const done = engine.rollback(steps);
    return {
      ok: true,
      lines: [`OK ROLLBACK steps=${done} remaining=${engine.journal.remaining()}`],
      stop: false
    };
  }
  if (command === "FILTER") {
    ensureArity(args, 0, 5);
    const criteria = parseFilter(parseKeyValues(args));
    const selected = filterWorkspaces(registry.ordered(), criteria);
    return {
      ok: true,
      lines: [`OK FILTER count=${selected.length}`, ...selected.map(renderWorkspace)],
      stop: false
    };
  }
  if (command === "REPORT") {
    ensureArity(args, 0, 0);
    if (registry.size() === 0) throw new DomainError("EMPTY");
    const metrics = evaluateMetrics(registry.ordered());
    return { ok: true, lines: [metrics.renderReport(registry.totals())], stop: false };
  }
  if (command === "LEADERBOARD") {
    ensureArity(args, 0, 1);
    const limit = args.length === 0 ? 3 : parseInteger(args[0], 1, 100);
    if (registry.size() === 0) throw new DomainError("EMPTY");
    const top = leaderboard(registry.ordered(), limit);
    const lines = [`OK LEADERBOARD count=${top.length}`];
    top.forEach((workspace, index) => {
      lines.push(`RANK rank=${index + 1} id=${workspace.wid} utilization_bps=${utilizationBps(workspace)}`);
    });
    return { ok: true, lines, stop: false };
  }
  throw new LexError("UNKNOWN_COMMAND");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  engine.journal = journal;
  const source = fs.readFileSync(0, "utf8");
  const rows = source.split(/\r?\n/);
  for (const row of rows) {
    try {
      const result = handle(row, registry, engine);
      if (result.lines.length > 0) {
        process.stdout.write(result.lines.join("\n") + "\n");
      }
      if (result.stop) break;
    } catch (error) {
      const code = error && typeof error.code === "string" ? error.code : "SYNTAX";
      process.stdout.write(`ERR ${code}\n`);
    }
  }
}

main();
