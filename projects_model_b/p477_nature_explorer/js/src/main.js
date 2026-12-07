"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { parseFilters, selectObservations, rankSpecies, RANK_KEYS } = require("./search");
const { summarize, renderReport, renderLeaderboard } = require("./metrics");
const { splitLine, parseTokens, toInt } = require("./lexer");
const { MAX_LEADERBOARD } = require("./domain");

const KNOWN_COMMANDS = ["SPECIES", "OBSERVE", "UPDATE", "REMOVE", "ROLLBACK",
  "LEADERBOARD", "REPORT", "EXIT", "QUIT"];

function failure(code) {
  return { lines: ["ERR " + code], stop: false };
}

function handleLeaderboard(registry, kv) {
  if (!Object.prototype.hasOwnProperty.call(kv, "n")) {
    return failure("BAD_ARG");
  }
  const limit = toInt(kv.n, 1, MAX_LEADERBOARD);
  if (!limit.ok) {
    return failure("BAD_ARG");
  }
  const rest = {};
  for (const key of Object.keys(kv)) {
    if (key !== "n") {
      rest[key] = kv[key];
    }
  }
  const parsed = parseFilters(rest, RANK_KEYS);
  if (!parsed.ok) {
    return failure("BAD_ARG");
  }
  const rows = rankSpecies(registry, limit.value, parsed.filters);
  if (rows.length === 0) {
    return failure("EMPTY");
  }
  return { lines: renderLeaderboard(rows), stop: false };
}

function dispatch(engine, registry, command, kv) {
  if (command === "SPECIES") {
    const result = engine.registerSpecies(kv);
    if (result.code !== "OK") {
      return failure(result.code);
    }
    return { lines: ["OK SPECIES sid=" + result.data.sid + " rarity=" + result.data.rarity], stop: false };
  }
  if (command === "OBSERVE") {
    const result = engine.observe(kv);
    if (result.code !== "OK") {
      return failure(result.code);
    }
    return { lines: ["OK OBSERVE oid=" + result.data.oid + " points=" + result.data.points], stop: false };
  }
  if (command === "UPDATE") {
    const result = engine.update(kv);
    if (result.code !== "OK") {
      return failure(result.code);
    }
    return { lines: ["OK UPDATE oid=" + result.data.oid + " points=" + result.data.points], stop: false };
  }
  if (command === "REMOVE") {
    const result = engine.remove(kv);
    if (result.code !== "OK") {
      return failure(result.code);
    }
    return { lines: ["OK REMOVE oid=" + result.data.oid], stop: false };
  }
  if (command === "ROLLBACK") {
    const result = engine.rollback(kv);
    if (result.code !== "OK") {
      return failure(result.code);
    }
    return { lines: ["OK ROLLBACK undone=" + result.data.undone + " depth=" + result.data.depth], stop: false };
  }
  if (command === "REPORT") {
    const parsed = parseFilters(kv);
    if (!parsed.ok) {
      return failure("BAD_ARG");
    }
    const chosen = selectObservations(registry, parsed.filters);
    return { lines: [renderReport(summarize(registry, chosen))], stop: false };
  }
  if (command === "LEADERBOARD") {
    return handleLeaderboard(registry, kv);
  }
  return failure("UNKNOWN_CMD");
}

function runStream(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const lines = [];
  const raws = text.split("\n");
  for (const raw of raws) {
    const stripped = raw.trim();
    if (stripped === "") {
      continue;
    }
    const tokens = splitLine(stripped);
    const command = tokens[0];
    if (!KNOWN_COMMANDS.includes(command)) {
      lines.push("ERR UNKNOWN_CMD");
      continue;
    }
    if (command === "EXIT" || command === "QUIT") {
      const extra = parseTokens(tokens.slice(1));
      if (extra !== null && Object.keys(extra).length === 0) {
        break;
      }
      lines.push("ERR BAD_ARG");
      continue;
    }
    const kv = parseTokens(tokens.slice(1));
    if (kv === null) {
      lines.push("ERR SYNTAX");
      continue;
    }
    const outcome = dispatch(engine, registry, command, kv);
    for (const line of outcome.lines) {
      lines.push(line);
    }
    if (outcome.stop) {
      break;
    }
  }
  return lines;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = runStream(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

main();
