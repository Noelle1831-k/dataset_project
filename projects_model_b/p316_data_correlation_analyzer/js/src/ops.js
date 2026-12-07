// Stateful mutations, identifier extraction and strength policy.
const lexer = require("./lexer");
const domain = require("./domain");

function takeId(kv) {
  if (!Object.prototype.hasOwnProperty.call(kv, "id")) {
    throw lexer.makeError("ARG", "id");
  }
  const oid = lexer.parseId(kv.id);
  const fields = {};
  for (const key of Object.keys(kv)) {
    if (key !== "id") {
      fields[key] = kv[key];
    }
  }
  return { oid, fields };
}

function summarize(rBp) {
  return { dir: domain.direction(rBp), klass: domain.classify(rBp) };
}

function createOps(repo, journal) {
  function register(kv) {
    const parsed = takeId(kv);
    const observation = domain.buildObservation(parsed.oid, parsed.fields);
    const snapshot = repo.snapshot();
    repo.add(observation);
    journal.push(snapshot);
    return [
      "OK REGISTER id=" +
        parsed.oid +
        " fields=" +
        Object.keys(observation.values).length +
        " total=" +
        repo.count(),
    ];
  }

  function update(kv) {
    const parsed = takeId(kv);
    repo.mustGet(parsed.oid);
    const changes = domain.validatePatch(parsed.fields);
    const snapshot = repo.snapshot();
    const changed = repo.patch(parsed.oid, changes);
    journal.push(snapshot);
    const row = repo.mustGet(parsed.oid);
    return [
      "OK UPDATE id=" +
        parsed.oid +
        " fields=" +
        Object.keys(row.values).length +
        " changed=" +
        changed +
        " total=" +
        repo.count(),
    ];
  }

  function remove(kv) {
    const keys = Object.keys(kv);
    if (keys.length !== 1 || keys[0] !== "id") {
      throw lexer.makeError("ARG", "remove");
    }
    const oid = lexer.parseId(kv.id);
    repo.mustGet(oid);
    const snapshot = repo.snapshot();
    repo.remove(oid);
    journal.push(snapshot);
    return ["OK REMOVE id=" + oid + " total=" + repo.count()];
  }

  function rollback(kv) {
    for (const key of Object.keys(kv)) {
      if (key !== "n") {
        throw lexer.makeError("ARG", key);
      }
    }
    if (journal.depth() === 0) {
      throw lexer.makeError("NO_HISTORY", "journal");
    }
    let window = 1;
    if (Object.prototype.hasOwnProperty.call(kv, "n")) {
      window = lexer.parsePositive(kv.n, 1, domain.JOURNAL_LIMIT, "ARG");
    }
    const result = journal.pop(window);
    if (result.snapshot !== null) {
      repo.restore(result.snapshot);
    }
    return [
      "OK ROLLBACK restored=" + result.restored + " depth=" + journal.depth(),
    ];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOps, takeId, summarize };
