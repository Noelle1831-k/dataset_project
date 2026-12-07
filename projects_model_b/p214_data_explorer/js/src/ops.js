"use strict";

const {
  MAX_STEPS,
  parseIntStrict,
  renderErr,
  validId,
  validName,
} = require("./lexer");
const { alertFor, createObservation } = require("./domain");

function createOperations(repo, journal) {
  function validateObservation(datasetId, key, rawValue, tag) {
    if (!validId(datasetId)) {
      return renderErr("ID");
    }
    if (!validId(key)) {
      return renderErr("KEY");
    }
    if (!validId(tag)) {
      return renderErr("TAG");
    }
    if (parseIntStrict(rawValue) === null) {
      return renderErr("NUMBER");
    }
    return null;
  }

  function register(args) {
    if (args.length !== 2) {
      return [renderErr("ARGS")];
    }
    const [datasetId, name] = args;
    if (!validId(datasetId)) {
      return [renderErr("ID")];
    }
    if (!validName(name)) {
      return [renderErr("NAME")];
    }
    if (repo.resolve(datasetId) !== undefined) {
      return [renderErr("DUP_ID")];
    }
    if (!repo.create(datasetId, name)) {
      return [renderErr("LIMIT")];
    }
    journal.record("register", [datasetId]);
    return [`OK REGISTER ${datasetId} ${repo.datasetCount()}`];
  }

  function append(args) {
    if (args.length !== 4) {
      return [renderErr("ARGS")];
    }
    const [datasetId, key, rawValue, tag] = args;
    const invalid = validateObservation(datasetId, key, rawValue, tag);
    if (invalid !== null) {
      return [invalid];
    }
    const dataset = repo.resolve(datasetId);
    if (dataset === undefined) {
      return [renderErr("NO_DATASET")];
    }
    if (dataset.get(key) !== undefined) {
      return [renderErr("DUP_KEY")];
    }
    const value = parseIntStrict(rawValue);
    if (!dataset.put(createObservation(key, value, tag))) {
      return [renderErr("LIMIT")];
    }
    journal.record("append", [datasetId, key]);
    const lines = [`OK APPEND ${datasetId} ${key} ${dataset.count()}`];
    if (alertFor(value)) {
      lines.push(`ALERT MAGNITUDE ${datasetId} ${key}`);
    }
    return lines;
  }

  function update(args) {
    if (args.length !== 4) {
      return [renderErr("ARGS")];
    }
    const [datasetId, key, rawValue, tag] = args;
    const invalid = validateObservation(datasetId, key, rawValue, tag);
    if (invalid !== null) {
      return [invalid];
    }
    const dataset = repo.resolve(datasetId);
    if (dataset === undefined) {
      return [renderErr("NO_DATASET")];
    }
    const observation = dataset.get(key);
    if (observation === undefined) {
      return [renderErr("NO_KEY")];
    }
    const value = parseIntStrict(rawValue);
    journal.record("update", [datasetId, key, observation.value, observation.tag]);
    observation.value = value;
    observation.tag = tag;
    const lines = [`OK UPDATE ${datasetId} ${key} ${dataset.count()}`];
    if (alertFor(value)) {
      lines.push(`ALERT MAGNITUDE ${datasetId} ${key}`);
    }
    return lines;
  }

  function remove(args) {
    if (args.length !== 2) {
      return [renderErr("ARGS")];
    }
    const [datasetId, key] = args;
    if (!validId(datasetId)) {
      return [renderErr("ID")];
    }
    if (!validId(key)) {
      return [renderErr("KEY")];
    }
    const dataset = repo.resolve(datasetId);
    if (dataset === undefined) {
      return [renderErr("NO_DATASET")];
    }
    const observation = dataset.discard(key);
    if (observation === undefined) {
      return [renderErr("NO_KEY")];
    }
    journal.record("remove", [datasetId, key, observation.value, observation.tag]);
    return [`OK REMOVE ${datasetId} ${key} ${dataset.count()}`];
  }

  function rollback(args) {
    if (args.length !== 1) {
      return [renderErr("ARGS")];
    }
    const rawSteps = args[0];
    for (let i = 0; i < rawSteps.length; i += 1) {
      if (rawSteps[i] < "0" || rawSteps[i] > "9") {
        return [renderErr("NUMBER")];
      }
    }
    if (rawSteps.length > 5) {
      return [renderErr("RANGE")];
    }
    const steps = Number(rawSteps);
    if (steps < 1 || steps > MAX_STEPS) {
      return [renderErr("RANGE")];
    }
    let applied = 0;
    while (applied < steps && journal.size() > 0) {
      const entry = journal.popLast();
      if (journal.applyUndo(entry, repo)) {
        applied += 1;
      } else {
        break;
      }
    }
    return [`OK ROLLBACK ${applied}`];
  }

  return { register, append, update, remove, rollback };
}

module.exports = { createOperations };
