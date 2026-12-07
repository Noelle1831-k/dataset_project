"use strict";

const fs = require("fs");
const { validIdent } = require("./domain");
const { splitLine, decodePairs, missing, parseInteger } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { acceptedKeys, createEngine } = require("./ops");
const { filterStories, leaderboard, parseFilter } = require("./search");
const { buildReport, formatStory, formatRank } = require("./metrics");
const { scoreStory } = require("./domain");

const COMMANDS = new Set([
  "REGISTER", "UPDATE", "REMOVE", "RATE", "ROLLBACK",
  "FILTER", "LEADERBOARD", "REPORT", "INSPECT", "EXIT",
]);

function handleQuery(command, pairs, registry) {
  if (command === "FILTER") {
    const criteria = parseFilter(pairs);
    if (criteria === null) return ["ERR BAD_ARG"];
    const matches = filterStories(registry.allStories(), criteria);
    return [`FILTER count=${matches.length}`,
      ...matches.map((story) => formatStory(story, scoreStory(story)))];
  }
  if (command === "LEADERBOARD") {
    let limit = 5;
    if ("limit" in pairs) {
      limit = parseInteger(pairs.limit);
      if (limit === null || limit < 1 || limit > 100) return ["ERR BAD_ARG"];
    }
    const rows = leaderboard(registry.allStories(), limit);
    return [`LEADERBOARD count=${rows.length}`,
      ...rows.map((story, index) => formatRank(index + 1, story, scoreStory(story)))];
  }
  if (command === "REPORT") {
    return [buildReport(registry.allStories(), scoreStory)];
  }
  if (command === "INSPECT") {
    if (missing(pairs, "id")) return ["ERR BAD_ARG"];
    const story = registry.get(pairs.id);
    return story === undefined ? ["ERR NOT_FOUND"]
      : [formatStory(story, scoreStory(story), "INSPECT")];
  }
  return null;
}

function dispatch(parts, engine, registry) {
  const command = parts[0].toUpperCase();
  if (!COMMANDS.has(command)) return { lines: ["ERR SYNTAX"], stop: false };
  const pairs = decodePairs(parts.slice(1));
  if (pairs === null || !acceptedKeys(command, pairs)) {
    return { lines: ["ERR SYNTAX"], stop: false };
  }
  if (command === "EXIT") return { lines: ["BYE"], stop: true };
  if (command === "REGISTER") return { lines: engine.register(pairs), stop: false };
  if (command === "UPDATE") return { lines: engine.update(pairs), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(pairs), stop: false };
  if (command === "RATE") return { lines: engine.rate(pairs), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(pairs), stop: false };
  const query = handleQuery(command, pairs, registry);
  return { lines: query === null ? ["ERR SYNTAX"] : query, stop: false };
}

function run(text) {
  const registry = createRegistry();
  const engine = createEngine(registry, createJournal());
  const output = [];
  let stop = false;
  for (const raw of text.split("\n")) {
    const parts = splitLine(raw);
    if (parts === null) {
      output.push("ERR SYNTAX");
      continue;
    }
    if (parts.length === 0) continue;
    const result = dispatch(parts, engine, registry);
    output.push(...result.lines);
    if (result.stop) {
      stop = true;
      break;
    }
  }
  if (!stop) output.push("BYE");
  process.stdout.write(`${output.join("\n")}\n`);
}

run(fs.readFileSync(0, "utf8"));
