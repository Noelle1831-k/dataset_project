"use strict";

// Command table and stdin/stdout loop for the deterministic arena.
const fs = require("fs");
const { GEAR_NAMES, ROLE_NAMES } = require("./domain");
const { createJournal } = require("./journal");
const { checkKeys, normalizeCommand, parseInteger, parseKv, tokenize } =
  require("./lexer");
const { evaluateMetrics, renderPlayer, renderRank, renderRow } =
  require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPlayers, leaderboard, sortPlayers, topK } = require("./search");

function onlyKeys(args, keys) {
  return Object.keys(args).every(key => keys.includes(key));
}

function report(registry, args) {
  const allowed = ["id", "mode", "role", "status", "min_score", "min_hp",
    "max_hp", "sort", "top"];
  const keyError = checkKeys(args, [], allowed);
  if (keyError) {
    return { ok: false, error: keyError };
  }
  if (Object.prototype.hasOwnProperty.call(args, "id")) {
    if (Object.keys(args).length !== 1) {
      return { ok: false, error: "BAD_ARG" };
    }
    const player = registry.find(args.id);
    if (!player) {
      return { ok: false, error: "NO_PLAYER" };
    }
    return { ok: true, lines: [renderPlayer(player)] };
  }
  const mode = (args.mode || "summary").toLowerCase();
  const entries = registry.ordered();
  if (mode === "summary") {
    if (!onlyKeys(args, ["mode"])) {
      return { ok: false, error: "BAD_ARG" };
    }
    const calc = evaluateMetrics(entries);
    const top = leaderboard(entries, 1);
    return { ok: true, lines: ["REPORT mode=summary tick="
      + registry.getTick() + " players=" + registry.count() + " alive="
      + registry.aliveCount() + " kos=" + registry.totalKos()
      + " mean_score=" + calc.mean() + " median_score=" + calc.median()
      + " top=" + (top.length ? top[0].pid : "-")] };
  }
  if (mode === "stats") {
    if (!onlyKeys(args, ["mode"])) {
      return { ok: false, error: "BAD_ARG" };
    }
    const calc = evaluateMetrics(entries);
    return { ok: true, lines: ["REPORT mode=stats players="
      + registry.count() + " mean_score=" + calc.mean() + " median_score="
      + calc.median() + " p90_score=" + calc.p90() + " top_score="
      + calc.topScore()] };
  }
  if (mode === "leaderboard") {
    if (!onlyKeys(args, ["mode", "top"])) {
      return { ok: false, error: "BAD_ARG" };
    }
    let limit = 3;
    if (Object.prototype.hasOwnProperty.call(args, "top")) {
      const parsed = parseInteger(args.top, 1, 20);
      if (parsed.error) {
        return { ok: false, error: parsed.error };
      }
      limit = parsed.value;
    }
    const rows = leaderboard(entries, limit);
    const lines = ["REPORT mode=leaderboard count=" + registry.count()
      + " shown=" + rows.length];
    rows.forEach((player, index) => lines.push(renderRank(index + 1, player)));
    return { ok: true, lines };
  }
  if (mode === "filter") {
    let role = null;
    if (Object.prototype.hasOwnProperty.call(args, "role")) {
      role = args.role.toUpperCase();
      if (!ROLE_NAMES.includes(role)) {
        return { ok: false, error: "UNKNOWN_ROLE" };
      }
    }
    const status = (args.status || "any").toLowerCase();
    if (!["any", "alive", "ko"].includes(status)) {
      return { ok: false, error: "BAD_FILTER" };
    }
    const sortMode = (args.sort || "score").toLowerCase();
    if (!["score", "kos", "hp", "id"].includes(sortMode)) {
      return { ok: false, error: "BAD_SORT" };
    }
    let minScore = null;
    if (Object.prototype.hasOwnProperty.call(args, "min_score")) {
      const parsed = parseInteger(args.min_score, 0, 1000000);
      if (parsed.error) {
        return { ok: false, error: parsed.error };
      }
      minScore = parsed.value;
    }
    let minHp = null;
    if (Object.prototype.hasOwnProperty.call(args, "min_hp")) {
      const parsed = parseInteger(args.min_hp, 0, 1000);
      if (parsed.error) {
        return { ok: false, error: parsed.error };
      }
      minHp = parsed.value;
    }
    let maxHp = null;
    if (Object.prototype.hasOwnProperty.call(args, "max_hp")) {
      const parsed = parseInteger(args.max_hp, 0, 1000);
      if (parsed.error) {
        return { ok: false, error: parsed.error };
      }
      maxHp = parsed.value;
    }
    if (minHp !== null && maxHp !== null && minHp > maxHp) {
      return { ok: false, error: "BAD_FILTER" };
    }
    const matching = filterPlayers(entries, role, status, minScore, minHp,
      maxHp);
    let selected = matching;
    if (Object.prototype.hasOwnProperty.call(args, "top")) {
      const parsed = parseInteger(args.top, 1, 20);
      if (parsed.error) {
        return { ok: false, error: parsed.error };
      }
      selected = topK(matching, parsed.value, sortMode);
    } else {
      selected = sortPlayers(matching, sortMode);
    }
    const lines = ["REPORT mode=filter count=" + matching.length + " shown="
      + selected.length];
    selected.forEach((player, index) =>
      lines.push(renderRow(index + 1, player)));
    return { ok: true, lines };
  }
  return { ok: false, error: "BAD_MODE" };
}

function route(engine, registry, command, args) {
  if (command === "INIT") {
    return engine.init(args);
  }
  if (command === "REGISTER") {
    return engine.register(args);
  }
  if (command === "EQUIP") {
    return engine.equip(args);
  }
  if (command === "STRIKE") {
    return engine.strike(args);
  }
  if (command === "STEP") {
    return engine.step(args);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(args);
  }
  if (command === "REPORT") {
    return report(registry, args);
  }
  return { ok: false, error: "UNKNOWN_COMMAND" };
}

function handle(engine, registry, command, args) {
  try {
    const result = route(engine, registry, command, args);
    return { ok: result.ok, lines: result.lines || [],
      error: result.error || null, stop: false };
  } catch (error) {
    return { ok: false, lines: [], error: "BAD_ARG", stop: false };
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  const source = input.split(/\r?\n/);
  for (const raw of source) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const command = normalizeCommand(tokens[0]);
    if (!command) {
      output.push("ERR BAD_SYNTAX");
      continue;
    }
    const decoded = parseKv(tokens.slice(1));
    if (decoded.error) {
      output.push("ERR " + decoded.error);
      continue;
    }
    if (command === "EXIT" || command === "QUIT") {
      if (Object.keys(decoded.args).length !== 0) {
        output.push("ERR BAD_ARG");
        continue;
      }
      output.push("BYE");
      break;
    }
    const result = handle(engine, registry, command, decoded.args);
    if (!result.ok) {
      output.push("ERR " + result.error);
      continue;
    }
    result.lines.forEach(line => output.push(line));
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}
