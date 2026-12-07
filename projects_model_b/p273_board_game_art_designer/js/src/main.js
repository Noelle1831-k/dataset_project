// Command router and stdin-to-stdout loop for the art studio ledger.
const fs = require("fs");
const { parseLine } = require("./lexer");
const { DomainError } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { filtered, leaderboard } = require("./search");
const { formatAsset, evaluateMetrics } = require("./metrics");

const KNOWN = new Set(["REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "INSPECT"]);

function dispatch(cmd, fields, ops) {
  if (cmd === "REGISTER") return ops.register(fields);
  if (cmd === "UPDATE") return ops.update(fields);
  if (cmd === "REMOVE") return ops.remove(fields);
  if (cmd === "ROLLBACK") return ops.rollback(fields);
  if (cmd === "INSPECT") return [formatAsset(ops.inspect(fields))];
  if (cmd === "FILTER") return filtered(ops.registry, fields);
  if (cmd === "LEADERBOARD") return leaderboard(ops.registry, fields);
  if (cmd === "REPORT") {
    if (Object.keys(fields).length !== 0) throw new DomainError("BAD_ARG");
    return [evaluateMetrics(ops.registry)];
  }
  throw new DomainError("UNKNOWN_COMMAND");
}

function handleLines(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  ops.registry = registry;
  const output = [];
  const rawLines = text.split(/\r?\n/);
  for (const raw of rawLines) {
    const parsed = parseLine(raw);
    if (parsed === null) {
      if (raw.trim()) output.push("ERR SYNTAX");
      continue;
    }
    if (parsed.cmd === "EXIT" || parsed.cmd === "QUIT") break;
    if (!KNOWN.has(parsed.cmd)) {
      output.push("ERR UNKNOWN_COMMAND");
      continue;
    }
    try {
      output.push(...dispatch(parsed.cmd, parsed.fields, ops));
    } catch (error) {
      if (error instanceof DomainError) output.push(`ERR ${error.code}`);
      else output.push("ERR BAD_ARG");
    }
  }
  return output;
}

const input = fs.readFileSync(0, "utf8");
const result = handleLines(input);
if (result.length) process.stdout.write(`${result.join("\n")}\n`);
process.exitCode = 0;
