"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createOperationEngine } = require("./ops");
const { createJournal } = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

function route(line, engine, registry, log) {
  const tokens = lexer.splitLine(line);
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  const pairs = lexer.parsePairs(tokens.slice(1));
  if (pairs === null) return { lines: ["ERR SYNTAX"], stop: false };
  if (command === "CREATE") {
    if (!lexer.requireKeys(pairs, ["event", "capacity"])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const capacity = lexer.parseInteger(pairs.capacity, 1, domain.MAX_CAPACITY);
    if (!lexer.validId(pairs.event) || capacity === null) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const result = engine.createEvent(pairs.event, capacity);
    if (result.code) return { lines: [result.code], stop: false };
    log.discard(pairs.event);
    log.record(pairs.event, null);
    return { lines: [`OK event=${pairs.event} capacity=${capacity}`], stop: false };
  }
  if (command === "RSVP") {
    if (!lexer.requireKeys(pairs, ["event", "guest", "status"])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (!lexer.validId(pairs.event) || !lexer.validId(pairs.guest) ||
        !lexer.validStatus(pairs.status)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const result = engine.applyRsvp(pairs.event, pairs.guest, pairs.status);
    if (result.code) return { lines: [result.code], stop: false };
    log.record(pairs.event, result.snapshot);
    return { lines: [`OK event=${pairs.event} guest=${pairs.guest} status=${pairs.status}`],
      stop: false };
  }
  if (command === "CANCEL") {
    if (!lexer.requireKeys(pairs, ["event", "guest"]) ||
        !lexer.validId(pairs.event) || !lexer.validId(pairs.guest)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const result = engine.cancelRsvp(pairs.event, pairs.guest);
    if (result.code) return { lines: [result.code], stop: false };
    log.record(pairs.event, result.snapshot);
    return { lines: [`OK event=${pairs.event} guest=${pairs.guest}`], stop: false };
  }
  if (command === "ROLLBACK") {
    if (!lexer.requireKeys(pairs, ["event", "steps"])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const steps = lexer.parseInteger(pairs.steps, 1, domain.MAX_ROLLBACK);
    if (!lexer.validId(pairs.event) || steps === null) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const result = log.rollback(registry, pairs.event, steps);
    if (result.code) return { lines: [result.code], stop: false };
    return { lines: [`OK event=${pairs.event} count=${result.count}`], stop: false };
  }
  if (command === "FILTER") {
    if (!lexer.requireKeys(pairs, ["event", "status"])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (!lexer.validId(pairs.event) || !lexer.validStatus(pairs.status)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const result = search.filterReservations(registry, pairs.event, pairs.status);
    if (result.code) return { lines: [result.code], stop: false };
    if (result.guests.length === 0) return { lines: ["OK count=0"], stop: false };
    return { lines: result.guests.map((guest) => `guest=${guest} status=${pairs.status}`),
      stop: false };
  }
  if (command === "REPORT") {
    if (!lexer.requireKeys(pairs, ["event"]) || !lexer.validId(pairs.event)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const event = registry.get(pairs.event);
    if (!event) return { lines: ["ERR NOT_FOUND"], stop: false };
    return { lines: [metrics.formatReport(metrics.eventReport(event))], stop: false };
  }
  if (command === "LEADERBOARD") {
    if (!lexer.requireKeys(pairs, [])) return { lines: ["ERR ARG"], stop: false };
    const rows = search.leaderboard(registry);
    if (rows.length === 0) return { lines: ["ERR EMPTY"], stop: false };
    return { lines: rows.map((row, index) => metrics.formatRank(index + 1, row)),
      stop: false };
  }
  return { lines: ["ERR COMMAND"], stop: false };
}

function main() {
  const engine = createOperationEngine(createRegistry());
  const log = createJournal();
  const rows = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const line of rows) {
    let result;
    try {
      result = route(line, engine, engine.registry, log);
    } catch (error) {
      result = { lines: ["ERR INTERNAL"], stop: false };
    }
    result.lines.forEach((output) => console.log(output));
    if (result.stop) break;
  }
}

main();
