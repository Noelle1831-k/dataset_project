"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterPlayers, buildLeaderboard } = require("./search");
const { summarize, formatPlayer, formatRank, formatSummary } = require("./metrics");
const { ParseError, tokenize } = require("./lexer");

function dispatch(command, args, registry, operations) {
  if (command === "REGISTER") {
    return operations.register(args);
  }
  if (command === "UPDATE") {
    return operations.update(args);
  }
  if (command === "RECORD") {
    return operations.record(args);
  }
  if (command === "REMOVE") {
    return operations.remove(args);
  }
  if (command === "ROLLBACK") {
    return operations.rollback(args);
  }
  if (command === "FILTER") {
    const { shown, matched } = filterPlayers(registry.allPlayers(), args);
    const lines = [`OK FILTER matched=${matched.length} shown=${shown.length}`];
    for (const player of shown) {
      lines.push(formatPlayer(player));
    }
    lines.push(formatSummary(summarize(matched)));
    return { ok: true, stop: false, lines };
  }
  if (command === "LEADERBOARD") {
    const { shown, pool, metric } = buildLeaderboard(registry.allPlayers(), args);
    const lines = [`OK LEADERBOARD metric=${metric} count=${shown.length}`];
    let rank = 1;
    for (const player of shown) {
      lines.push(formatRank(rank, player, metric));
      rank += 1;
    }
    lines.push(formatSummary(summarize(pool)));
    return { ok: true, stop: false, lines };
  }
  throw new ParseError("UNKNOWN_CMD");
}

function processInput(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const output = [];
  const rows = text.split(/\r?\n/);
  for (let index = 0; index < rows.length; index += 1) {
    const line = rows[index].trim();
    if (line === "") {
      continue;
    }
    try {
      const parsed = tokenize(line);
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        break;
      }
      const result = dispatch(parsed.command, parsed.args, registry, operations);
      for (const rendered of result.lines) {
        output.push(rendered);
      }
    } catch (error) {
      if (error instanceof ParseError) {
        output.push(`ERR ${error.code}`);
      } else {
        throw error;
      }
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = processInput(text);
  if (output.length > 0) {
    console.log(output.join("\n"));
  }
}

if (require.main === module) {
  main();
}

module.exports = { processInput, dispatch };
