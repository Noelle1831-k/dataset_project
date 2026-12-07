"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

const REGISTER_KEYS = ["id", "mode", "distance_m", "base_min", "traffic_bps", "wait_min"];
const UPDATE_KEYS = REGISTER_KEYS.slice();
const FILTER_KEYS = ["mode", "status", "min_distance_m", "max_distance_m",
  "sort", "order", "limit"];

function failure(error) {
  return { ok: false, error };
}

function success(lines) {
  return { ok: true, lines };
}

function createOperationEngine(registry, journal) {
  const searchEngine = search.createSearch();

  function lookup(fields) {
    const idResult = lexer.parseId(fields.id);
    if (!idResult.ok) {
      return { ok: false, error: idResult.error };
    }
    const trip = registry.get(idResult.value);
    if (trip === undefined) {
      return { ok: false, error: "ERR NOT_FOUND id=" + idResult.value };
    }
    return { ok: true, trip };
  }

  function register(fields) {
    let error = lexer.checkAllowed(fields, REGISTER_KEYS);
    if (error !== null) {
      return failure(error);
    }
    error = lexer.requireFields(fields, REGISTER_KEYS);
    if (error !== null) {
      return failure(error);
    }
    const idResult = lexer.parseId(fields.id);
    if (!idResult.ok) {
      return failure(idResult.error);
    }
    const modeResult = lexer.parseEnum(fields.mode, domain.MODE_NAMES, "mode");
    if (!modeResult.ok) {
      return failure(modeResult.error);
    }
    const distance = lexer.parseInteger(fields.distance_m, "distance_m", 0, 1000000);
    if (!distance.ok) {
      return failure(distance.error);
    }
    const base = lexer.parseInteger(fields.base_min, "base_min", 0, 1440);
    if (!base.ok) {
      return failure(base.error);
    }
    const traffic = lexer.parseInteger(fields.traffic_bps, "traffic_bps", 0, 10000);
    if (!traffic.ok) {
      return failure(traffic.error);
    }
    const wait = lexer.parseInteger(fields.wait_min, "wait_min", 0, 1440);
    if (!wait.ok) {
      return failure(wait.error);
    }
    if (registry.get(idResult.value) !== undefined) {
      return failure("ERR CONFLICT id=" + idResult.value + " reason=exists");
    }
    journal.recordAbsent(idResult.value);
    const trip = domain.createTrip(idResult.value, modeResult.value, distance.value,
      base.value, traffic.value, wait.value);
    registry.put(trip);
    return success(["OK REGISTER id=" + trip.tid + " status=planned estimate_min="
      + trip.estimateMin]);
  }

  function update(fields) {
    let error = lexer.checkAllowed(fields, UPDATE_KEYS);
    if (error !== null) {
      return failure(error);
    }
    error = lexer.requireFields(fields, ["id"]);
    if (error !== null) {
      return failure(error);
    }
    const found = lookup(fields);
    if (!found.ok) {
      return failure(found.error);
    }
    const trip = found.trip;
    if (trip.status === domain.STATUS_DONE) {
      return failure("ERR CONFLICT id=" + trip.tid + " reason=completed");
    }
    if (Object.keys(fields).length === 1) {
      return failure("ERR ARG key=field");
    }
    const changes = {};
    if (Object.prototype.hasOwnProperty.call(fields, "mode")) {
      const modeResult = lexer.parseEnum(fields.mode, domain.MODE_NAMES, "mode");
      if (!modeResult.ok) {
        return failure(modeResult.error);
      }
      changes.mode = modeResult.value;
    }
    const numeric = [["distance_m", "distanceM", 1000000], ["base_min", "baseMin", 1440],
      ["traffic_bps", "trafficBps", 10000], ["wait_min", "waitMin", 1440]];
    for (const [key, property, high] of numeric) {
      if (Object.prototype.hasOwnProperty.call(fields, key)) {
        const parsed = lexer.parseInteger(fields[key], key, 0, high);
        if (!parsed.ok) {
          return failure(parsed.error);
        }
        changes[property] = parsed.value;
      }
    }
    journal.recordBefore(trip);
    Object.assign(trip, changes);
    domain.refreshEstimate(trip);
    return success(["OK UPDATE id=" + trip.tid + " estimate_min=" + trip.estimateMin]);
  }

  function start(fields) {
    let error = lexer.checkAllowed(fields, ["id"]);
    if (error !== null) {
      return failure(error);
    }
    error = lexer.requireFields(fields, ["id"]);
    if (error !== null) {
      return failure(error);
    }
    const found = lookup(fields);
    if (!found.ok) {
      return failure(found.error);
    }
    const trip = found.trip;
    if (trip.status !== domain.STATUS_PLANNED) {
      return failure("ERR CONFLICT id=" + trip.tid + " reason=state");
    }
    journal.recordBefore(trip);
    trip.status = domain.STATUS_ACTIVE;
    return success(["OK START id=" + trip.tid + " status=active estimate_min="
      + trip.estimateMin]);
  }

  function complete(fields) {
    let error = lexer.checkAllowed(fields, ["id", "actual_min"]);
    if (error !== null) {
      return failure(error);
    }
    error = lexer.requireFields(fields, ["id", "actual_min"]);
    if (error !== null) {
      return failure(error);
    }
    const found = lookup(fields);
    if (!found.ok) {
      return failure(found.error);
    }
    const trip = found.trip;
    if (trip.status !== domain.STATUS_ACTIVE) {
      return failure("ERR CONFLICT id=" + trip.tid + " reason=not_active");
    }
    const parsed = lexer.parseInteger(fields.actual_min, "actual_min", 0, 10000);
    if (!parsed.ok) {
      return failure(parsed.error);
    }
    journal.recordBefore(trip);
    trip.actualMin = parsed.value;
    trip.status = domain.STATUS_DONE;
    const delta = trip.actualMin - trip.estimateMin;
    const lines = ["OK COMPLETE id=" + trip.tid + " status=done actual_min="
      + trip.actualMin + " delta_min=" + delta];
    if (domain.isLate(trip)) {
      lines.push("ALERT id=" + trip.tid + " late_min=" + domain.lateMinutes(trip));
    }
    return success(lines);
  }

  function remove(fields) {
    let error = lexer.checkAllowed(fields, ["id"]);
    if (error !== null) {
      return failure(error);
    }
    error = lexer.requireFields(fields, ["id"]);
    if (error !== null) {
      return failure(error);
    }
    const found = lookup(fields);
    if (!found.ok) {
      return failure(found.error);
    }
    journal.recordBefore(found.trip);
    registry.remove(found.trip.tid);
    return success(["OK REMOVE id=" + found.trip.tid]);
  }

  function filter(fields) {
    let error = lexer.checkAllowed(fields, FILTER_KEYS);
    if (error !== null) {
      return failure(error);
    }
    let mode = null;
    let status = null;
    let low = 0;
    let high = 1000000;
    let sortKey = "id";
    let order = "asc";
    let limit = 0;
    if (Object.prototype.hasOwnProperty.call(fields, "mode")) {
      const parsed = lexer.parseEnum(fields.mode, domain.MODE_NAMES, "mode");
      if (!parsed.ok) {
        return failure(parsed.error);
      }
      mode = parsed.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "status")) {
      const parsed = lexer.parseEnum(fields.status, domain.STATUS_NAMES, "status");
      if (!parsed.ok) {
        return failure(parsed.error);
      }
      status = parsed.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "min_distance_m")) {
      const parsed = lexer.parseInteger(fields.min_distance_m, "min_distance_m", 0, 1000000);
      if (!parsed.ok) {
        return failure(parsed.error);
      }
      low = parsed.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "max_distance_m")) {
      const parsed = lexer.parseInteger(fields.max_distance_m, "max_distance_m", 0, 1000000);
      if (!parsed.ok) {
        return failure(parsed.error);
      }
      high = parsed.value;
    }
    if (low > high) {
      return failure("ERR RANGE key=distance_range");
    }
    if (Object.prototype.hasOwnProperty.call(fields, "sort")) {
      const parsed = lexer.parseEnum(fields.sort, ["id", "distance", "estimate", "actual"], "sort");
      if (!parsed.ok) {
        return failure(parsed.error);
      }
      sortKey = parsed.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "order")) {
      const parsed = lexer.parseEnum(fields.order, ["asc", "desc"], "order");
      if (!parsed.ok) {
        return failure(parsed.error);
      }
      order = parsed.value;
    }
    if (Object.prototype.hasOwnProperty.call(fields, "limit")) {
      const parsed = lexer.parseInteger(fields.limit, "limit", 1, 100);
      if (!parsed.ok) {
        return failure(parsed.error);
      }
      limit = parsed.value;
    }
    const rows = searchEngine.selectTrips(registry.allTrips(),
      { mode, status, low, high, sortKey, order, limit });
    const lines = ["FILTER count=" + rows.length];
    for (const trip of rows) {
      lines.push(metrics.formatTrip(trip));
    }
    return success(lines);
  }

  function report(fields) {
    const keys = Object.keys(fields);
    if (keys.length > 0) {
      return failure("ERR ARG key=" + keys[0]);
    }
    return success([metrics.formatReport(metrics.evaluateMetrics(registry))]);
  }

  function rollback(fields) {
    let error = lexer.checkAllowed(fields, ["steps"]);
    if (error !== null) {
      return failure(error);
    }
    error = lexer.requireFields(fields, ["steps"]);
    if (error !== null) {
      return failure(error);
    }
    const parsed = lexer.parseInteger(fields.steps, "steps", 1, 1000);
    if (!parsed.ok) {
      return failure(parsed.error);
    }
    if (journal.depth() === 0) {
      return failure("ERR EMPTY what=journal");
    }
    const restored = journal.rollback(registry, parsed.value);
    return success(["OK ROLLBACK steps=" + parsed.value + " restored=" + restored]);
  }

  return { register, update, start, complete, remove, filter, report, rollback };
}

module.exports = { createOperationEngine };
