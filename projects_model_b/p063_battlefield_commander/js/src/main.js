"use strict";

const fs = require("fs");
const { exactKeys, inRange, lexLine, optionalInt, parseInteger, validId } = require("./lexer");
const { STANCES, TERRAIN_FACTOR, UNIT_TYPES, createState } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { query } = require("./search");
const { evaluateMetrics, formatReport, formatSquad } = require("./metrics");

function packetError() {
  return { packet: undefined, ok: false };
}

function parseInit(args) {
  if (!exactKeys(args, ["terrain", "supplies", "morale"])) return packetError();
  if (!(args.terrain in TERRAIN_FACTOR)) return packetError();
  const [supplies, ok1] = optionalInt(args, "supplies", 0, 1000);
  const [morale, ok2] = optionalInt(args, "morale", 0, 100);
  if (!ok1 || !ok2) return packetError();
  return { packet: { terrain: args.terrain, supplies, morale }, ok: true };
}

function parseRegister(args) {
  if (!exactKeys(args, ["id", "type", "strength", "sector", "stance"])) return packetError();
  if (!validId(args.id) || !UNIT_TYPES.includes(args.type) || !STANCES.includes(args.stance)) {
    return packetError();
  }
  const [strength, ok1] = optionalInt(args, "strength", 1, 1000);
  const [sector, ok2] = optionalInt(args, "sector", 1, 9);
  if (!ok1 || !ok2) return packetError();
  return { packet: { sid: args.id, unit: args.type, strength, sector,
    stance: args.stance }, ok: true };
}

function parseUpdate(args) {
  if (!exactKeys(args, ["id"], ["strength", "sector", "stance"])) return packetError();
  if (!validId(args.id)) return packetError();
  if ("stance" in args && !STANCES.includes(args.stance)) return packetError();
  const changes = {};
  const [strength, ok1] = optionalInt(args, "strength", 1, 1000);
  const [sector, ok2] = optionalInt(args, "sector", 1, 9);
  if (!ok1 || !ok2) return packetError();
  if (strength !== undefined) changes.strength = strength;
  if (sector !== undefined) changes.sector = sector;
  if ("stance" in args) changes.stance = args.stance;
  if (Object.keys(changes).length === 0) return packetError();
  return { packet: { sid: args.id, changes }, ok: true };
}

function parseFilter(args) {
  const allowed = ["type", "stance", "sector", "min_strength", "max_strength", "sort", "top"];
  if (!exactKeys(args, [], allowed)) return packetError();
  if ("type" in args && !UNIT_TYPES.includes(args.type)) return packetError();
  if ("stance" in args && !STANCES.includes(args.stance)) return packetError();
  const [sector, ok1] = optionalInt(args, "sector", 1, 9);
  const [low, ok2] = optionalInt(args, "min_strength", 0, 1000);
  const [high, ok3] = optionalInt(args, "max_strength", 0, 1000);
  const [top, ok4] = optionalInt(args, "top", 1, 50);
  if (!ok1 || !ok2 || !ok3 || !ok4) return packetError();
  if (low !== undefined && high !== undefined && low > high) return packetError();
  const mode = args.sort || "score";
  if (!["name", "strength", "score"].includes(mode)) return packetError();
  const filters = {};
  if ("type" in args) filters.type = args.type;
  if ("stance" in args) filters.stance = args.stance;
  if (sector !== undefined) filters.sector = sector;
  if (low !== undefined) filters.min_strength = low;
  if (high !== undefined) filters.max_strength = high;
  return { packet: { filters, mode, top }, ok: true };
}

