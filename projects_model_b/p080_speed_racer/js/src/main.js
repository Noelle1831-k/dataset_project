// Speed Racer CommonJS entry point: stdin line router and journal lifecycle.
const fs = require("fs");
const { parseLine, parseInteger, requireKeys, validId } = require("./lexer");
const { createRegistry } = require("./registry");
const { applyRegister, applyTune, resolveRace } = require("./ops");
const { createJournal } = require("./journal");
const { scanFilter, rankLeaderboard } = require("./search");
const { evaluateMetrics } = require("./metrics");

const ARITY = {
  REGISTER: [["id", "vehicle", "speed", "accel", "handling"], []],
  TUNE: [["id", "setup"], []],
  RACE: [["track", "weather"], []],
  FILTER: [[], ["vehicle", "min_speed"]],
  LEADERBOARD: [["top"], []],
  REPORT: [["id"], []],
  ROLLBACK: [["steps"], []],
};

function evaluateCommand(registry, journal, verb, args) {
  if (verb === "REGISTER" || verb === "TUNE" || verb === "RACE") {
    const before = registry.snapshot();
    const lines = verb === "REGISTER" ? applyRegister(registry, args)
      : verb === "TUNE" ? applyTune(registry, args) : resolveRace(registry, args);
    const changed = verb === "RACE" ? lines[0].startsWith("RACE ") : lines[0].startsWith("OK ");
    if (changed) journal.record(verb, registry, before);
    return { ok: changed, lines, stop: false };
  }
  if (verb === "FILTER") return { ok: true, lines: scanFilter(registry, args), stop: false };
  if (verb === "LEADERBOARD") {
    const top = parseInteger(args.top, 1, 20);
    return { ok: top !== null, lines: top === null ? ["ERR ARG"] : rankLeaderboard(registry, top), stop: false };
  }
  if (verb === "REPORT") {
    const racerId = validId(args.id);
    return { ok: racerId !== null, lines: racerId === null ? ["ERR ARG"] : evaluateMetrics(registry, racerId), stop: false };
  }
  if (verb === "ROLLBACK") {
    const steps = parseInteger(args.steps, 1, 64);
    if (steps === null) return { ok: false, lines: ["ERR ARG"], stop: false };
    if (journal.size() === 0) return { ok: false, lines: ["ERR EMPTY"], stop: false };
    const restored = journal.rollback(registry, steps);
    if (restored === null) return { ok: false, lines: ["ERR ARG"], stop: false };
    return { ok: true, lines: [`OK ROLLBACK ${steps} restored=${restored}`], stop: false };
  }
  return { ok: false, lines: ["ERR UNKNOWN"], stop: false };
}

function runEngine(input) {
  const registry = createRegistry();
  const journal = createJournal();
  for (const line of input.split(/\r?\n/)) {
    const parsed = parseLine(line);
    if (parsed.error !== null) {
      console.log(`ERR ${parsed.error}`);
      continue;
    }
    if (parsed.command === null) continue;
    const { verb, args } = parsed.command;
    if (verb === "EXIT" || verb === "QUIT") break;
    const arity = ARITY[verb];
    if (arity === undefined) {
      console.log("ERR UNKNOWN");
      continue;
    }
    if (!requireKeys(args, arity[0], arity[1])) {
      console.log("ERR SYNTAX");
      continue;
    }
    for (const output of evaluateCommand(registry, journal, verb, args).lines) console.log(output);
  }
}

runEngine(fs.readFileSync(0, "utf8"));
