"use strict";

const { MAX_SAMPLES, buildSeries } = require("./domain");
const { makeError } = require("./lexer");

function sumValues(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return total;
}

function createOperationEngine(repository, journal) {
  function register(ident, name, group) {
    if (repository.contains(ident)) {
      throw makeError("DUP_ID", "id already registered");
    }
    const series = buildSeries(ident, name, group);
    journal.record(repository.snapshot());
    repository.add(series);
    return "OK REGISTER id=" + ident + " n=0 rev=" + repository.getRevision();
  }

  function append(ident, value) {
    const series = repository.get(ident);
    if (series === undefined) {
      throw makeError("NOT_FOUND", "unknown series");
    }
    if (series.samples.length >= MAX_SAMPLES) {
      throw makeError("LIMIT", "sample capacity reached");
    }
    journal.record(repository.snapshot());
    series.samples.push(value);
    repository.commit();
    return "OK APPEND id=" + ident + " n=" + series.samples.length +
      " sum=" + sumValues(series.samples);
  }

  function update(ident, index, value) {
    const series = repository.get(ident);
    if (series === undefined) {
      throw makeError("NOT_FOUND", "unknown series");
    }
    if (index < 0 || index >= series.samples.length) {
      throw makeError("INDEX", "sample index outside vector");
    }
    journal.record(repository.snapshot());
    series.samples[index] = value;
    repository.commit();
    return "OK UPDATE id=" + ident + " index=" + index + " value=" + value +
      " n=" + series.samples.length;
  }

  function remove(ident) {
    if (!repository.contains(ident)) {
      throw makeError("NOT_FOUND", "unknown series");
    }
    journal.record(repository.snapshot());
    repository.remove(ident);
    return "OK REMOVE id=" + ident + " rev=" + repository.getRevision();
  }

  function rollback(requested) {
    if (journal.depth() === 0) {
      throw makeError("NO_HISTORY", "nothing to undo");
    }
    const applied = journal.undo(repository, requested);
    return "OK ROLLBACK steps=" + requested + " applied=" + applied +
      " rev=" + repository.getRevision();
  }

  return { register, append, update, remove, rollback, repository, journal };
}

module.exports = { createOperationEngine, sumValues };
