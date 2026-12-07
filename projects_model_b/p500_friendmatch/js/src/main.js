const fs = require("fs");
const { LexError, tokenize, requireArity, decodeId, decodeInt, decodeWord, decodeInterests } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { rankMatches, filterProfiles } = require("./search");
const { computeStats, renderMatches, renderFilter, renderReport } = require("./metrics");
function error(code) { console.log(`ERR ${code}`); }
function printLines(lines) { for (const line of lines) console.log(line); }
function handle(command, args, registry, engine) {
  if (command === "EXIT" || command === "QUIT") return false;
  if (command === "REGISTER") {
    requireArity(args, 4);
    const result = engine.register(decodeId(args[0]), decodeInt(args[1], 18, 99),
      decodeWord(args[2]), decodeInterests(args[3]));
    if (result.status === "OK") console.log(`OK REGISTER ${result.value}`); else error(result.status);
  } else if (command === "UPDATE") {
    requireArity(args, 4);
    const result = engine.update(decodeId(args[0]), decodeInt(args[1], 18, 99),
      decodeWord(args[2]), decodeInterests(args[3]));
    if (result.status === "OK") console.log(`OK UPDATE ${result.value}`); else error(result.status);
  } else if (command === "REMOVE") {
    requireArity(args, 1);
    const result = engine.remove(decodeId(args[0]));
    if (result.status === "OK") console.log(`OK REMOVE ${result.value}`); else error(result.status);
  } else if (command === "MATCH") {
    requireArity(args, 2);
    const pid = decodeId(args[0]);
    const limit = decodeInt(args[1], 1, 10);
    if (registry.get(pid) === null) error("NOT_FOUND");
    else printLines(renderMatches(rankMatches(registry, pid, limit)));
  } else if (command === "FILTER") {
    requireArity(args, 4);
    const low = decodeInt(args[0], 0, 120);
    const high = decodeInt(args[1], 0, 120);
    if (low > high) throw new LexError("BAD_ARG");
    const city = args[2].toLowerCase() === "any" ? null : decodeWord(args[2]);
    const interest = args[3].toLowerCase() === "any" ? null : decodeWord(args[3]);
    printLines(renderFilter(filterProfiles(registry, low, high, city, interest)));
  } else if (command === "ROLLBACK") {
    requireArity(args, 1);
    const steps = decodeInt(args[0], 0, 100);
    const result = engine.rollback(steps);
    if (result.status === "OK") console.log(`ROLLBACK ${result.value[0]} ${result.value[1]}`);
    else error(result.status);
  } else if (command === "REPORT") {
    requireArity(args, 0);
    printLines(renderReport(computeStats(registry)));
  } else {
    error("UNKNOWN");
  }
  return true;
}
function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const line = raw.trim();
    if (line.length === 0) continue;
    const tokens = tokenize(line);
    const command = tokens[0].toUpperCase();
    try {
      if (!handle(command, tokens.slice(1), registry, engine)) break;
    } catch (errorValue) {
      error("BAD_ARG");
    }
  }
  return 0;
}
if (require.main === module) process.exitCode = main();
module.exports = { handle, main };
