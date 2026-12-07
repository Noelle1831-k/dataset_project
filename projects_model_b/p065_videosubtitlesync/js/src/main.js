// Standard-input protocol loop with a table-driven command router.
const fs = require("fs");
const { tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterTracks, leaderboard } = require("./search");
const { reportLines } = require("./metrics");

const MUTATIONS = ["REGISTER", "UPDATE", "REMOVE", "ROLLBACK"];
const READERS = ["FILTER", "LEADERBOARD", "REPORT"];
const EXITS = ["EXIT", "QUIT"];

function dispatch(command, pairs, engine, registry, journal) {
  if (MUTATIONS.includes(command)) return engine.execute(command, pairs);
  if (command === "FILTER") return filterTracks(registry, pairs);
  if (command === "LEADERBOARD") return leaderboard(registry, pairs);
  if (command === "REPORT") {
    if (pairs.length > 0) return { ok: false, error: "EXTRA_ARG" };
    return { ok: true, lines: reportLines(registry, journal) };
  }
  return { ok: false, error: "UNKNOWN_CMD" };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const sourceLines = input.split(/\r?\n/);
  for (const raw of sourceLines) {
    if (raw.trim() === "") continue;
    const parsed = tokenize(raw);
    if (!parsed.ok) {
      console.log(`ERR ${parsed.error}`);
      continue;
    }
    if (EXITS.includes(parsed.command)) {
      if (parsed.pairs.length > 0) {
        console.log("ERR EXTRA_ARG");
        continue;
      }
      break;
    }
    const result = dispatch(parsed.command, parsed.pairs, engine, registry, journal);
    if (!result.ok) {
      console.log(`ERR ${result.error}`);
      continue;
    }
    result.lines.forEach((line) => console.log(line));
  }
  return 0;
}

process.exit(main());
