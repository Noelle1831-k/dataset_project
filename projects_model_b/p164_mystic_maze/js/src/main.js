"use strict";

const fs = require("fs");

const {
  VERBS, CommandError, parseUint, rejectExtra, requireKeys, tokenize,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { filterHeroes, topK } = require("./search");
const { summarize, renderSummary, renderHero, renderRank } = require("./metrics");

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function runFilter(params) {
    requireKeys(params, ["kind", "min_score"]);
    rejectExtra(params, ["kind", "min_score"]);
    const kind = params.kind.toLowerCase();
    if (!["active", "fallen", "all"].includes(kind)) {
      throw new CommandError("BAD_ARG");
    }
    const minScore = parseUint(params.min_score, 0, 100000);
    const chosen = filterHeroes(registry.heroes(), kind, minScore);
    const lines = [renderSummary(summarize(chosen))];
    for (const hero of chosen) {
      lines.push(renderHero(hero));
    }
    return lines;
  }

  function runScore(params) {
    requireKeys(params, ["top"]);
    rejectExtra(params, ["top"]);
    const top = parseUint(params.top, 1, 10);
    const chosen = topK(registry.heroes(), top);
    const lines = [`LEADERBOARD count=${chosen.length} top=${top}`];
    chosen.forEach((hero, index) => {
      lines.push(renderRank(index + 1, hero));
    });
    return lines;
  }

  function runRollback(params) {
    requireKeys(params, ["steps"]);
    rejectExtra(params, ["steps"]);
    const steps = parseUint(params.steps, 1, 20);
    const restored = journal.rewind(steps);
    if (restored === null) {
      throw new CommandError("NO_HISTORY");
    }
    registry.restore(restored);
    return [`OK ROLLBACK steps=${steps} heroes=${registry.count()}`];
  }

  function execute(line) {
    const parsed = tokenize(line);
    const verb = parsed.verb;
    const params = parsed.params;
    if (!VERBS.has(verb)) {
      throw new CommandError("SYNTAX");
    }
    if (verb === "EXIT" || verb === "QUIT") {
      if (Object.keys(params).length > 0) {
        throw new CommandError("SYNTAX");
      }
      return { lines: [], stop: true };
    }
    let lines = [];
    if (verb === "REGISTER") {
      lines = engine.register(params);
    } else if (verb === "MOVE") {
      lines = engine.move(params);
    } else if (verb === "ENGAGE") {
      lines = engine.engage(params);
    } else if (verb === "UPGRADE") {
      lines = engine.upgrade(params);
    } else if (verb === "FILTER") {
      lines = runFilter(params);
    } else if (verb === "SCORE") {
      lines = runScore(params);
    } else if (verb === "ROLLBACK") {
      lines = runRollback(params);
    } else {
      throw new CommandError("SYNTAX");
    }
    return { lines, stop: false };
  }

  return { execute };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const cli = createCli();
  const rows = input.split(/\r?\n/);
  for (const row of rows) {
    const line = row.trim();
    if (!line) {
      continue;
    }
    let result;
    try {
      result = cli.execute(line);
    } catch (err) {
      const code = err instanceof CommandError ? err.code : "SYNTAX";
      process.stdout.write(`ERR ${code}\n`);
      continue;
    }
    for (const text of result.lines) {
      process.stdout.write(text + "\n");
    }
    if (result.stop) {
      break;
    }
  }
}

main();
