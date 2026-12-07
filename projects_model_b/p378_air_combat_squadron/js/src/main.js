// Table router and stdin-to-stdout command loop.
const fs = require("fs");
const { tokenize, parseInteger, parseFilter } = require("./lexer");
const { createRegistry, orderedUnits } = require("./registry");
const { createJournal, record, rollback } = require("./journal");
const { deploy, engage, supply } = require("./ops");
const { filterLines, leaderboardLines } = require("./search");
const { reportLines } = require("./metrics");

function fail(code) {
  return { ok: false, code };
}

function dispatch(state, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "DEPLOY") return deploy(state.repo, state.journal, args);
  if (command === "ENGAGE") return engage(state.repo, state.journal, args);
  if (command === "SUPPLY") return supply(state.repo, state.journal, args);
  if (command === "FILTER") {
    try {
      return { ok: true, lines: filterLines(orderedUnits(state.repo), parseFilter(args)) };
    } catch (error) {
      return fail("ARG");
    }
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) return fail("SYNTAX");
    try {
      const limit = parseInteger(args[0], 1, 10);
      return { ok: true, lines: leaderboardLines(orderedUnits(state.repo), limit) };
    } catch (error) {
      return fail("ARG");
    }
  }
  if (command === "ROLLBACK") {
    if (args.length !== 1) return fail("SYNTAX");
    try {
      const steps = parseInteger(args[0], 1, 32);
      const result = rollback(state.journal, state.repo, steps);
      if (!result.ok) return result;
      return { ok: true, lines: [`OK ROLLBACK steps=${steps} units=${state.repo.units.size} ops=${state.repo.operations}`] };
    } catch (error) {
      return fail("ARG");
    }
  }
  if (command === "REPORT") {
    if (args.length > 0) return fail("SYNTAX");
    return { ok: true, lines: reportLines(state.repo) };
  }
  return fail("UNKNOWN");
}

function handleLine(state, raw) {
  const tokens = tokenize(raw);
  if (tokens.length === 0) return { stop: false, lines: [] };
  const verb = tokens[0].toUpperCase();
  if (verb === "EXIT" || verb === "QUIT") return { stop: true, lines: [] };
  try {
    const result = dispatch(state, tokens);
    if (!result.ok) return { stop: false, lines: [`ERR ${result.code}`] };
    return { stop: false, lines: result.lines };
  } catch (error) {
    return { stop: false, lines: ["ERR ARG"] };
  }
}

function run() {
  const state = { repo: createRegistry(), journal: createJournal() };
  const text = fs.readFileSync(0, "utf8");
  for (const raw of text.split(/\r?\n/)) {
    const result = handleLine(state, raw);
    for (const line of result.lines) console.log(line);
    if (result.stop) break;
  }
}

run();
module.exports = { dispatch, handleLine, run };
