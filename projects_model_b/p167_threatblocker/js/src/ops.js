"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const search = require("./search");
const metrics = require("./metrics");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

const ALLOWED = {
  REGISTER: ["id", "channel", "severity", "confidence", "bytes"],
  UPDATE: ["id", "severity", "confidence", "bytes"],
  CONTAIN: ["id", "mode"],
  FILTER: ["channel", "status", "min_score", "max_score", "sort", "limit"],
  INSPECT: ["id"],
  ROLLBACK: ["steps"],
  REPORT: ["channel"],
};
const MODE_WORDS = ["BLOCK", "QUARANTINE", "CLEAR"];
const SORT_WORDS = ["SCORE", "ID", "BYTES"];

function fail(code) {
  return { ok: false, lines: [code] };
}

function ok(lines) {
  return { ok: true, lines };
}

function guardFields(command, fields) {
  for (const field of fields) {
    if (!ALLOWED[command].includes(field.key)) {
      return "ERR UNKNOWN_FIELD";
    }
  }
  return null;
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function readId(table) {
    if (!("id" in table)) {
      return { value: null, error: "ERR MISSING_FIELD" };
    }
    return lexer.checkId(table.id);
  }

  function readInt(table, key, low, high) {
    if (!(key in table)) {
      return { value: null, error: "ERR MISSING_FIELD" };
    }
    return lexer.decodeInt(table[key], low, high);
  }

  function readOptional(table, key, low, high, fallback) {
    if (!(key in table)) {
      return { value: fallback, error: null };
    }
    return lexer.decodeInt(table[key], low, high);
  }

  function readEnum(table, key, allowed) {
    if (!(key in table)) {
      return { value: null, error: "ERR MISSING_FIELD" };
    }
    return lexer.decodeEnum(table[key], allowed);
  }

  function register(fields) {
    const guard = guardFields("REGISTER", fields);
    if (guard) {
      return fail(guard);
    }
    const table = lexer.fieldMap(fields);
    const ident = readId(table);
    if (ident.error) {
      return fail(ident.error);
    }
    if (registry.has(ident.value)) {
      return fail("ERR DUPLICATE");
    }
    const channel = readEnum(table, "channel", domain.CHANNELS);
    if (channel.error) {
      return fail(channel.error);
    }
    const severity = readInt(table, "severity", 0, domain.SEVERITY_MAX);
    if (severity.error) {
      return fail(severity.error);
    }
    const confidence = readInt(table, "confidence", 0, domain.CONFIDENCE_MAX);
    if (confidence.error) {
      return fail(confidence.error);
    }
    const nbytes = readOptional(table, "bytes", 0, domain.BYTES_MAX, 0);
    if (nbytes.error) {
      return fail(nbytes.error);
    }
    const made = domain.makeEntity(ident.value, channel.value, severity.value,
      confidence.value, nbytes.value);
    if (made.error) {
      return fail(made.error);
    }
    const entity = made.entity;
    const score = domain.scoreOf(entity);
    const auto = domain.autoStatus(score, entity.status);
    entity.status = auto.status;
    journal.record(registry.snapshot());
    registry.add(entity);
    if (auto.auto === 1) {
      registry.noteAutoBlock();
    }
    return ok([`OK REGISTER id=${entity.ident} score=${score} status=${entity.status} auto=${auto.auto}`]);
  }

  function update(fields) {
    const guard = guardFields("UPDATE", fields);
    if (guard) {
      return fail(guard);
    }
    const table = lexer.fieldMap(fields);
    const ident = readId(table);
    if (ident.error) {
      return fail(ident.error);
    }
    const entity = registry.get(ident.value);
    if (entity === null) {
      return fail("ERR NOT_FOUND");
    }
    const mutable = ["severity", "confidence", "bytes"];
    if (!mutable.some((key) => key in table)) {
      return fail("ERR MISSING_FIELD");
    }
    let severity = entity.severity;
    if ("severity" in table) {
      const read = lexer.decodeInt(table.severity, 0, domain.SEVERITY_MAX);
      if (read.error) {
        return fail(read.error);
      }
      severity = read.value;
    }
    let confidence = entity.confidence;
    if ("confidence" in table) {
      const read = lexer.decodeInt(table.confidence, 0, domain.CONFIDENCE_MAX);
      if (read.error) {
        return fail(read.error);
      }
      confidence = read.value;
    }
    let nbytes = entity.nbytes;
    if ("bytes" in table) {
      const read = lexer.decodeInt(table.bytes, 0, domain.BYTES_MAX);
      if (read.error) {
        return fail(read.error);
      }
      nbytes = read.value;
    }
    journal.record(registry.snapshot());
    entity.severity = severity;
    entity.confidence = confidence;
    entity.nbytes = nbytes;
    const score = domain.scoreOf(entity);
    const auto = domain.autoStatus(score, entity.status);
    entity.status = auto.status;
    registry.stats.updates += 1;
    if (auto.auto === 1) {
      registry.noteAutoBlock();
    }
    return ok([`OK UPDATE id=${entity.ident} score=${score} status=${entity.status} auto=${auto.auto}`]);
  }

  function contain(fields) {
    const guard = guardFields("CONTAIN", fields);
    if (guard) {
      return fail(guard);
    }
    const table = lexer.fieldMap(fields);
    const ident = readId(table);
    if (ident.error) {
      return fail(ident.error);
    }
    const entity = registry.get(ident.value);
    if (entity === null) {
      return fail("ERR NOT_FOUND");
    }
    const mode = readEnum(table, "mode", MODE_WORDS);
    if (mode.error) {
      return fail(mode.error);
    }
    const wanted = domain.targetStatus(mode.value);
    const score = domain.scoreOf(entity);
    if (score < domain.policyFloor(wanted)) {
      return fail("ERR POLICY_DENIED");
    }
    if (entity.status === wanted) {
      return fail("ERR STATE_CONFLICT");
    }
    journal.record(registry.snapshot());
    entity.status = wanted;
    return ok([`OK CONTAIN id=${entity.ident} status=${wanted} score=${score}`]);
  }

  function inspect(fields) {
    const guard = guardFields("INSPECT", fields);
    if (guard) {
      return fail(guard);
    }
    const table = lexer.fieldMap(fields);
    const ident = readId(table);
    if (ident.error) {
      return fail(ident.error);
    }
    const entity = registry.get(ident.value);
    if (entity === null) {
      return fail("ERR NOT_FOUND");
    }
    const line = `OK INSPECT id=${entity.ident} channel=${entity.channel} `
      + `severity=${entity.severity} confidence=${entity.confidence} `
      + `score=${domain.scoreOf(entity)} status=${entity.status} bytes=${entity.nbytes}`;
    return ok([line]);
  }

  function rollback(fields) {
    const guard = guardFields("ROLLBACK", fields);
    if (guard) {
      return fail(guard);
    }
    const table = lexer.fieldMap(fields);
    const steps = readInt(table, "steps", 1, 64);
    if (steps.error) {
      return fail(steps.error);
    }
    const target = journal.rollback(steps.value);
    if (target === null) {
      return fail("ERR INSUFFICIENT_HISTORY");
    }
    registry.restore(target);
    return ok([`OK ROLLBACK steps=${steps.value} entities=${registry.size()}`]);
  }

  function filter(fields) {
    const guard = guardFields("FILTER", fields);
    if (guard) {
      return fail(guard);
    }
    const table = lexer.fieldMap(fields);
    const crit = { channel: null, status: null, minScore: 0, maxScore: 100 };
    if ("channel" in table) {
      const value = lexer.decodeEnum(table.channel, domain.CHANNELS);
      if (value.error) {
        return fail(value.error);
      }
      crit.channel = value.value;
    }
    if ("status" in table) {
      const value = lexer.decodeEnum(table.status, domain.STATUSES);
      if (value.error) {
        return fail(value.error);
      }
      crit.status = value.value;
    }
    const minScore = readOptional(table, "min_score", 0, 100, 0);
    if (minScore.error) {
      return fail(minScore.error);
    }
    const maxScore = readOptional(table, "max_score", 0, 100, 100);
    if (maxScore.error) {
      return fail(maxScore.error);
    }
    if (minScore.value > maxScore.value) {
      return fail("ERR BAD_ARG");
    }
    crit.minScore = minScore.value;
    crit.maxScore = maxScore.value;
    let mode = "score";
    if ("sort" in table) {
      const value = lexer.decodeEnum(table.sort, SORT_WORDS);
      if (value.error) {
        return fail(value.error);
      }
      mode = value.value.toLowerCase();
    }
    const limit = readOptional(table, "limit", 0, 1000, 0);
    if (limit.error) {
      return fail(limit.error);
    }
    const rows = search.selectRows(registry.entities(), crit, mode, limit.value);
    const lines = [`OK FILTER count=${rows.length}`];
    for (const entity of rows) {
      lines.push(`ROW id=${entity.ident} channel=${entity.channel} `
        + `score=${domain.scoreOf(entity)} status=${entity.status} bytes=${entity.nbytes}`);
    }
    return ok(lines);
  }

  function report(fields) {
    const guard = guardFields("REPORT", fields);
    if (guard) {
      return fail(guard);
    }
    const table = lexer.fieldMap(fields);
    let scope = "ALL";
    let rows = registry.entities();
    if ("channel" in table) {
      const value = lexer.decodeEnum(table.channel, domain.CHANNELS);
      if (value.error) {
        return fail(value.error);
      }
      scope = value.value;
      rows = rows.filter((entity) => entity.channel === scope);
    }
    return ok([metrics.renderReport(rows, scope)]);
  }

  return { registry, journal, register, update, contain, inspect, rollback, filter, report };
}

module.exports = { createEngine, ALLOWED };
