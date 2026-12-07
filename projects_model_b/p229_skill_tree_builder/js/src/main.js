"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createEngine } = require("./ops");
const { createJournal } = require("./journal");
const { filterNodes, topNodes } = require("./search");
const metrics = require("./metrics");

function failure(code) {
  return { lines: ["ERR " + code], stop: false };
}

function success(lines) {
  return { lines, stop: false };
}

function handleInit(args, engine, journal) {
  if (args.length !== 1) return failure("E_SYNTAX");
  const budget = lexer.parseInteger(args[0], 0, 1000000);
  if (budget === null) return failure("E_RANGE");
  engine.init(budget);
  journal.reset(engine);
  return success([`OK INIT budget=${budget}`]);
}

function handleNode(args, engine, journal) {
  if (args.length !== 5) return failure("E_SYNTAX");
  const skillId = lexer.parseIdentifier(args[0]);
  const tier = lexer.parseInteger(args[1], 1, 5);
  const cost = lexer.parseInteger(args[2], 1, 999);
  const maxRank = lexer.parseInteger(args[3], 1, 9);
  const rawPrereq = args[4];
  const prereq = rawPrereq === "NONE" || rawPrereq === "-"
    ? null : lexer.parseIdentifier(rawPrereq);
  if (skillId === null || (prereq === null && rawPrereq !== "NONE" && rawPrereq !== "-")) {
    return failure("E_SYNTAX");
  }
  if (tier === null || cost === null || maxRank === null) return failure("E_RANGE");
  const outcome = engine.registerNode(skillId, tier, cost, maxRank, prereq);
  if (!outcome.ok) return failure(outcome.code);
  journal.record(engine);
  return success([
    `OK NODE id=${skillId} tier=${tier} cost=${cost} max=${maxRank} ` +
    `prereq=${prereq === null ? "NONE" : prereq}`,
  ]);
}

function handleRankChange(args, engine, journal, learning) {
  if (args.length !== 2) return failure("E_SYNTAX");
  const skillId = lexer.parseIdentifier(args[0]);
  const ranks = lexer.parseInteger(args[1], 1, 9);
  if (skillId === null) return failure("E_SYNTAX");
  if (ranks === null) return failure("E_RANGE");
  const outcome = learning ? engine.learn(skillId, ranks) : engine.unlearn(skillId, ranks);
  if (!outcome.ok) return failure(outcome.code);
  journal.record(engine);
  const node = engine.registry.find(skillId);
  const word = learning ? "LEARN" : "UNLEARN";
  return success([
    `OK ${word} id=${skillId} ranks=${ranks} total=${node.ranks} ` +
    `spent=${engine.registry.spentPoints()} left=${engine.remaining()}`,
  ]);
}

function handleFilter(args, engine) {
  let tierRaw = lexer.decodePair(args[1], "tier");
  let stateRaw = lexer.decodePair(args[2], "state");
  if (tierRaw === null || stateRaw === null) {
    tierRaw = lexer.decodePair(args[2], "tier");
    stateRaw = lexer.decodePair(args[1], "state");
  }
  if (tierRaw === null || stateRaw === null) return failure("E_SYNTAX");
  const tier = tierRaw === "all" ? null : lexer.parseInteger(tierRaw, 1, 5);
  const state = lexer.parseState(stateRaw);
  if (tier === null && tierRaw !== "all") return failure("E_RANGE");
  if (state === null) return failure("E_SYNTAX");
  const selected = filterNodes(engine, tier, state);
  const lines = [`OK FILTER count=${selected.length} tier=${tierRaw} state=${state}`];
  for (const node of selected) {
    lines.push(`ITEM id=${node.skillId} tier=${node.tier} cost=${node.cost} ` +
      `max=${node.maxRank} ranks=${node.ranks} status=${engine.nodeStatus(node)} ` +
      `score=${domain.scoreOf(node)}`);
  }
  return { lines, stop: false };
}

function handleQuery(args, engine) {
  if (args.length === 2 && args[0] === "NODE") {
    const skillId = lexer.parseIdentifier(args[1]);
    if (skillId === null) return failure("E_SYNTAX");
    const node = engine.registry.find(skillId);
    if (node === null) return failure("E_NOT_FOUND");
    return success(["OK " + metrics.renderNode(node, engine.nodeStatus(node), engine.missingRanks(node))]);
  }
  if (args.length === 2 && args[0] === "TOP") {
    const limit = lexer.parseInteger(args[1], 1, 1000);
    if (limit === null) return failure("E_RANGE");
    const ranked = topNodes(engine, limit);
    const lines = [`OK TOP count=${ranked.length} k=${limit}`];
    for (let i = 0; i < ranked.length; i += 1) {
      const node = ranked[i];
      lines.push(`RANK pos=${i + 1} id=${node.skillId} score=${domain.scoreOf(node)} ` +
        `ranks=${node.ranks} tier=${node.tier} cost=${node.cost}`);
    }
    return { lines, stop: false };
  }
  if (args.length === 3 && args[0] === "FILTER") return handleFilter(args, engine);
  return failure("E_SYNTAX");
}

function handleRollback(args, engine, journal) {
  if (args.length !== 1) return failure("E_SYNTAX");
  const steps = lexer.parseInteger(args[0], 1, 100000);
  if (steps === null) return failure("E_RANGE");
  const guard = journal.guard();
  if (guard !== null) return failure(guard);
  const outcome = journal.rollback(engine, steps);
  if (!outcome.ok) return failure(outcome.code);
  return success([
    `OK ROLLBACK steps=${steps} nodes=${engine.registry.totalNodes()} ` +
    `spent=${engine.registry.spentPoints()} left=${engine.remaining()}`,
  ]);
}

function handleCommand(tokens, engine, journal) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return tokens.length === 1 ? { lines: [], stop: true } : failure("E_SYNTAX");
  }
  if (command === "INIT") return handleInit(tokens.slice(1), engine, journal);
  const known = ["NODE", "LEARN", "UNLEARN", "ROLLBACK", "QUERY", "REPORT"];
  if (!known.includes(command)) return failure("E_COMMAND");
  if (!engine.isReady()) return failure("E_STATE");
  if (command === "NODE") return handleNode(tokens.slice(1), engine, journal);
  if (command === "LEARN") return handleRankChange(tokens.slice(1), engine, journal, true);
  if (command === "UNLEARN") return handleRankChange(tokens.slice(1), engine, journal, false);
  if (command === "ROLLBACK") return handleRollback(tokens.slice(1), engine, journal);
  if (command === "QUERY") return handleQuery(tokens.slice(1), engine);
  if (tokens.length !== 1) return failure("E_SYNTAX");
  return success(["OK " + metrics.renderReport(metrics.calculateReport(engine))]);
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const journal = createJournal();
  for (const rawLine of input.split("\n")) {
    const tokens = lexer.tokenize(rawLine);
    if (tokens.length === 0) continue;
    const result = handleCommand(tokens, engine, journal);
    for (const line of result.lines) process.stdout.write(line + "\n");
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { handleCommand, main };
