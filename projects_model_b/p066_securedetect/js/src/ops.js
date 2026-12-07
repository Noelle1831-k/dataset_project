"use strict";

const { LexError, checkArgs, parseInteger, parseId } = require("./lexer");
const { buildThreat, withUpdate, canonicalRow, scoreOf, alertsOf } = require("./domain");
const { applyFilter, leaderboard } = require("./search");
const { renderReport } = require("./metrics");

const REGISTER_KEYS = ["id", "category", "severity", "confidence", "source", "status"];

function cmdRegister(registry, journal, args) {
  checkArgs(args, REGISTER_KEYS, REGISTER_KEYS.slice(0, 5));
  const threat = buildThreat(args);
  if (Object.prototype.hasOwnProperty.call(registry.records, threat.ident)) {
    throw new LexError("DUPLICATE");
  }
  journal.record(registry);
  registry.add(threat);
  return [`OK REGISTER id=${threat.ident} score=${scoreOf(threat)} alert=${alertsOf(threat) ? 1 : 0}`];
}

function cmdUpdate(registry, journal, args) {
  checkArgs(args, ["id", "field", "value"], ["id", "field", "value"]);
  const ident = parseId(args.id);
  const field = args.field.toLowerCase();
  const old = registry.get(ident);
  const updated = withUpdate(old, field, args.value);
  journal.record(registry);
  registry.replace(updated);
  return [`OK UPDATE id=${ident} field=${field} score=${scoreOf(updated)}`];
}

function cmdRemove(registry, journal, args) {
  checkArgs(args, ["id"], ["id"]);
  const ident = parseId(args.id);
  registry.get(ident);
  journal.record(registry);
  registry.remove(ident);
  return [`OK REMOVE id=${ident} revision=${registry.revision}`];
}

function cmdInspect(registry, journal, args) {
  checkArgs(args, ["id"], ["id"]);
  const threat = registry.get(parseId(args.id));
  return [`RECORD ${canonicalRow(threat)} revision=${registry.revision}`];
}

function cmdFilter(registry, journal, args) {
  const rows = applyFilter(registry, args);
  const lines = [`COUNT ${rows.length}`];
  for (const threat of rows) {
    lines.push(`ROW ${canonicalRow(threat)}`);
  }
  return lines;
}

function cmdLeaderboard(registry, journal, args) {
  const result = leaderboard(registry, args);
  const lines = [`LEADERBOARD ${result.limit}`];
  for (let index = 0; index < result.ranked.length; index += 1) {
    const threat = result.ranked[index];
    lines.push(`RANK ${index + 1} id=${threat.ident} score=${scoreOf(threat)}`);
  }
  return lines;
}

function cmdReport(registry, journal, args) {
  return [renderReport(registry)];
}

function cmdRollback(registry, journal, args) {
  checkArgs(args, ["steps"], ["steps"]);
  const steps = parseInteger(args.steps, 0, 1000);
  const restored = journal.rollback(registry, steps);
  return [`OK ROLLBACK restored=${restored} revision=${registry.revision}`];
}

const HANDLERS = {
  REGISTER: cmdRegister,
  UPDATE: cmdUpdate,
  REMOVE: cmdRemove,
  INSPECT: cmdInspect,
  FILTER: cmdFilter,
  LEADERBOARD: cmdLeaderboard,
  REPORT: cmdReport,
  ROLLBACK: cmdRollback,
};

function dispatch(registry, journal, command, args) {
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, command)) {
    throw new LexError("SYNTAX");
  }
  return HANDLERS[command](registry, journal, args);
}

module.exports = { dispatch };
