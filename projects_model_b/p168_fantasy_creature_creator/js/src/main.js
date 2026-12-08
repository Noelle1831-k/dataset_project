"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const search = require("./search");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const FILTER_KEYS = ["id", "species", "min_score", "max_score", "sort", "order", "limit"];
const LEADERBOARD_KEYS = ["k"];
const STATS_KEYS = ["species"];
const SCORE_CEILING = 1000000000;
const MAX_LINE = 4096;

function handleFilter(engine, fields) {
  lexer.requireKeys(fields, FILTER_KEYS);
  const cid = lexer.textField(fields, "id", false);
  const species = lexer.textField(fields, "species", false);
  const minScore = lexer.boundedInt(fields, "min_score", 0, SCORE_CEILING, false);
  const maxScore = lexer.boundedInt(fields, "max_score", 0, SCORE_CEILING, false);
  const sortKey = lexer.textField(fields, "sort", false) || "score";
  const order = lexer.textField(fields, "order", false) || "desc";
  const rawLimit = lexer.boundedInt(fields, "limit", 0, 100, false);
  const limit = rawLimit === null ? 0 : rawLimit;
  if (cid !== null && !lexer.tokenOk(cid)) {
    throw lexer.makeError("ARG");
  }
  if (species !== null && !domain.speciesKnown(species)) {
    throw lexer.makeError("ARG");
  }
  if (!search.SORT_KEYS.includes(sortKey) || !search.ORDERS.includes(order)) {
    throw lexer.makeError("ARG");
  }
  const selected = search.select(engine.registry.all(), {
    cid, species, minScore, maxScore, sortKey, descending: order === "desc", limit,
  });
  return search.renderFilter(selected);
}

function handleLeaderboard(engine, fields) {
  lexer.requireKeys(fields, LEADERBOARD_KEYS);
  const k = lexer.boundedInt(fields, "k", 1, 50);
  return search.renderLeaderboard(search.leaderboard(engine.registry.all(), k));
}

function handleStats(engine, fields) {
  lexer.requireKeys(fields, STATS_KEYS);
  const species = lexer.textField(fields, "species", false);
  if (species !== null && !domain.speciesKnown(species)) {
    throw lexer.makeError("ARG");
  }
  let population = engine.registry.all();
  if (species !== null) {
    population = population.filter((creature) => creature.species === species);
  }
  const stats = metrics.evaluateMetrics(population, domain.score);
  return [metrics.renderStats(stats, metrics.speciesCounts(population))];
}

function buildTable(engine) {
  return {
    CREATE: (fields) => engine.create(fields),
    EVOLVE: (fields) => engine.evolve(fields),
    REMOVE: (fields) => engine.remove(fields),
    ROLLBACK: (fields) => engine.rollback(fields),
    FILTER: (fields) => handleFilter(engine, fields),
    LEADERBOARD: (fields) => handleLeaderboard(engine, fields),
    STATS: (fields) => handleStats(engine, fields),
  };
}

function run(lines) {
  const outputs = [];
  const registry = createRegistry();
  const engine = ops.createOperationEngine(registry, createJournal());
  const dispatch = buildTable(engine);
  let index = 0;
  while (index < lines.length) {
    const line = lines[index].trim();
    index += 1;
    if (line.length === 0) {
      continue;
    }
    if (line.length > MAX_LINE) {
      outputs.push("ERR SYNTAX");
      continue;
    }
    let parsed;
    try {
      parsed = lexer.parseLine(line);
    } catch (error) {
      outputs.push(`ERR ${error.code}`);
      continue;
    }
    const verb = parsed.verb;
    if (verb === "EXIT" || verb === "QUIT") {
      return outputs;
    }
    const handler = dispatch[verb];
    if (handler === undefined) {
      outputs.push("ERR SYNTAX");
      continue;
    }
    try {
      for (const output of handler(parsed.fields)) {
        outputs.push(output);
      }
    } catch (error) {
      outputs.push(`ERR ${error.code || "ARG"}`);
    }
  }
  return outputs;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const outputs = run(lines);
  if (outputs.length > 0) {
    process.stdout.write(`${outputs.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { handleFilter, handleLeaderboard, handleStats, buildTable, run, main };
