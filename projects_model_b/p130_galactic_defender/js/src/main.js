"use strict";

const fs = require("fs");
const { LexError, parseId, parseInteger, requireKeys, splitLine } = require("./lexer");
const { createEngine } = require("./ops");
const { rankPilots } = require("./search");
const { computeStats, formatRankRow, formatStats } = require("./metrics");

function createApplication() {
  const engine = createEngine();

  function ready() {
    if (!engine.registry.initialized) throw new LexError("NOT_READY");
  }

  function inspect(fields) {
    ready();
    const keys = Object.keys(fields);
    if (keys.length === 1 && keys[0] === "pilot") {
      const ident = parseId(fields.pilot);
      const pilot = engine.registry.pilot(ident);
      if (pilot === null) throw new LexError("NOT_FOUND");
      return [
        `PILOT id=${ident} ship=${pilot.ship} hull=${pilot.hull} ` +
        `max_hull=${pilot.maxHull} status=${pilot.status} ` +
        `kills=${pilot.kills} score=${pilot.score} shots=${pilot.shots}`,
      ];
    }
    if (keys.length === 1 && keys[0] === "sector") {
      const ident = parseId(fields.sector);
      const sector = engine.registry.sector(ident);
      if (sector === null) throw new LexError("NOT_FOUND");
      return [
        `SECTOR id=${ident} threat=${sector.threat} ` +
        `integrity=${sector.integrity} max_integrity=${sector.maxIntegrity} ` +
        `reward=${sector.reward} status=${sector.status} ` +
        `visits=${sector.visits} damage=${sector.damage}`,
      ];
    }
    throw new LexError("BAD_ARG");
  }

  function rank(fields) {
    ready();
    requireKeys(fields, ["metric", "limit"]);
    const metric = fields.metric.toLowerCase();
    if (!["score", "kills", "hull"].includes(metric)) throw new LexError("BAD_ARG");
    const limit = parseInteger(fields.limit, 1, 10);
    const reg = engine.registry;
    const ranked = rankPilots(Object.values(reg.pilots), metric, limit);
    const lines = [`RANK metric=${metric} count=${ranked.length}`];
    ranked.forEach((pilot, index) => lines.push(formatRankRow(index + 1, pilot, metric)));
    lines.push(formatStats(computeStats(
      Object.values(reg.pilots), Object.values(reg.sectors), engine.journal.depth(),
    )));
    return lines;
  }

  function rollback(fields) {
    ready();
    requireKeys(fields, ["steps"]);
    const steps = parseInteger(fields.steps, 1, 12);
    const restored = engine.journal.rollback(engine.registry, steps);
    return [`OK ROLLBACK steps=${steps} depth=${engine.journal.depth()} restored=${restored}`];
  }

  function route(command, fields) {
    const table = {
      INIT: engine.initialize,
      REGISTER: engine.register,
      SCAN: engine.scan,
      ENGAGE: engine.engage,
      ROLLBACK: rollback,
      INSPECT: inspect,
      RANK: rank,
    };
    const handler = table[command];
    if (handler === undefined) throw new LexError("UNKNOWN_CMD");
    return handler(fields);
  }

  function handle(line) {
    try {
      const parsed = splitLine(line);
      if (parsed === null) return { ok: true, lines: [], stop: false };
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.fields).length !== 0) throw new LexError("BAD_ARG");
        return { ok: true, lines: ["OK BYE"], stop: true };
      }
      return { ok: true, lines: route(parsed.command, parsed.fields), stop: false };
    } catch (error) {
      if (error instanceof LexError) {
        return { ok: false, lines: [`ERR ${error.code}`], stop: false };
      }
      return { ok: false, lines: ["ERR INTERNAL"], stop: false };
    }
  }

  return { engine, handle };
}

function main() {
  const app = createApplication();
  const source = fs.readFileSync(0, "utf8");
  const output = [];
  for (const line of source.split(/\r?\n/)) {
    const result = app.handle(line);
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

module.exports = { createApplication, main };
if (require.main === module) main();
