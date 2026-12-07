"use strict";

const fs = require("fs");
const metrics = require("./metrics");
const search = require("./search");
const { ParseError, ensureKeys, optionalInt, requireId, tokenize } = require("./lexer");
const { OperationError, createEngine } = require("./ops");

function formatDeploy(kind, entity) {
  if (kind === "agent") {
    return (
      `OK DEPLOY agent=${entity.agentId} stealth=${entity.stealth} ` +
      `skill=${entity.skill}`
    );
  }
  return `OK DEPLOY target=${entity.targetId} guard=${entity.guard} value=${entity.value}`;
}

function handleFilter(engine, pairs) {
  ensureKeys(pairs, ["kind", "status", "sort", "limit"]);
  const kind = requireId(pairs, "kind");
  if (kind !== "agents" && kind !== "targets") {
    throw new OperationError("ARG");
  }
  const status = pairs.status === undefined ? "all" : pairs.status;
  const sortKey = pairs.sort === undefined ? "id" : pairs.sort;
  const limit = optionalInt(pairs, "limit", 1, 50, 10);
  const registry = engine.getRegistry();
  const mission = engine.getMission();
  if (mission === null) {
    throw new OperationError("STATE");
  }
  if (kind === "agents") {
    const rows = search.filterAgents(registry, status, sortKey, limit);
    const lines = [`FILTER kind=agents count=${rows.length}`];
    for (const agent of rows) {
      lines.push(
        `AGENT id=${agent.agentId} stealth=${agent.stealth} ` +
          `skill=${agent.skill} strikes=${agent.strikes} ` +
          `detections=${agent.detections} score=${agent.score}`
      );
    }
    return lines;
  }
  const rows = search.filterTargets(registry, status, sortKey, limit);
  const lines = [`FILTER kind=targets count=${rows.length}`];
  for (const target of rows) {
    const state = target.active ? "active" : "eliminated";
    lines.push(
      `TARGET id=${target.targetId} guard=${target.guard} ` +
        `value=${target.value} status=${state}`
    );
  }
  return lines;
}

function handleReport(engine, pairs) {
  ensureKeys(pairs, ["section", "limit"]);
  const section = requireId(pairs, "section");
  const limit = optionalInt(pairs, "limit", 1, 50, 5);
  const mission = engine.getMission();
  if (mission === null) {
    throw new OperationError("STATE");
  }
  if (section === "state") {
    return [metrics.formatState(engine.getRegistry(), mission)];
  }
  if (section === "metrics") {
    return [metrics.formatMetrics(engine.getRegistry(), mission)];
  }
  if (section === "leaderboard") {
    return metrics.formatLeaderboard(search.leaderboard(engine.getRegistry(), limit));
  }
  throw new OperationError("ARG");
}

function handleCommand(engine, command, pairs) {
  if (command === "INIT") {
    const mission = engine.initialize(pairs);
    return {
      lines: [
        `OK INIT mission=${mission.missionId} security=${mission.security} ` +
          `alert_limit=${mission.alertLimit} turn_limit=${mission.turnLimit}`,
      ],
      stop: false,
    };
  }
  if (command === "DEPLOY") {
    const result = engine.deploy(pairs);
    return { lines: [formatDeploy(result.kind, result.entity)], stop: false };
  }
  if (command === "STRIKE") {
    const result = engine.strike(pairs);
    return {
      lines: [
        `OK STRIKE agent=${result.agent} target=${result.target} ` +
          `result=${result.result} silent=${result.silent} points=${result.points} ` +
          `alert=${result.alert} turn=${result.turn} status=${result.status}`,
      ],
      stop: false,
    };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(engine, pairs), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(engine, pairs), stop: false };
  }
  if (command === "ROLLBACK") {
    ensureKeys(pairs, ["steps"]);
    const steps = optionalInt(pairs, "steps", 1, 64, 1);
    const result = engine.rollback(steps);
    return {
      lines: [
        `OK ROLLBACK steps=${steps} reverted=${result.reverted} ` +
          `alert=${result.mission.alert} turn=${result.mission.turn} ` +
          `score=${engine.getRegistry().totalScore()} status=${result.mission.status}`,
      ],
      stop: false,
    };
  }
  throw new OperationError("UNKNOWN_COMMAND");
}

function run() {
  const engine = createEngine();
  const output = [];
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    try {
      const { command, pairs } = tokenize(line);
      if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(pairs).length > 0) {
          throw new ParseError("SYNTAX");
        }
        break;
      }
      const result = handleCommand(engine, command, pairs);
      for (const text of result.lines) {
        output.push(text);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      const code = error && typeof error.code === "string" ? error.code : "INTERNAL";
      output.push(`ERR ${code}`);
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { run, handleCommand, handleFilter, handleReport };
