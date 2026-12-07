"use strict";

const fs = require("fs");
const {
  InputError, decodeId, ensureKnown, parseArgs, requireArg, tokenize,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { parseFilter, parseLeaderboard, filterRecords, rankRecords } = require("./search");
const { evaluateMetrics, formatSummary, formatThreat } = require("./metrics");
const { riskScore } = require("./domain");

function route(command, tokens, operations, registry) {
  if (command === "REGISTER") return [operations.register(tokens)];
  if (command === "UPDATE") return [operations.update(tokens)];
  if (command === "REMOVE") return [operations.remove(tokens)];
  if (command === "ROLLBACK") return [operations.rollback(tokens)];
  if (command === "FILTER") {
    const chosen = filterRecords(registry.values(), parseFilter(tokens));
    return [`FILTER count=${chosen.length}`, ...chosen.map(formatThreat)];
  }
  if (command === "LEADERBOARD") {
    const chosen = rankRecords(registry.values(), parseLeaderboard(tokens));
    const lines = [`LEADERBOARD count=${chosen.length}`];
    chosen.forEach((record, index) => {
      lines.push(`RANK ${index + 1} id=${record.id} risk=${riskScore(record)} ` +
        `severity=${record.severity} confidence=${record.confidence}`);
    });
    return lines;
  }
  if (command === "REPORT") {
    const args = parseArgs(tokens);
    ensureKnown(args, new Set(["id"]));
    const keys = Object.keys(args);
    if (keys.length === 0) {
      return [formatSummary(evaluateMetrics(registry.values()))];
    }
    if (keys.length !== 1 || keys[0] !== "id") {
      throw new InputError("BAD_ARG");
    }
    const record = registry.get(decodeId(requireArg(args, "id")));
    if (record === undefined) {
      throw new InputError("NOT_FOUND");
    }
    return [formatThreat(record)];
  }
  throw new InputError("SYNTAX");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const registry = createRegistry();
  const operations = createOperationEngine(registry, createJournal());
  for (const rawLine of input.split("\n")) {
    const line = rawLine.trim();
    if (line.length === 0) continue;
    const parts = tokenize(line);
    const command = parts[0];
    if (command === "EXIT" || command === "QUIT") break;
    try {
      const lines = route(command, parts.slice(1), operations, registry);
      for (const lineOut of lines) process.stdout.write(`${lineOut}\n`);
    } catch (error) {
      const code = error instanceof InputError ? error.code : "SYNTAX";
      process.stdout.write(`ERR ${code}\n`);
    }
  }
}

main();
