/* Stateful operations, thresholds and alert triggers. */

const { ProtocolError, decodeId, decodeInt, decodeName, requireKeys } = require("./lexer");
const domain = require("./domain");
const { ADD, UPDATE, REMOVE } = require("./journal");

function createEngine(registry, journal) {
  function handleLog(fields) {
    requireKeys(fields, ["id", "patient", "symptom", "severity", "duration"]);
    const sid = decodeId(fields.id);
    const patient = decodeName(fields.patient);
    const symptom = decodeName(fields.symptom);
    const severity = decodeInt(fields.severity, domain.SEV_MIN, domain.SEV_MAX);
    const duration = decodeInt(fields.duration, 0, domain.DUR_MAX);
    if (registry.has(sid)) {
      throw new ProtocolError("DUP_ID");
    }
    if (registry.full()) {
      throw new ProtocolError("LIMIT");
    }
    const entry = domain.makeEntry(sid, patient, symptom, severity, duration);
    journal.record(ADD, sid, null, null);
    registry.add(entry);
    const lines = [`OK LOG ${sid} ${severity} ${duration}`];
    if (domain.isHighSeverity(severity)) {
      lines.push(`ALERT ${sid} sev=${severity}`);
    }
    return lines;
  }

  function handleUpdate(fields) {
    requireKeys(fields, ["id"], ["severity", "duration"]);
    const sid = decodeId(fields.id);
    if (!("severity" in fields) && !("duration" in fields)) {
      throw new ProtocolError("SYNTAX");
    }
    const prior = registry.lookup(sid);
    if (prior === null) {
      throw new ProtocolError("NOT_FOUND");
    }
    let severity = prior.severity;
    let duration = prior.duration;
    if ("severity" in fields) {
      severity = decodeInt(fields.severity, domain.SEV_MIN, domain.SEV_MAX);
    }
    if ("duration" in fields) {
      duration = decodeInt(fields.duration, 0, domain.DUR_MAX);
    }
    const updated = domain.makeEntry(prior.sid, prior.patient, prior.symptom, severity, duration);
    updated.rev = prior.rev + 1;
    const seq = registry.seqOf(sid);
    journal.record(UPDATE, sid, domain.snapshotEntry(prior), seq);
    registry.replace(updated, seq);
    const lines = [`OK UPDATE ${sid} ${severity} ${duration} ${updated.rev}`];
    if (domain.isHighSeverity(severity)) {
      lines.push(`ALERT ${sid} sev=${severity}`);
    }
    return lines;
  }

  function handleRemove(fields) {
    requireKeys(fields, ["id"]);
    const sid = decodeId(fields.id);
    const prior = registry.lookup(sid);
    if (prior === null) {
      throw new ProtocolError("NOT_FOUND");
    }
    journal.record(REMOVE, sid, domain.snapshotEntry(prior), registry.seqOf(sid));
    registry.remove(sid);
    return [`OK REMOVE ${sid}`];
  }

  function handleRollback(fields) {
    requireKeys(fields, ["n"]);
    const count = decodeInt(fields.n, 1, domain.MAX_HISTORY);
    if (journal.size() === 0) {
      throw new ProtocolError("EMPTY");
    }
    const applied = journal.rollback(registry, count);
    return [`OK ROLLBACK ${applied}`];
  }

  return { handleLog, handleUpdate, handleRemove, handleRollback };
}

module.exports = { createEngine };
