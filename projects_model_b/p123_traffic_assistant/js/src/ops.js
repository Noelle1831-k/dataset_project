"use strict";

const { buildSegment, renderSegment } = require("./domain");
const { createJournal } = require("./journal");
const { decodeEnum, decodeInt, decodeName } = require("./lexer");
const { createRegistry } = require("./registry");

const UPDATABLE = [["flow", 0, 1000], ["accidents", 0, 100], ["quality", 0, 100]];

/** Stateful operation engine owning the registry, journal and alert buffer. */
function createEngine() {
  const repo = createRegistry();
  const journal = createJournal();
  const alerts = [];

  function commit() {
    repo.bump();
    journal.record(repo.snapshot());
  }

  function register(pairs) {
    const sid = decodeName(pairs, "id");
    const a = decodeName(pairs, "a", true);
    const b = decodeName(pairs, "b", true);
    const cls = decodeEnum(pairs, "class", ["HWY", "ART", "LOC"]);
    const length = decodeInt(pairs, "length", 1, 100000);
    const quality = decodeInt(pairs, "quality", 0, 100, 100);
    if (repo.has(sid)) {
      throw new Error("ERR DUP");
    }
    const seg = buildSegment(sid, a, b, cls, length, quality);
    repo.put(seg);
    commit();
    return "OK REGISTER id=" + seg.sid + " count=" + repo.count();
  }

  function update(pairs) {
    const sid = decodeName(pairs, "id");
    const seg = repo.get(sid);
    if (seg === undefined) {
      throw new Error("ERR NOTFOUND");
    }
    const changes = {};
    let touched = 0;
    UPDATABLE.forEach(([key, low, high]) => {
      if (Object.prototype.hasOwnProperty.call(pairs, key)) {
        changes[key] = decodeInt(pairs, key, low, high);
        touched += 1;
      }
    });
    if (touched === 0) {
      throw new Error("ERR ARG");
    }
    Object.keys(changes).forEach((key) => {
      seg[key] = changes[key];
    });
    commit();
    if (seg.isCongested() && alerts.indexOf(seg.sid) < 0) {
      alerts.push(seg.sid);
    }
    return "OK UPDATE id=" + seg.sid + " flow=" + seg.flow + " accidents=" +
      seg.accidents + " quality=" + seg.quality + " rev=" + repo.revision();
  }

  function remove(pairs) {
    const sid = decodeName(pairs, "id");
    if (!repo.has(sid)) {
      throw new Error("ERR NOTFOUND");
    }
    repo.drop(sid);
    commit();
    const slot = alerts.indexOf(sid);
    if (slot >= 0) {
      alerts.splice(slot, 1);
    }
    return "OK REMOVE id=" + sid + " count=" + repo.count() + " rev=" + repo.revision();
  }

  function inspect(pairs) {
    const sid = decodeName(pairs, "id");
    const seg = repo.get(sid);
    if (seg === undefined) {
      throw new Error("ERR NOTFOUND");
    }
    return renderSegment(seg);
  }

  function rollback(pairs) {
    const steps = decodeInt(pairs, "steps", 1, 50, 1);
    if (!journal.canRewind(steps)) {
      throw new Error("ERR EMPTY");
    }
    const snap = journal.rewind(steps);
    repo.restore(snap);
    return "OK ROLLBACK steps=" + steps + " depth=" + journal.depth() +
      " count=" + repo.count() + " rev=" + repo.revision();
  }

  return { repo, journal, alerts, register, update, remove, inspect, rollback };
}

module.exports = { createEngine };
