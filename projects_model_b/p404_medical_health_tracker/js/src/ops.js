"use strict";

const { validateKeys, isIdentifier, decodeInt } = require("./lexer");
const {
  ERR, SEX_VALUES, MAX_USERS, metricBounds, checkMetric, createUser,
  addRecord, latestRecord,
} = require("./domain");
const { buildReport } = require("./metrics");
const { filterRows, leaderboardRows } = require("./search");

function createOperationEngine(registry, journal) {
  const handlers = {
    REGISTER: register,
    LOG: log,
    UPDATE: update,
    REMOVE: remove,
    FILTER: filter,
    LEADERBOARD: leaderboard,
    REPORT: report,
    ROLLBACK: rollback,
  };

  function handle(parsed) {
    const handler = handlers[parsed.command];
    if (handler === undefined) {
      return { ok: false, lines: [ERR.syntax] };
    }
    const lines = handler(parsed.fields);
    return { ok: !lines[0].startsWith("ERR "), lines };
  }

  function register(fields) {
    let err = validateKeys(fields, ["id", "name", "age", "sex"]);
    if (err !== null) {
      return [err];
    }
    const uid = fields.id;
    if (!isIdentifier(uid, 16) || !isIdentifier(fields.name, 24)) {
      return [ERR.arg];
    }
    const age = decodeInt(fields.age);
    if (age === null) {
      return [ERR.syntax];
    }
    if (age < 0 || age > 120) {
      return [ERR.range];
    }
    if (!SEX_VALUES.includes(fields.sex)) {
      return [ERR.arg];
    }
    if (registry.has(uid)) {
      return [ERR.exists];
    }
    if (registry.count() >= MAX_USERS) {
      return [ERR.full];
    }
    registry.add(createUser(uid, fields.name, age, fields.sex));
    journal.capture();
    return ["OK REGISTER id=" + uid];
  }

  function log(fields) {
    let err = validateKeys(fields, ["id", "metric", "value"]);
    if (err !== null) {
      return [err];
    }
    if (!isIdentifier(fields.id, 16)) {
      return [ERR.arg];
    }
    const value = decodeInt(fields.value);
    if (value === null) {
      return [ERR.syntax];
    }
    err = checkMetric(fields.metric, value);
    if (err !== null) {
      return [err];
    }
    const user = registry.get(fields.id);
    if (user === undefined) {
      return [ERR.notFound];
    }
    const added = addRecord(user, fields.metric, value);
    if (added !== null) {
      return [added];
    }
    journal.capture();
    return ["OK LOG id=" + fields.id + " metric=" + fields.metric + " value=" + value];
  }

  function update(fields) {
    let err = validateKeys(fields, ["id", "metric", "value"]);
    if (err !== null) {
      return [err];
    }
    if (!isIdentifier(fields.id, 16)) {
      return [ERR.arg];
    }
    const value = decodeInt(fields.value);
    if (value === null) {
      return [ERR.syntax];
    }
    err = checkMetric(fields.metric, value);
    if (err !== null) {
      return [err];
    }
    const user = registry.get(fields.id);
    if (user === undefined) {
      return [ERR.notFound];
    }
    const record = latestRecord(user, fields.metric);
    if (record === undefined) {
      return [ERR.noRecord];
    }
    record.value = value;
    journal.capture();
    return ["OK UPDATE id=" + fields.id + " metric=" + fields.metric + " value=" + value];
  }

  function remove(fields) {
    const err = validateKeys(fields, ["id"]);
    if (err !== null) {
      return [err];
    }
    if (!isIdentifier(fields.id, 16)) {
      return [ERR.arg];
    }
    const removed = registry.remove(fields.id);
    if (removed !== null) {
      return [removed];
    }
    journal.capture();
    return ["OK REMOVE id=" + fields.id];
  }

  function filter(fields) {
    const err = validateKeys(fields, ["metric", "min", "max"], ["sort"]);
    if (err !== null) {
      return [err];
    }
    const bounds = metricBounds(fields.metric);
    if (bounds === null) {
      return [ERR.arg];
    }
    const low = decodeInt(fields.min);
    const high = decodeInt(fields.max);
    if (low === null || high === null) {
      return [ERR.syntax];
    }
    if (low < bounds[0] || high > bounds[1] || low > high) {
      return [ERR.range];
    }
    const order = fields.sort === undefined ? "asc" : fields.sort;
    if (order !== "asc" && order !== "desc") {
      return [ERR.arg];
    }
    return filterRows(registry, fields.metric, low, high, order);
  }

  function leaderboard(fields) {
    const err = validateKeys(fields, ["metric"], ["top"]);
    if (err !== null) {
      return [err];
    }
    if (metricBounds(fields.metric) === null) {
      return [ERR.arg];
    }
    const top = fields.top === undefined ? 3 : decodeInt(fields.top);
    if (top === null) {
      return [ERR.syntax];
    }
    if (top < 1 || top > 10) {
      return [ERR.range];
    }
    return leaderboardRows(registry, fields.metric, top);
  }

  function report(fields) {
    const err = validateKeys(fields, ["id"]);
    if (err !== null) {
      return [err];
    }
    if (!isIdentifier(fields.id, 16)) {
      return [ERR.arg];
    }
    const user = registry.get(fields.id);
    if (user === undefined) {
      return [ERR.notFound];
    }
    return [buildReport(user)];
  }

  function rollback(fields) {
    const err = validateKeys(fields, ["n"]);
    if (err !== null) {
      return [err];
    }
    const steps = decodeInt(fields.n);
    if (steps === null) {
      return [ERR.syntax];
    }
    if (steps < 1 || steps > 64) {
      return [ERR.range];
    }
    if (!journal.rollback(steps)) {
      return [ERR.range];
    }
    return ["OK ROLLBACK n=" + steps + " users=" + registry.count()];
  }

  return { handle };
}

module.exports = { createOperationEngine };