function handleCommand(context, line) {
  const lexed = lexLine(line);
  if (!lexed.ok) return { lines: [`ERR ${lexed.code}`], stop: false };
  const { cmd, args } = lexed;
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(args).length > 0) return { lines: ["ERR ARG"], stop: false };
    return { lines: [], stop: true };
  }
  if (cmd === "INIT") {
    const parsed = parseInit(args);
    if (!parsed.ok) return { lines: ["ERR ARG"], stop: false };
    const p = parsed.packet;
    context.ops.initialize(p.terrain, p.supplies, p.morale);
    return { lines: [`OK INIT terrain=${p.terrain} supplies=${p.supplies} morale=${p.morale}`],
      stop: false };
  }
  if (!["REGISTER", "UPDATE", "ENGAGE", "ROLLBACK", "FILTER", "REPORT"].includes(cmd)) {
    return { lines: ["ERR UNKNOWN"], stop: false };
  }
  if (!context.state.initialized) return { lines: ["ERR STATE"], stop: false };

  if (cmd === "REGISTER") {
    const parsed = parseRegister(args);
    if (!parsed.ok) return { lines: ["ERR ARG"], stop: false };
    const p = parsed.packet;
    const result = context.ops.register(p.sid, p.unit, p.strength, p.sector, p.stance);
    if (!result.ok) return { lines: [`ERR ${result.code}`], stop: false };
    const d = result.data;
    return { lines: [`OK REGISTER id=${d.id} type=${d.type} strength=${d.strength} ` +
      `sector=${d.sector} stance=${d.stance} total=${d.total}`], stop: false };
  }
  if (cmd === "UPDATE") {
    const parsed = parseUpdate(args);
    if (!parsed.ok) return { lines: ["ERR ARG"], stop: false };
    const p = parsed.packet;
    const result = context.ops.update(p.sid, p.changes);
    if (!result.ok) return { lines: [`ERR ${result.code}`], stop: false };
    const d = result.data;
    return { lines: [`OK UPDATE id=${d.id} strength=${d.strength} sector=${d.sector} ` +
      `stance=${d.stance} total=${d.total}`], stop: false };
  }
  if (cmd === "ENGAGE") {
    if (!exactKeys(args, ["sector", "enemy"])) return { lines: ["ERR ARG"], stop: false };
    const [sector, ok1] = optionalInt(args, "sector", 1, 9);
    const [enemy, ok2] = optionalInt(args, "enemy", 1, 1000);
    if (!ok1 || !ok2) return { lines: ["ERR ARG"], stop: false };
    const result = context.ops.engage(sector, enemy);
    if (!result.ok) return { lines: [`ERR ${result.code}`], stop: false };
    const d = result.data;
    return { lines: [`OK ENGAGE sector=${d.sector} enemy=${d.enemy} result=${d.result} ` +
      `force=${d.force} enemy_power=${d.enemy_power} casualties=${d.casualties} ` +
      `routed=${d.routed} supplies=${d.supplies} morale=${d.morale} battles=${d.battles}`],
      stop: false };
  }
  if (cmd === "ROLLBACK") {
    if (!exactKeys(args, ["steps"])) return { lines: ["ERR ARG"], stop: false };
    const [steps, ok] = optionalInt(args, "steps", 1, 50);
    if (!ok) return { lines: ["ERR ARG"], stop: false };
    const result = context.ops.rollback(steps);
    if (!result.ok) return { lines: [`ERR ${result.code}`], stop: false };
    const d = result.data;
    return { lines: [`OK ROLLBACK steps=${d.steps} depth=${d.depth} total=${d.total} ` +
      `supplies=${d.supplies} morale=${d.morale}`], stop: false };
  }
  if (cmd === "FILTER") {
    const parsed = parseFilter(args);
    if (!parsed.ok) return { lines: ["ERR ARG"], stop: false };
    const p = parsed.packet;
    const rows = query(context.registry, p.filters, p.mode, p.top);
    return { lines: [`OK FILTER count=${rows.length}`].concat(rows.map(formatSquad)),
      stop: false };
  }
  if (Object.keys(args).length > 0) return { lines: ["ERR ARG"], stop: false };
  const summary = evaluateMetrics(context.state, context.registry.all());
  return { lines: [formatReport(summary)], stop: false };
}

function runCli() {
  const state = createState();
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(state, registry, journal);
  const context = { state, registry, journal, ops };
  const text = fs.readFileSync(0, "utf8");
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (!line) continue;
    const outcome = handleCommand(context, line);
    for (const output of outcome.lines) console.log(output);
    if (outcome.stop) break;
  }
  return 0;
}

if (require.main === module) process.exitCode = runCli();
module.exports = { handleCommand, runCli };
