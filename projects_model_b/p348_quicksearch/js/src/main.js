"use strict";

const fs = require("fs");
const { splitLine, decodePairs } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { parseSearch, searchBooks, parseFilter, filterBooks } = require("./search");
const { evaluateMetrics, renderBook, renderStats, renderHeader } = require("./metrics");

function dispatch(engine, command, args) {
  if (command === "EXIT" || command === "QUIT") {
    if (args.length > 0) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: ["BYE"], stop: true };
  }
  if (!["REGISTER", "UPDATE", "REMOVE", "SEARCH", "FILTER", "ROLLBACK"]
      .includes(command)) {
    return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  }
  const decoded = decodePairs(args);
  if (!decoded.ok) {
    return { lines: [`ERR ${decoded.error}`], stop: false };
  }
  const pairs = decoded.pairs;
  let result = null;
  if (command === "REGISTER") {
    result = engine.register(pairs);
  } else if (command === "UPDATE") {
    result = engine.update(pairs);
  } else if (command === "REMOVE") {
    result = engine.remove(pairs);
  } else if (command === "ROLLBACK") {
    result = engine.rollback(pairs);
  } else if (command === "SEARCH") {
    const parsed = parseSearch(pairs);
    if (!parsed.ok) {
      result = parsed;
    } else {
      const hits = searchBooks(engine.registry.allBooks(), parsed.query,
                               parsed.limit);
      const report = evaluateMetrics(hits.map((hit) => hit.book));
      const lines = [renderHeader("SEARCH", hits.length)];
      for (const hit of hits) {
        lines.push(renderBook(hit.book, hit.score));
      }
      lines.push(renderStats(report));
      result = { ok: true, lines };
    }
  } else {
    const parsed = parseFilter(pairs);
    if (!parsed.ok) {
      result = parsed;
    } else {
      const selected = filterBooks(engine.registry.allBooks(), parsed.criteria);
      const report = evaluateMetrics(selected);
      const lines = [renderHeader("FILTER", selected.length)];
      for (const book of selected) {
        lines.push(renderBook(book, 0));
      }
      lines.push(renderStats(report));
      result = { ok: true, lines };
    }
  }
  if (!result.ok) {
    return { lines: [`ERR ${result.error}`], stop: false };
  }
  return { lines: result.lines, stop: false };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8").split("\n");
  const output = [];
  for (let index = 0; index < input.length; index += 1) {
    const parsed = splitLine(input[index]);
    if (parsed.command === null) {
      continue;
    }
    const handled = dispatch(engine, parsed.command, parsed.args);
    output.push(...handled.lines);
    if (handled.stop) {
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

module.exports = { dispatch, main };
