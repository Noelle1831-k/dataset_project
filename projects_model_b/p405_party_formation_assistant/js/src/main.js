// Command router and stdin -> stdout protocol loop.
const fs = require("fs");
const { checkKeys, intArg, parseLine, validId } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { failure, success, evaluateParty, renderEval, createOperationEngine } = require("./ops");
const { buildStats, renderStats, renderRank } = require("./metrics");
const { leaderboard, resolveMembers } = require("./search");

const MAX_TOP_K = 128;
const MAX_ROLLBACK = 32;

function handleEval(registry, args) {
  const keys = checkKeys(args, ["pid"]);
  if (!keys.ok) {
    return [failure("SYNTAX", `key=${keys.extra}`).line];
  }
  if (args.pid === undefined) {
    return [renderStats(buildStats(registry))];
  }
  if (!validId(args.pid)) {
    return [failure("BAD_ARG", "pid").line];
  }
  const party = registry.findParty(args.pid);
  if (party === undefined) {
    return [failure("NOT_FOUND", `pid=${args.pid}`).line];
  }
  const members = resolveMembers(registry, party);
  if (members.length === 0) {
    return [failure("EMPTY", `pid=${args.pid}`).line];
  }
  return [renderEval(evaluateParty(party, members))];
}

function handleLeaderboard(registry, args) {
  const keys = checkKeys(args, ["k"]);
  if (!keys.ok) {
    return [failure("SYNTAX", `key=${keys.extra}`).line];
  }
  const limit = intArg(args, "k");
  if (!limit.ok || limit.value < 1 || limit.value > MAX_TOP_K) {
    return [failure("BAD_ARG", "k").line];
  }
  const rows = leaderboard(registry, limit.value);
  if (rows.length === 0) {
    return [failure("EMPTY", "parties").line];
  }
  const lines = [`OK LEADERBOARD k=${limit.value} shown=${rows.length}`];
  rows.forEach((entry, index) => {
    lines.push(renderRank(index + 1, entry));
  });
  return lines;
}

function handleRollback(registry, journal, args) {
  const keys = checkKeys(args, ["n"]);
  if (!keys.ok) {
    return [failure("SYNTAX", `key=${keys.extra}`).line];
  }
  const steps = intArg(args, "n");
  if (!steps.ok || steps.value < 1 || steps.value > MAX_ROLLBACK) {
    return [failure("BAD_ARG", "n").line];
  }
  if (journal.depth() === 0) {
    return [failure("EMPTY", "journal").line];
  }
  const applied = journal.rollback(registry, steps.value);
  return [success(`OK ROLLBACK n=${applied} seq=${journal.depth()}`).line];
}

function dispatch(registry, journal, engine, cmd, args) {
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(args).length > 0) {
      return { lines: [failure("SYNTAX", "exit_takes_no_args").line], stop: false };
    }
    return { lines: [], stop: true };
  }
  if (cmd === "REGISTER") {
    return { lines: [engine.register(args).line], stop: false };
  }
  if (cmd === "UPDATE") {
    return { lines: [engine.update(args).line], stop: false };
  }
  if (cmd === "REMOVE") {
    return { lines: [engine.remove(args).line], stop: false };
  }
  if (cmd === "FORM") {
    return { lines: [engine.form(args).line], stop: false };
  }
  if (cmd === "EVAL") {
    return { lines: handleEval(registry, args), stop: false };
  }
  if (cmd === "LEADERBOARD") {
    return { lines: handleLeaderboard(registry, args), stop: false };
  }
  if (cmd === "ROLLBACK") {
    return { lines: handleRollback(registry, journal, args), stop: false };
  }
  return { lines: [failure("UNKNOWN", `cmd=${cmd}`).line], stop: false };
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const output = [];
  const rawLines = text.split("\n");
  let index = 0;
  while (index < rawLines.length) {
    const line = rawLines[index].trim();
    index += 1;
    if (line === "") {
      continue;
    }
    const parsed = parseLine(line);
    if (parsed.error !== null) {
      output.push(parsed.error);
      continue;
    }
    if (parsed.cmd === "") {
      continue;
    }
    const result = dispatch(registry, journal, engine, parsed.cmd, parsed.args);
    result.lines.forEach((text2) => output.push(text2));
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  const body = lines.length === 0 ? "" : `${lines.join("\n")}\n`;
  process.stdout.write(body);
  return 0;
}

module.exports = { run, dispatch, handleEval, handleLeaderboard, handleRollback };

if (require.main === module) {
  main();
}
