"use strict";

const fs = require("fs");
const domain = require("./domain");
const journal = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

function handleUnits(repo, args) {
  const team = lexer.readEnum(args, "team", domain.TEAMS, false, null);
  if (!team.ok) {
    return [team.code];
  }
  const status = lexer.readEnum(args, "status", ["ACTIVE", "DOWN"], false, null);
  if (!status.ok) {
    return [status.code];
  }
  const weapon = lexer.readEnum(args, "weapon", domain.WEAPONS, false, null);
  if (!weapon.ok) {
    return [weapon.code];
  }
  const minHp = lexer.readInt(args, "min_hp", 0, 1000, false, null);
  if (!minHp.ok) {
    return [minHp.code];
  }
  const sortKey = lexer.readEnum(args, "sort", search.SORT_KEYS, false, "ID");
  if (!sortKey.ok) {
    return [sortKey.code];
  }
  const order = lexer.readEnum(args, "order", ["ASC", "DESC"], false, "ASC");
  if (!order.ok) {
    return [order.code];
  }
  const limit = lexer.readInt(args, "limit", 1, 100, false, 50);
  if (!limit.ok) {
    return [limit.code];
  }
  let kept = search.filterUnits(repo.allUnits(), team.value, status.value, weapon.value, minHp.value);
  kept = search.sortUnits(kept, sortKey.value, order.value === "DESC").slice(0, limit.value);
  const lines = kept.map(metrics.formatUnit);
  lines.push(`COUNT view=UNITS n=${kept.length}`);
  return lines;
}

function handleQuery(repo, engine, args) {
  const allowed = ["view", "team", "status", "weapon", "min_hp", "sort", "order", "limit"];
  const keyError = lexer.ensureKeys(args, allowed);
  if (keyError !== null) {
    return [keyError];
  }
  const view = lexer.readEnum(args, "view", ["STATE", "UNITS", "TEAM", "ZONES"]);
  if (!view.ok) {
    return [view.code];
  }
  if (view.value === "STATE" || view.value === "ZONES") {
    if (Object.keys(args).length !== 1) {
      return ["ERR ARG"];
    }
    if (view.value === "STATE") {
      return [engine.statusLine()];
    }
    return domain.ZONE_NAMES.map((name) => `ZONE name=${name} pressure=${repo.zones[name].pressure} holder=${repo.zones[name].holder}`);
  }
  if (view.value === "TEAM") {
    const team = lexer.readEnum(args, "team", domain.TEAMS, false, null);
    if (!team.ok) {
      return [team.code];
    }
    if (Object.keys(args).length > 2) {
      return ["ERR ARG"];
    }
    const sides = team.value === null ? domain.TEAMS : [team.value];
    return sides.map((side) => metrics.formatTeam(repo, side));
  }
  return handleUnits(repo, args);
}

function handleReport(repo, args) {
  const keyError = lexer.ensureKeys(args, ["metric", "limit"]);
  if (keyError !== null) {
    return [keyError];
  }
  if (repo.size() === 0) {
    return ["ERR EMPTY"];
  }
  const metric = lexer.readEnum(args, "metric", search.SORT_KEYS, false, "DAMAGE");
  if (!metric.ok) {
    return [metric.code];
  }
  const limit = lexer.readInt(args, "limit", 1, 20, false, 5);
  if (!limit.ok) {
    return [limit.code];
  }
  return metrics.reportLines(repo, metric.value, limit.value);
}

function dispatch(repo, engine, verb, args) {
  if (verb === "EXIT" || verb === "QUIT") {
    return { lines: Object.keys(args).length === 0 ? [] : ["ERR ARG"], stop: true };
  }
  if (verb === "INIT") {
    const keyError = lexer.ensureKeys(args, ["unit", "team", "weapon", "hp", "armor"]);
    if (keyError !== null) {
      return { lines: [keyError], stop: false };
    }
    const callsign = lexer.readCallsign(args, "unit");
    const team = lexer.readEnum(args, "team", domain.TEAMS);
    const weapon = lexer.readEnum(args, "weapon", domain.WEAPONS);
    const hp = lexer.readInt(args, "hp", 100, 1000, false, 300);
    const armor = lexer.readInt(args, "armor", 0, 80, false, 20);
    for (const reading of [callsign, team, weapon, hp, armor]) {
      if (!reading.ok) {
        return { lines: [reading.code], stop: false };
      }
    }
    const result = engine.initialize(callsign.value, team.value, weapon.value, hp.value, armor.value);
    return { lines: result.ok ? result.lines : [result.code], stop: false };
  }
  if (verb === "ENGAGE") {
    const keyError = lexer.ensureKeys(args, ["attacker", "target", "tactic"]);
    if (keyError !== null) {
      return { lines: [keyError], stop: false };
    }
    const attacker = lexer.readCallsign(args, "attacker");
    if (!attacker.ok) {
      return { lines: [attacker.code], stop: false };
    }
    const target = lexer.readCallsign(args, "target");
    if (!target.ok) {
      return { lines: [target.code], stop: false };
    }
    const tactic = lexer.readEnum(args, "tactic", domain.TACTICS, false, "ASSAULT");
    if (!tactic.ok) {
      return { lines: [tactic.code], stop: false };
    }
    const result = engine.engage(attacker.value, target.value, tactic.value);
    return { lines: result.ok ? result.lines : [result.code], stop: false };
  }
  if (verb === "SECURE") {
    const keyError = lexer.ensureKeys(args, ["unit", "zone"]);
    if (keyError !== null) {
      return { lines: [keyError], stop: false };
    }
    const callsign = lexer.readCallsign(args, "unit");
    if (!callsign.ok) {
      return { lines: [callsign.code], stop: false };
    }
    const zone = lexer.readEnum(args, "zone", domain.ZONE_NAMES);
    if (!zone.ok) {
      return { lines: [zone.code], stop: false };
    }
    const result = engine.secure(callsign.value, zone.value);
    return { lines: result.ok ? result.lines : [result.code], stop: false };
  }
  if (verb === "ROLLBACK") {
    const keyError = lexer.ensureKeys(args, ["steps"]);
    if (keyError !== null) {
      return { lines: [keyError], stop: false };
    }
    const steps = lexer.readInt(args, "steps", 1, 64);
    if (!steps.ok) {
      return { lines: [steps.code], stop: false };
    }
    const result = engine.rollback(steps.value);
    return { lines: result.ok ? result.lines : [result.code], stop: false };
  }
  if (verb === "QUERY") {
    return { lines: handleQuery(repo, engine, args), stop: false };
  }
  if (verb === "REPORT") {
    return { lines: handleReport(repo, args), stop: false };
  }
  return { lines: ["ERR UNKNOWN_CMD"], stop: false };
}

function run(input) {
  const repo = registry.createRegistry();
  const log = journal.createJournal();
  const engine = ops.createEngine(repo, log);
  const output = [];
  for (const line of input.split(/\r?\n/)) {
    const parsed = lexer.parseLine(line);
    if (!parsed.ok) {
      output.push(parsed.code);
      continue;
    }
    if (parsed.verb === null) {
      continue;
    }
    const result = dispatch(repo, engine, parsed.verb, parsed.args);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run };
