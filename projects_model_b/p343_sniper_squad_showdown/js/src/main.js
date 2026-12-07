"use strict";

const fs = require("fs");

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createEngine } = require("./ops");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const ENLIST_KEYS = ["id", "rifle", "skill", "stealth", "range"];
const LOADOUT_KEYS = ["id", "rifle", "skill", "stealth", "range"];
const FILTER_KEYS = ["status", "min_skill", "sort", "limit"];

function createCli() {
  const registry = createRegistry();
  const engine = createEngine(registry);
  const journal = createJournal();

  function reject(code) {
    return { lines: ["ERR " + code], stop: false };
  }

  function allow(fields, allowed) {
    for (const key of Object.keys(fields)) {
      if (allowed.indexOf(key) < 0) {
        return false;
      }
    }
    return true;
  }

  function required(fields, keys) {
    for (const key of keys) {
      if (Object.prototype.hasOwnProperty.call(fields, key) === false) {
        return false;
      }
    }
    return true;
  }

  function handleEnlist(fields) {
    if (required(fields, ENLIST_KEYS) === false) {
      return reject("BAD_ARG");
    }
    if (allow(fields, ENLIST_KEYS) === false) {
      return reject("BAD_ARG");
    }
    const ident = fields.id;
    if (lexer.isIdentifier(ident) === false) {
      return reject("BAD_ARG");
    }
    if (domain.isValidRifle(fields.rifle) === false) {
      return reject("UNKNOWN_RIFLE");
    }
    const skill = lexer.boundedInt(fields.skill, 1, 100);
    const stealth = lexer.boundedInt(fields.stealth, 0, 100);
    const rng = lexer.boundedInt(fields.range, 100, 2000);
    if (skill === null || stealth === null || rng === null) {
      return reject("BAD_ARG");
    }
    const operative = domain.buildOperative({
      rifle: fields.rifle, skill: skill, stealth: stealth, range: rng,
    }, ident);
    if (operative === null) {
      return reject("BAD_ARG");
    }
    const outcome = engine.enlist(operative);
    if (outcome.ok === false) {
      return reject(outcome.err);
    }
    journal.record("ENLIST", ident);
    return { lines: ["OK ENLIST " + ident], stop: false };
  }

  function handleLoadout(fields) {
    if (required(fields, ["id"]) === false) {
      return reject("BAD_ARG");
    }
    if (allow(fields, LOADOUT_KEYS) === false) {
      return reject("BAD_ARG");
    }
    const ident = fields.id;
    if (lexer.isIdentifier(ident) === false) {
      return reject("BAD_ARG");
    }
    const updates = {};
    if (fields.rifle !== undefined) {
      if (domain.isValidRifle(fields.rifle) === false) {
        return reject("UNKNOWN_RIFLE");
      }
      updates.rifle = fields.rifle;
    }
    if (fields.skill !== undefined) {
      const value = lexer.boundedInt(fields.skill, 1, 100);
      if (value === null) {
        return reject("BAD_ARG");
      }
      updates.skill = value;
    }
    if (fields.stealth !== undefined) {
      const value = lexer.boundedInt(fields.stealth, 0, 100);
      if (value === null) {
        return reject("BAD_ARG");
      }
      updates.stealth = value;
    }
    if (fields.range !== undefined) {
      const value = lexer.boundedInt(fields.range, 100, 2000);
      if (value === null) {
        return reject("BAD_ARG");
      }
      updates.range = value;
    }
    if (Object.keys(updates).length === 0) {
      return reject("BAD_ARG");
    }
    const outcome = engine.reload(registry.get(ident), updates);
    if (outcome.ok === false) {
      return reject(outcome.err);
    }
    journal.record("LOADOUT", ident);
    return { lines: ["OK LOADOUT " + ident], stop: false };
  }

  function handleEngage(fields) {
    if (required(fields, ["id", "distance"]) === false) {
      return reject("BAD_ARG");
    }
    if (allow(fields, ["id", "distance"]) === false) {
      return reject("BAD_ARG");
    }
    const ident = fields.id;
    if (lexer.isIdentifier(ident) === false) {
      return reject("BAD_ARG");
    }
    const distance = lexer.boundedInt(fields.distance, 50, 2500);
    if (distance === null) {
      return reject("BAD_ARG");
    }
    const outcome = engine.engage(registry.get(ident), distance);
    if (outcome.ok === false) {
      return reject(outcome.err);
    }
    journal.record("ENGAGE", ident);
    return {
      lines: [metrics.renderEngage(outcome.oid, outcome.hit,
                                   outcome.points, outcome.total)],
      stop: false,
    };
  }

  function handleStanddown(fields) {
    if (required(fields, ["id"]) === false) {
      return reject("BAD_ARG");
    }
    if (allow(fields, ["id"]) === false) {
      return reject("BAD_ARG");
    }
    const ident = fields.id;
    if (lexer.isIdentifier(ident) === false) {
      return reject("BAD_ARG");
    }
    const outcome = engine.standdown(registry.get(ident));
    if (outcome.ok === false) {
      return reject(outcome.err);
    }
    journal.record("STANDDOWN", ident);
    return {
      lines: ["OK STANDDOWN " + outcome.oid + " shots=" + outcome.shots +
              " hits=" + outcome.hits],
      stop: false,
    };
  }

  function handleQuery(fields) {
    if (required(fields, ["id"]) === false) {
      return reject("BAD_ARG");
    }
    if (allow(fields, ["id"]) === false) {
      return reject("BAD_ARG");
    }
    const ident = fields.id;
    if (lexer.isIdentifier(ident) === false) {
      return reject("BAD_ARG");
    }
    const operative = registry.get(ident);
    if (operative === null) {
      return reject("NOT_FOUND");
    }
    journal.record("QUERY", ident);
    return { lines: [metrics.renderQuery(operative)], stop: false };
  }

  function handleReplay(fields) {
    if (required(fields, ["steps"]) === false) {
      return reject("BAD_ARG");
    }
    if (allow(fields, ["steps"]) === false) {
      return reject("BAD_ARG");
    }
    const steps = lexer.boundedInt(fields.steps, 1, lexer.LIMITS.MAX_STEPS);
    if (steps === null) {
      return reject("BAD_ARG");
    }
    const entries = journal.tail(steps);
    if (entries.length === 0) {
      return reject("EMPTY");
    }
    const lines = metrics.renderHistory(entries);
    lines.push("OK REPLAY " + entries.length);
    journal.record("REPLAY", String(steps));
    return { lines: lines, stop: false };
  }

  function handleFilter(fields) {
    if (required(fields, ["status"]) === false) {
      return reject("BAD_ARG");
    }
    if (allow(fields, FILTER_KEYS) === false) {
      return reject("BAD_ARG");
    }
    const status = fields.status.toUpperCase();
    if (search.statusIsValid(status) === false) {
      return reject("BAD_ARG");
    }
    let minSkill = 0;
    if (fields.min_skill !== undefined) {
      minSkill = lexer.boundedInt(fields.min_skill, 0, 100);
      if (minSkill === null) {
        return reject("BAD_ARG");
      }
    }
    let sortKey = "id";
    if (fields.sort !== undefined) {
      sortKey = fields.sort.toLowerCase();
      if (sortKey !== "skill" && sortKey !== "score" && sortKey !== "id") {
        return reject("BAD_ARG");
      }
    }
    let limit = null;
    if (fields.limit !== undefined) {
      limit = lexer.boundedInt(fields.limit, 1, 500);
      if (limit === null) {
        return reject("BAD_ARG");
      }
    }
    const rows = search.selectRows(registry, status, minSkill, sortKey, limit);
    const lines = rows.map((row) => metrics.renderRow(row));
    lines.push(metrics.renderFilterResult(rows));
    journal.record("FILTER", status);
    return { lines: lines, stop: false };
  }

  function handleStats(fields) {
    if (Object.keys(fields).length > 0) {
      return reject("BAD_ARG");
    }
    const summary = metrics.computeSummary(registry);
    journal.record("STATS", "-");
    return { lines: [metrics.renderStats(summary)], stop: false };
  }

  const handlers = {
    ENLIST: handleEnlist,
    LOADOUT: handleLoadout,
    ENGAGE: handleEngage,
    STANDDOWN: handleStanddown,
    REPLAY: handleReplay,
    QUERY: handleQuery,
    FILTER: handleFilter,
    STATS: handleStats,
  };

  function dispatch(tokens) {
    const command = lexer.canonicalCommand(tokens);
    if (command === null) {
      return { lines: [], stop: false };
    }
    if (lexer.isTerminator(tokens)) {
      return { lines: [], stop: true };
    }
    if (Object.prototype.hasOwnProperty.call(handlers, command) === false) {
      return reject("UNKNOWN_CMD");
    }
    const fields = lexer.decodeFields(tokens.slice(1));
    if (fields === null) {
      return reject("BAD_ARG");
    }
    return handlers[command](fields);
  }

  return { registry, engine, journal, dispatch };
}

function runStream(input) {
  const cli = createCli();
  const lines = input.split("\n");
  const output = [];
  for (const raw of lines) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = cli.dispatch(tokens);
    if (result.stop) {
      break;
    }
    for (const line of result.lines) {
      output.push(line);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = runStream(input);
  const text = output.length === 0 ? "" : output.join("\n") + "\n";
  process.stdout.write(text);
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { createCli, runStream };
