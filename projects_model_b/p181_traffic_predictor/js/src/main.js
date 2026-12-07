"use strict";

const fs = require("fs");
const { isToken, lexLine, parseBounded } = require("./lexer");
const {
  evaluateMetrics, formatFilter, formatLeaderboard, formatReport
} = require("./metrics");
const { createOperationEngine } = require("./ops");
const search = require("./search");

function error(code) {
  return { lines: [`ERR ${code}`], stop: false };
}

function handleCommand(engine, command, args) {
  if (command === "REGISTER") {
    const result = engine.register(args);
    return result.ok
      ? { lines: [`OK REGISTER id=${result.id} corridor=${result.corridor}`], stop: false }
      : error(result.code);
  }
  if (command === "UPDATE") {
    const result = engine.update(args);
    return result.ok
      ? { lines: [`OK UPDATE id=${result.id} field=${result.field} value=${result.value}`],
          stop: false }
      : error(result.code);
  }
  if (command === "PREDICT") {
    if (args.length !== 2) {
      return error("BAD_ARITY");
    }
    if (!isToken(args[0])) {
      return error("BAD_ID");
    }
    const hour = parseBounded(args[1], 0, 23);
    if (hour.error) {
      return error(hour.error);
    }
    const result = engine.forecast(args[0], hour.value);
    if (!result.ok) {
      return error(result.code);
    }
    const segment = result.segment;
    const f = result.forecast;
    return { stop: false, lines: [`PREDICT id=${segment.sid} hour=${hour.value}`
      + ` speed_kph=${f.speed} travel_sec=${f.travel} delay_sec=${f.delay}`
      + ` demand_vph=${f.demand} level=${f.level} alert=${f.alert}`] };
  }
  if (command === "FILTER") {
    if (args.length !== 3) {
      return error("BAD_ARITY");
    }
    if (!isToken(args[0])) {
      return error("BAD_ID");
    }
    const hour = parseBounded(args[1], 0, 23);
    if (hour.error) {
      return error(hour.error);
    }
    const bound = parseBounded(args[2], 0, 100000);
    if (bound.error) {
      return error(bound.error);
    }
    const rows = search.filterCorridor(engine.registry, args[0], hour.value, bound.value);
    return { lines: [formatFilter(args[0], hour.value, bound.value, rows)], stop: false };
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 2) {
      return error("BAD_ARITY");
    }
    const hour = parseBounded(args[0], 0, 23);
    if (hour.error) {
      return error(hour.error);
    }
    const limit = parseBounded(args[1], 1, 50);
    if (limit.error) {
      return error(limit.error);
    }
    const board = search.leaderboard(engine.registry, hour.value, limit.value);
    return { lines: formatLeaderboard(hour.value, limit.value, board.rows, board.total),
      stop: false };
  }
  if (command === "REPORT") {
    if (args.length !== 1) {
      return error("BAD_ARITY");
    }
    const hour = parseBounded(args[0], 0, 23);
    if (hour.error) {
      return error(hour.error);
    }
    const stats = evaluateMetrics(engine.registry, hour.value, engine.getAlerts());
    return { lines: [formatReport(hour.value, stats)], stop: false };
  }
  if (command === "ROLLBACK") {
    if (args.length !== 1) {
      return error("BAD_ARITY");
    }
    const steps = parseBounded(args[0], 0, 1000);
    if (steps.error) {
      return error(steps.error);
    }
    const result = engine.rollback(steps.value);
    if (!result.ok) {
      return error(result.code);
    }
    return { lines: [`ROLLBACK requested=${result.requested} restored=${result.restored}`],
      stop: false };
  }
  return error("UNKNOWN_COMMAND");
}

function main() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r\n|\n|\r/);
  for (let i = 0; i < rows.length; i += 1) {
    const parsed = lexLine(rows[i]);
    if (!parsed) {
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      break;
    }
    const result = handleCommand(engine, parsed.command, parsed.args);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) {
      break;
    }
  }
}

if (require.main === module) {
  main();
}

module.exports = { handleCommand, main };
