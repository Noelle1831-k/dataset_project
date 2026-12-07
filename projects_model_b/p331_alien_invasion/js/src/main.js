"use strict";
// Command router and stdin -> stdout process boundary.
const fs = require("fs");
const { tokenize, checkKeys, parseIntStrict, requireArg } = require("./lexer");
const { TYPES, WEAPONS, normalizeSector } = require("./domain");
const { createOps, initialize, deploy, strike, rollback } = require("./ops");
const { topThreats } = require("./search");
const { renderReport } = require("./metrics");

const KEYS = {
  INIT: ["base", "difficulty"], DEPLOY: ["sector", "type", "power"],
  STRIKE: ["id", "weapon"], ROLLBACK: ["steps"],
  FILTER: ["sector", "type", "status", "min_power", "max_power", "top"],
  REPORT: [], EXIT: [],
};
const BASE_RE = /^[a-z0-9_]{1,16}$/;

function deployCommand(ops, args) {
  const sectorRaw = requireArg(args, "sector");
  if (sectorRaw.error) return [sectorRaw.error];
  const kind = requireArg(args, "type");
  if (kind.error) return [kind.error];
  const powerRaw = requireArg(args, "power");
  if (powerRaw.error) return [powerRaw.error];
  const sector = normalizeSector(sectorRaw.value);
  if (!sector || !Object.prototype.hasOwnProperty.call(TYPES, kind.value)) {
    return [`ERR BAD_ARG key=${sector ? "type" : "sector"}`];
  }
  const power = parseIntStrict(powerRaw.value, "power", 1, 999);
  if (power.error) return [power.error];
  const result = deploy(ops, sector, kind.value, power.value);
  const alien = result.alien;
  return [`OK DEPLOY id=${alien.ident} sector=${sector} type=${kind.value} power=${power.value} hp=${alien.maxHp} max_hp=${alien.maxHp} revision=${result.revision}`];
}

function strikeCommand(ops, args) {
  const identRaw = requireArg(args, "id");
  if (identRaw.error) return [identRaw.error];
  const weapon = requireArg(args, "weapon");
  if (weapon.error) return [weapon.error];
  const ident = parseIntStrict(identRaw.value, "id", 1, 2147483647);
  if (ident.error) return [ident.error];
  if (!Object.prototype.hasOwnProperty.call(WEAPONS, weapon.value)) return ["ERR BAD_ARG key=weapon"];
  const result = strike(ops, ident.value, weapon.value);
  if (!result.ok) return [result.error];
  const alien = result.alien;
  return [`OK STRIKE id=${ident.value} weapon=${weapon.value} damage=${result.damage} hp=${alien.hp} status=${alien.status} score_gain=${result.gain} total_score=${result.total} revision=${result.revision}`];
}

function filterCommand(ops, args) {
  let sector = null;
  if (args.sector !== undefined) {
    sector = normalizeSector(args.sector);
    if (!sector) return ["ERR BAD_ARG key=sector"];
  }
  const kind = args.type === undefined ? null : args.type;
  if (kind !== null && !Object.prototype.hasOwnProperty.call(TYPES, kind)) return ["ERR BAD_ARG key=type"];
  const status = args.status === undefined ? null : args.status;
  if (status !== null && status !== "active" && status !== "down") return ["ERR BAD_ARG key=status"];
  const low = parseIntStrict(args.min_power || "0", "min_power", 0, 999);
  if (low.error) return [low.error];
  const high = parseIntStrict(args.max_power || "999", "max_power", 0, 999);
  if (high.error) return [high.error];
  const top = parseIntStrict(args.top || "10", "top", 1, 100);
  if (top.error) return [top.error];
  if (low.value > high.value) return ["ERR BAD_ARG key=min_power"];
  const result = topThreats(ops.state.registry,
    { sector, kind, status, minPower: low.value, maxPower: high.value, top: top.value });
  const lines = [`FILTER matched=${result.matched} shown=${result.chosen.length}`];
  for (const alien of result.chosen) {
    lines.push(`CONTACT id=${alien.ident} sector=${alien.sector} type=${alien.kind} power=${alien.power} hp=${alien.hp} status=${alien.status}`);
  }
  return lines;
}

function dispatch(ops, command) {
  const name = command.cmd;
  if (!Object.prototype.hasOwnProperty.call(KEYS, name)) return { lines: ["ERR UNKNOWN_CMD"], stop: false };
  const bad = checkKeys(command, KEYS[name]);
  if (bad) return { lines: [bad], stop: false };
  if (name === "EXIT") return { lines: [`OK EXIT revision=${ops.state.revision}`], stop: true };
  if (name === "INIT") {
    const base = requireArg(command.args, "base");
    if (base.error) return { lines: [base.error], stop: false };
    const difficulty = parseIntStrict(command.args.difficulty || "", "difficulty", 1, 5);
    if (difficulty.error) return { lines: [difficulty.error], stop: false };
    const normalized = base.value.toLowerCase();
    if (!BASE_RE.test(normalized)) return { lines: ["ERR BAD_ARG key=base"], stop: false };
    initialize(ops, normalized, difficulty.value);
    return { lines: [`OK INIT base=${normalized} difficulty=${difficulty.value} revision=0`], stop: false };
  }
  if (!ops.state.initialized) return { lines: ["ERR NO_INIT"], stop: false };
  if (name === "DEPLOY") return { lines: deployCommand(ops, command.args), stop: false };
  if (name === "STRIKE") return { lines: strikeCommand(ops, command.args), stop: false };
  if (name === "ROLLBACK") {
    const steps = parseIntStrict(command.args.steps || "", "steps", 1, 10000);
    if (steps.error) return { lines: [steps.error], stop: false };
    const result = rollback(ops, steps.value);
    if (!result.ok) return { lines: [result.error], stop: false };
    return { lines: [`OK ROLLBACK steps=${steps.value} revision=${result.revision} active=${result.active} total=${result.total} score=${result.score}`], stop: false };
  }
  if (name === "FILTER") return { lines: filterCommand(ops, command.args), stop: false };
  return { lines: renderReport(ops.state), stop: false };
}

function main() {
  const ops = createOps();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const raw of lines) {
    const parsed = tokenize(raw);
    if (!parsed) continue;
    if (parsed.error) { console.log(parsed.error); continue; }
    const result = dispatch(ops, parsed);
    for (const line of result.lines) console.log(line);
    if (result.stop) break;
  }
}

main();
