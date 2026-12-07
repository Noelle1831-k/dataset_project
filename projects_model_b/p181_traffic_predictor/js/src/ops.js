"use strict";

const { makeSegment, predict } = require("./domain");
const { isToken, parseBounded, parseField, parseStatus } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const LIMITS = {
  length: [100, 100000],
  freeflow: [5, 120],
  capacity: [100, 10000],
  volume: [0, 50000]
};
const UPDATE_FIELDS = new Set(["volume", "capacity", "freeflow", "status"]);

function fail(code) {
  return { ok: false, code };
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let alerts = 0;

  function snapshot() {
    return { segments: registry.snapshot(), alerts };
  }

  function register(args) {
    if (args.length !== 6) {
      return fail("BAD_ARITY");
    }
    const [sid, corridor] = args;
    if (!isToken(sid) || !isToken(corridor)) {
      return fail("BAD_ID");
    }
    const nums = [];
    const keys = ["length", "freeflow", "capacity", "volume"];
    for (let i = 0; i < keys.length; i += 1) {
      const bound = LIMITS[keys[i]];
      const parsed = parseBounded(args[i + 2], bound[0], bound[1]);
      if (parsed.error) {
        return fail(parsed.error);
      }
      nums.push(parsed.value);
    }
    if (registry.lookup(sid)) {
      return fail("DUPLICATE_ID");
    }
    journal.record(snapshot());
    registry.add(makeSegment(sid, corridor, nums[0], nums[1], nums[2], nums[3]));
    return { ok: true, kind: "register", id: sid, corridor };
  }

  function update(args) {
    if (args.length !== 3) {
      return fail("BAD_ARITY");
    }
    const [sid, rawField, rawValue] = args;
    const segment = registry.lookup(sid);
    if (!segment) {
      return fail("NOT_FOUND");
    }
    const field = parseField(rawField);
    if (!field || !UPDATE_FIELDS.has(field)) {
      return fail("BAD_FIELD");
    }
    let value = null;
    if (field === "status") {
      value = parseStatus(rawValue);
      if (!value) {
        return fail("BAD_STATUS");
      }
    } else {
      const bound = LIMITS[field];
      const parsed = parseBounded(rawValue, bound[0], bound[1]);
      if (parsed.error) {
        return fail(parsed.error);
      }
      value = parsed.value;
    }
    journal.record(snapshot());
    if (field === "status") {
      segment.status = value;
    } else if (field === "volume") {
      segment.volumeVph = value;
    } else if (field === "capacity") {
      segment.capacityVph = value;
    } else {
      segment.freeflowKph = value;
    }
    return { ok: true, kind: "update", id: sid, field, value };
  }

  function forecast(sid, hour) {
    const segment = registry.lookup(sid);
    if (!segment) {
      return fail("NOT_FOUND");
    }
    if (segment.status === "CLOSED") {
      return fail("SEGMENT_CLOSED");
    }
    const result = predict(segment, hour);
    if (result.alert) {
      journal.record(snapshot());
      alerts += 1;
    }
    return { ok: true, kind: "predict", segment, hour, forecast: result };
  }

  function rollback(steps) {
    const outcome = journal.rollback(steps);
    if (steps > 0 && outcome.count === 0) {
      return fail("NO_HISTORY");
    }
    if (outcome.count > 0) {
      registry.restore(outcome.target.segments);
      alerts = outcome.target.alerts;
    }
    return { ok: true, kind: "rollback", requested: steps, restored: outcome.count };
  }

  function getAlerts() {
    return alerts;
  }

  return { registry, journal, register, update, forecast, rollback, getAlerts };
}

module.exports = { createOperationEngine };
