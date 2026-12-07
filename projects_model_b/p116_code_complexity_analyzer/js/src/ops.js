"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createCounters, createRegistry } = require("./registry");

function createEngine() {
  const repository = createRegistry();
  const journal = createJournal();
  const counters = createCounters();

  function ok(lines) {
    return { ok: true, lines };
  }

  function fail(code) {
    return { ok: false, lines: ["ERR " + code] };
  }

  function register(fields) {
    const error = lexer.rejectExtra(fields, ["id"].concat(domain.METRIC_KEYS));
    if (error || !fields.id || !lexer.isIdentifier(fields.id)) {
      return fail(error || "ARG");
    }
    const values = {};
    for (const key of domain.METRIC_KEYS) {
      if (!Object.prototype.hasOwnProperty.call(fields, key)) {
        return fail("ARG");
      }
      const [low, high] = domain.RANGE[key];
      const parsed = lexer.parseIntStrict(fields[key], low, high);
      if (parsed.error) {
        return fail(parsed.error);
      }
      values[key] = parsed.value;
    }
    const record = domain.createRecord(fields.id, values);
    if (!repository.insert(record)) {
      return fail("DUPLICATE");
    }
    journal.record("REGISTER", null, record);
    counters.note("REGISTER");
    return ok([`OK REGISTER id=${record.ident} score=${domain.computeScore(record)} risk=${domain.classifyRisk(record)}`]);
  }

  function update(fields) {
    const error = lexer.rejectExtra(fields, ["id"].concat(domain.METRIC_KEYS));
    if (error || !fields.id) {
      return fail(error || "ARG");
    }
    const record = repository.find(fields.id);
    if (record === undefined) {
      return fail("NOT_FOUND");
    }
    const updates = {};
    let changed = 0;
    for (const key of domain.METRIC_KEYS) {
      if (!Object.prototype.hasOwnProperty.call(fields, key)) {
        continue;
      }
      const [low, high] = domain.RANGE[key];
      const parsed = lexer.parseIntStrict(fields[key], low, high);
      if (parsed.error) {
        return fail(parsed.error);
      }
      updates[key] = parsed.value;
      changed += 1;
    }
    if (changed === 0) {
      return fail("ARG");
    }
    const revised = domain.reviseRecord(record, updates);
    repository.put(revised);
    journal.record("UPDATE", record, revised);
    counters.note("UPDATE");
    return ok([`OK UPDATE id=${revised.ident} score=${domain.computeScore(revised)} risk=${domain.classifyRisk(revised)} revisions=${revised.revisions}`]);
  }

  function remove(fields) {
    const error = lexer.rejectExtra(fields, ["id"]);
    if (error || !fields.id) {
      return fail(error || "ARG");
    }
    const record = repository.find(fields.id);
    if (record === undefined) {
      return fail("NOT_FOUND");
    }
    repository.discard(record.ident);
    journal.record("REMOVE", record, null);
    counters.note("REMOVE");
    return ok([`OK REMOVE id=${record.ident}`]);
  }

  function rollback(fields) {
    const error = lexer.rejectExtra(fields, ["steps"]);
    if (error) {
      return fail(error);
    }
    let steps = 1;
    if (Object.prototype.hasOwnProperty.call(fields, "steps")) {
      const parsed = lexer.parseIntStrict(fields.steps, 1, 100);
      if (parsed.error) {
        return fail(parsed.error);
      }
      steps = parsed.value;
    }
    const result = journal.rollback(repository, steps);
    if (result.error) {
      return fail(result.error);
    }
    return ok([`OK ROLLBACK steps=${steps} applied=${result.applied}`]);
  }

  function inspect(fields) {
    const error = lexer.rejectExtra(fields, ["id"]);
    if (error || !fields.id) {
      return fail(error || "ARG");
    }
    const record = repository.find(fields.id);
    if (record === undefined) {
      return fail("NOT_FOUND");
    }
    return ok([metrics.formatInspection(record)]);
  }

  function leaderboard(fields) {
    const error = lexer.rejectExtra(fields, ["top", "risk", "min", "max"]);
    if (error) {
      return fail(error);
    }
    let top = 5;
    if (Object.prototype.hasOwnProperty.call(fields, "top")) {
      const parsed = lexer.parseIntStrict(fields.top, 1, 100);
      if (parsed.error) {
        return fail(parsed.error);
      }
      top = parsed.value;
    }
    if (fields.risk !== undefined && !domain.RISK_ORDER.includes(fields.risk)) {
      return fail("ARG");
    }
    const options = { top, risk: fields.risk };
    for (const key of ["min", "max"]) {
      if (Object.prototype.hasOwnProperty.call(fields, key)) {
        const parsed = lexer.parseIntStrict(fields[key], 0, 200000);
        if (parsed.error) {
          return fail(parsed.error);
        }
        options[key] = parsed.value;
      }
    }
    const selected = search.selectRecords(repository.values(), options);
    if (selected.length === 0) {
      return fail("EMPTY");
    }
    return ok(selected.map((item, index) => metrics.formatRank(index + 1, item)));
  }

  function report(fields) {
    if (Object.keys(fields).length > 0) {
      return fail("ARG");
    }
    const items = repository.values();
    if (items.length === 0) {
      return fail("EMPTY");
    }
    return ok([metrics.formatReport(items)]);
  }

  function execute(command, fields) {
    if (command === "REGISTER") return register(fields);
    if (command === "UPDATE") return update(fields);
    if (command === "REMOVE") return remove(fields);
    if (command === "ROLLBACK") return rollback(fields);
    if (command === "INSPECT") return inspect(fields);
    if (command === "LEADERBOARD") return leaderboard(fields);
    if (command === "REPORT") return report(fields);
    return fail("UNKNOWN");
  }

  return { execute, repository, journal, counters };
}

module.exports = { createEngine };
