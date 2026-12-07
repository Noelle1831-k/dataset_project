"use strict";

const fs = require("fs");
const { MAX_ID, validateLang } = require("./domain");
const { createJournal } = require("./journal");
const { CliError, getInt, parseLine, rejectUnknown } = require("./lexer");
const { formatRank, formatSnippet, reportSummary } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterItems, leaderboard } = require("./search");

function createDispatcher(registry, engine) {
  return function dispatch(command, fields) {
    if (command === "REGISTER") return [engine.register(fields)];
    if (command === "UPDATE") return [engine.update(fields)];
    if (command === "REMOVE") return [engine.remove(fields)];
    if (command === "ROLLBACK") return [engine.rollback(fields)];
    if (command === "FILTER") {
      const result = filterItems(registry.list(), fields);
      return [`FILTER total=${result.total} shown=${result.rows.length}`]
        .concat(result.rows.map(formatSnippet));
    }
    if (command === "LEADERBOARD") {
      const result = leaderboard(registry.list(), fields);
      const lines = [`LEADERBOARD total=${result.total} shown=${result.rows.length}`];
      result.rows.forEach((row, index) => lines.push(formatRank(index + 1, row)));
      return lines;
    }
    if (command === "REPORT") {
      rejectUnknown(fields, ["id", "lang"]);
      if (fields.id !== undefined && fields.lang !== undefined) throw new CliError("BAD_ARG");
      if (fields.id !== undefined) {
        const ident = getInt(fields, "id", 1, MAX_ID);
        const snippet = registry.get(ident);
        if (snippet === undefined) throw new CliError("NOT_FOUND");
        return [formatSnippet(snippet)];
      }
      let pool = registry.list();
      let lang = null;
      if (fields.lang !== undefined) {
        lang = validateLang(fields.lang);
        pool = pool.filter((item) => item.lang === lang);
      }
      return [reportSummary(pool, lang)];
    }
    throw new CliError("BAD_CMD");
  };
}

function main() {
  const registry = createRegistry();
  const engine = createOperations(registry, createJournal());
  const dispatch = createDispatcher(registry, engine);
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) continue;
    try {
      const parsed = parseLine(line);
      const command = parsed.command.toUpperCase();
      if (command === "EXIT" || command === "QUIT") break;
      for (const rendered of dispatch(command, parsed.fields)) {
        process.stdout.write(`${rendered}\n`);
      }
    } catch (error) {
      if (!(error instanceof CliError)) throw error;
      process.stdout.write(`ERR ${error.code}\n`);
    }
  }
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { createDispatcher, main };
