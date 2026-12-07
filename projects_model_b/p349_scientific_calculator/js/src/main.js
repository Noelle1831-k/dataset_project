// Command router and stdin-to-stdout loop for the scientific calculator.
const fs = require("fs");
const { isIdentifier, parseIntStrict, splitLine } = require("./lexer");
const { buildCalculation, evaluate } = require("./ops");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { buildReport, renderReport } = require("./metrics");
const { filterCalculations, formatIds, formatRanked, leaderboard,
  parseFilters } = require("./search");

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.name = "CommandError";
    this.code = code;
  }
}

function requireIdentifier(text) {
  if (!isIdentifier(text)) throw new CommandError("ARG");
  return text;
}

function handleSet(registry, journal, parts) {
  if (parts.length !== 3) throw new CommandError("ARG");
  const name = requireIdentifier(parts[1]);
  let value;
  try { value = parseIntStrict(parts[2]); }
  catch (error) { throw new CommandError("ARG"); }
  journal.capture(registry);
  registry.setVariable(name, value);
  return [`OK SET name=${name} value=${value} rev=${registry.revision}`];
}

function handleEval(registry, journal, parts) {
  if (parts.length < 3) throw new CommandError("ARG");
  const calcId = requireIdentifier(parts[1]);
  if (registry.getCalculation(calcId) !== undefined) throw new CommandError("DUP");
  let result;
  try { result = evaluate(registry, parts.slice(2).join(" ")); }
  catch (error) {
    if (error.code === "SYNTAX") throw new CommandError("SYNTAX");
    throw error;
  }
  journal.capture(registry);
  const calc = buildCalculation(calcId, result.expr, result.value);
  registry.addCalculation(calc);
  return [`OK EVAL id=${calcId} value=${calc.value} band=${calc.band}`];
}

function handleFilter(registry, parts) {
  const criteria = parseFilters(parts.slice(1));
  const selected = filterCalculations(registry.allCalculations(), criteria);
  return [`OK FILTER count=${selected.length} ids=${formatIds(selected)}`];
}

function handleLeaderboard(registry, parts) {
  if (parts.length !== 2) throw new CommandError("ARG");
  let limit;
  try { limit = parseIntStrict(parts[1]); }
  catch (error) { throw new CommandError("ARG"); }
  const ranked = leaderboard(registry.allCalculations(), limit);
  return [`OK LEADERBOARD k=${limit} count=${ranked.length} items=${formatRanked(ranked)}`];
}

function handleRollback(registry, journal, parts) {
  if (parts.length !== 2) throw new CommandError("ARG");
  let steps;
  try { steps = parseIntStrict(parts[1]); }
  catch (error) { throw new CommandError("ARG"); }
  const restored = journal.rollback(registry, steps);
  return [`OK ROLLBACK restored=${restored} rev=${registry.revision}`];
}

function dispatch(registry, journal, line) {
  const parts = splitLine(line);
  if (parts.length === 0) return { lines: [], stop: false };
  const command = parts[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (parts.length !== 1) throw new CommandError("ARG");
    return { lines: [], stop: true };
  }
  if (command === "SET") return { lines: handleSet(registry, journal, parts), stop: false };
  if (command === "EVAL") return { lines: handleEval(registry, journal, parts), stop: false };
  if (command === "INSPECT") {
    if (parts.length !== 2) throw new CommandError("ARG");
    const calc = registry.getCalculation(requireIdentifier(parts[1]));
    if (calc === undefined) throw new CommandError("NOT_FOUND");
    return { lines: [`OK INSPECT id=${calc.calcId} expr=${calc.expr} ` +
      `value=${calc.value} band=${calc.band}`], stop: false };
  }
  if (command === "FILTER") return { lines: handleFilter(registry, parts), stop: false };
  if (command === "LEADERBOARD") {
    return { lines: handleLeaderboard(registry, parts), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: handleRollback(registry, journal, parts), stop: false };
  }
  if (command === "REPORT") {
    if (parts.length !== 1) throw new CommandError("ARG");
    return { lines: [renderReport(buildReport(registry.allCalculations()))], stop: false };
  }
  throw new CommandError("UNKNOWN");
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const lines = input.split(/\r?\n/);
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    if (lines[index].trim() === "") continue;
    let result;
    try { result = dispatch(registry, journal, lines[index]); }
    catch (error) { result = { lines: [`ERR ${error.code || "ARG"}`], stop: false }; }
    result.lines.forEach((line) => output.push(line));
    if (result.stop) break;
  }
  return output;
}

function main() {
  const output = run(fs.readFileSync(0, "utf8"));
  output.forEach((line) => console.log(line));
}

if (require.main === module) main();
module.exports = { run, dispatch };
