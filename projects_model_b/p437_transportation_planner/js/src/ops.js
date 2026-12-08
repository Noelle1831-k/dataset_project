"use strict";

const { MODES, LIMITS, SCORE_CAP, buildRoute } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { decodeInt, decodeId } = require("./lexer");

const FIELD_SPEC = { kind: "choice", options: ["dist", "dur", "cost"], code: "BAD_VALUE" };
const SORT_SPEC = { kind: "choice", options: ["score", "dist", "dur", "cost", "id"], code: "BAD_SORT" };

const ADD_SCHEMA = {
  id: { kind: "id" },
  mode: { kind: "mode" },
  dist: { kind: "int", lo: LIMITS.dist.min, hi: LIMITS.dist.max },
  dur: { kind: "int", lo: LIMITS.dur.min, hi: LIMITS.dur.max },
  cost: { kind: "int", lo: LIMITS.cost.min, hi: LIMITS.cost.max },
};

const UPDATE_SCHEMA = {
  id: { kind: "id" },
  field: FIELD_SPEC,
  value: { kind: "int", lo: LIMITS.cost.min, hi: LIMITS.cost.max },
};

const SIMPLE_ID_SCHEMA = { id: { kind: "id" } };
const ROLLBACK_SCHEMA = { n: { kind: "int", lo: 1, hi: 1000 } };
const FILTER_SCHEMA = {
  mode: { kind: "mode" },
  maxcost: { kind: "int", lo: LIMITS.cost.min, hi: LIMITS.cost.max },
  mindist: { kind: "int", lo: LIMITS.dist.min, hi: LIMITS.dist.max },
  minscore: { kind: "int", lo: 0, hi: SCORE_CAP },
  sort: SORT_SPEC,
  k: { kind: "int", lo: 1, hi: 1000 },
};
const RANK_SCHEMA = { mode: { kind: "mode" }, k: { kind: "int", lo: 1, hi: 1000 } };

function decodeChoice(raw, options, code) {
  return options.indexOf(raw) >= 0 ? { value: raw, err: null } : { value: null, err: code };
}

function decodeMode(raw) {
  return decodeChoice(raw, MODES, "UNKNOWN_MODE");
}

function decodeFields(fields, schema) {
  const values = {};
  for (const key of Object.keys(fields)) {
    const spec = schema[key];
    if (!spec) {
      return { values: null, err: "BAD_KEY" };
    }
    let out;
    if (spec.kind === "int") {
      out = decodeInt(fields[key], spec.lo, spec.hi);
    } else if (spec.kind === "id") {
      out = decodeId(fields[key]);
    } else if (spec.kind === "choice") {
      out = decodeChoice(fields[key], spec.options, spec.code);
    } else {
      out = decodeMode(fields[key]);
    }
    if (out.err) {
      return { values: null, err: out.err };
    }
    values[key] = out.value;
  }
  return { values, err: null };
}

function decodeRequest(fields, schema, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return { values: null, err: "BAD_ARG" };
    }
  }
  return decodeFields(fields, schema);
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function add(fields) {
    const parsed = decodeRequest(fields, ADD_SCHEMA, ["id", "mode", "dist", "dur", "cost"]);
    if (parsed.err) {
      return ["ERR " + parsed.err];
    }
    const values = parsed.values;
    if (registry.get(values.id) !== undefined) {
      return ["ERR DUP_ID"];
    }
    const route = buildRoute(values);
    journal.record("ADD", registry.exportState());
    registry.add(route);
    return ["OK ADD id=" + route.rid + " total=" + registry.count()];
  }

  function update(fields) {
    const parsed = decodeRequest(fields, UPDATE_SCHEMA, ["id", "field", "value"]);
    if (parsed.err) {
      return ["ERR " + parsed.err];
    }
    const values = parsed.values;
    if (registry.get(values.id) === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const bounds = LIMITS[values.field];
    if (values.value < bounds.min || values.value > bounds.max) {
      return ["ERR BAD_VALUE"];
    }
    journal.record("UPDATE", registry.exportState());
    registry.update(values.id, values.field, values.value);
    return ["OK UPDATE id=" + values.id + " field=" + values.field + " value=" + values.value];
  }

  function remove(fields) {
    const parsed = decodeRequest(fields, SIMPLE_ID_SCHEMA, ["id"]);
    if (parsed.err) {
      return ["ERR " + parsed.err];
    }
    if (registry.get(parsed.values.id) === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.record("REMOVE", registry.exportState());
    registry.remove(parsed.values.id);
    return ["OK REMOVE id=" + parsed.values.id + " remaining=" + registry.count()];
  }

  function rollback(fields) {
    const parsed = decodeRequest(fields, ROLLBACK_SCHEMA, ["n"]);
    if (parsed.err) {
      return ["ERR " + parsed.err];
    }
    const outcome = journal.undo(parsed.values.n);
    if (outcome.err) {
      return ["ERR " + outcome.err];
    }
    registry.load(outcome.state);
    return ["OK ROLLBACK restored=" + outcome.actual + " depth=" + journal.depth()];
  }

  function apply(verb, fields) {
    if (verb === "ADD") {
      return { lines: add(fields), handled: true };
    }
    if (verb === "UPDATE") {
      return { lines: update(fields), handled: true };
    }
    if (verb === "REMOVE") {
      return { lines: remove(fields), handled: true };
    }
    if (verb === "ROLLBACK") {
      return { lines: rollback(fields), handled: true };
    }
    return { lines: [], handled: false };
  }

  return { registry, journal, apply };
}

module.exports = {
  ADD_SCHEMA,
  UPDATE_SCHEMA,
  SIMPLE_ID_SCHEMA,
  ROLLBACK_SCHEMA,
  FILTER_SCHEMA,
  RANK_SCHEMA,
  decodeRequest,
  decodeFields,
  createEngine,
};
