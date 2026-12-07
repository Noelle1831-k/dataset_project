// Table-driven command router and stdin-to-stdout protocol loop.
"use strict";

const fs = require("fs");
const {
  CommandError, decodeAmount, decodeCategory, decodeId, decodeScope,
  decodeSteps, decodeTop, expectArity, parseLine,
} = require("./lexer");
const { UNSET_BUDGET } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterItems, rankedCategories } = require("./search");
const { renderCategories, renderFilter, renderStats, renderTop } = require("./metrics");

function dispatchReport(args, registry) {
  if (args.length === 0) {
    throw new CommandError("SYNTAX");
  }
  const mode = args[0].toUpperCase();
  if (mode === "FILTER") {
    if (args.length !== 4) throw new CommandError("SYNTAX");
    const scope = decodeScope(args[1]);
    const minimum = decodeAmount(args[2]);
    const maximum = decodeAmount(args[3]);
    if (minimum > maximum) throw new CommandError("ARG");
    return renderFilter(filterItems(registry.activeItems(), scope, minimum, maximum));
  }
  if (mode === "STATS") {
    if (args.length !== 2) throw new CommandError("SYNTAX");
    const scope = decodeScope(args[1]);
    const selected = registry.activeItems().filter((item) => scope === "*" || item.category === scope);
    const budget = scope === "*" ? UNSET_BUDGET : registry.budgetFor(scope);
    return [renderStats(scope, selected, budget)];
  }
  if (mode === "TOP") {
    if (args.length !== 2) throw new CommandError("SYNTAX");
    return renderTop(rankedCategories(registry.activeItems(), decodeTop(args[1])));
  }
  if (mode === "CATEGORIES") {
    if (args.length !== 1) throw new CommandError("SYNTAX");
    return renderCategories(registry);
  }
  throw new CommandError("SYNTAX");
}

function dispatch(command, args, engine, registry) {
  if (command === "EXIT" || command === "QUIT") {
    expectArity(args, 0);
    return { ok: true, lines: [], stop: true };
  }
  let lines;
  if (command === "REGISTER") {
    expectArity(args, 3);
    lines = [engine.register(decodeId(args[0]), decodeCategory(args[1]), decodeAmount(args[2]))];
  } else if (command === "UPDATE") {
    expectArity(args, 2, 3);
    const category = args.length === 3 ? decodeCategory(args[2]) : undefined;
    lines = [engine.update(decodeId(args[0]), decodeAmount(args[1]), category)];
  } else if (command === "REMOVE") {
    expectArity(args, 1);
    lines = [engine.remove(decodeId(args[0]))];
  } else if (command === "BUDGET") {
    expectArity(args, 2);
    lines = [engine.budget(decodeCategory(args[0]), decodeAmount(args[1]))];
  } else if (command === "ROLLBACK") {
    expectArity(args, 1);
    lines = [engine.rollback(decodeSteps(args[0]))];
  } else if (command === "REPORT") {
    lines = dispatchReport(args, registry);
  } else {
    throw new CommandError("SYNTAX");
  }
  return { ok: true, lines, stop: false };
}

function handleLine(line, engine, registry) {
  if (line.trim().length === 0) return null;
  try {
    const parsed = parseLine(line);
    return dispatch(parsed.command, parsed.args, engine, registry);
  } catch (error) {
    const code = error instanceof CommandError ? error.code : "ARG";
    return { ok: false, lines: [`ERR ${code}`], stop: false };
  }
}

function run() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const output = [];
  const text = fs.readFileSync(0, "utf8");
  for (const raw of text.split("\n")) {
    const result = handleLine(raw, engine, registry);
    if (result === null) continue;
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
}

module.exports = { dispatch, handleLine, run };
if (require.main === module) run();
