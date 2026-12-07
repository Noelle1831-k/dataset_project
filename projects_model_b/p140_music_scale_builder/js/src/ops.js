// Stateful protocol operations with snapshot-backed rollback.
"use strict";

const { validToken, bounded, requireKeys, splitFields } = require("./lexer");
const { canAdd, makeScale, noteLabel } = require("./domain");

function createOperationEngine(registry, journal) {
  function decode(tokens, required, optional = []) {
    const parsed = splitFields(tokens);
    if (!requireKeys(parsed.fields, required, optional)) {
      return null;
    }
    return parsed.fields;
  }

  function define(tokens) {
    const fields = decode(tokens, ["id", "name", "root", "octaves"]);
    if (fields === null) {
      return "ERR BAD_ARGS";
    }
    const sid = fields.id;
    const name = fields.name;
    if (!validToken(sid, 16) || !validToken(name, 24)) {
      return "ERR BAD_VALUE";
    }
    const root = bounded(fields.root, 0, 127);
    const octaves = bounded(fields.octaves, 1, 8);
    if (root === null || octaves === null) {
      return "ERR BAD_VALUE";
    }
    if (registry.has(sid)) {
      return "ERR DUPLICATE id=" + sid;
    }
    const scale = makeScale(sid, name, root, octaves);
    if (scale === null || !registry.add(scale)) {
      return "ERR BAD_VALUE";
    }
    return "OK DEFINE id=" + sid + " name=" + name + " root=" + root + " octaves=" + octaves;
  }

  function add(tokens) {
    const fields = decode(tokens, ["id", "pitch"], ["label"]);
    if (fields === null) {
      return "ERR BAD_ARGS";
    }
    const sid = fields.id;
    const pitch = bounded(fields.pitch, 0, 127);
    if (!validToken(sid, 16) || pitch === null) {
      return "ERR BAD_VALUE";
    }
    const scale = registry.get(sid);
    if (scale === undefined) {
      return "ERR NOT_FOUND id=" + sid;
    }
    let label = fields.label;
    if (label !== undefined && !validToken(label, 8, "#")) {
      return "ERR BAD_VALUE";
    }
    if (label === undefined) {
      label = noteLabel(pitch);
    }
    if (scale.pitches.has(pitch)) {
      return "ERR DUPLICATE id=" + sid + " pitch=" + pitch;
    }
    if (!canAdd(scale, pitch)) {
      return "ERR BAD_VALUE";
    }
    journal.record(sid, Array.from(scale.pitches.entries()).sort((a, b) => a[0] - b[0]));
    scale.pitches.set(pitch, label);
    scale.version += 1;
    return "OK ADD id=" + sid + " pitch=" + pitch + " label=" + label + " count=" + scale.pitches.size;
  }

  function remove(tokens) {
    const fields = decode(tokens, ["id", "pitch"]);
    if (fields === null) {
      return "ERR BAD_ARGS";
    }
    const sid = fields.id;
    const pitch = bounded(fields.pitch, 0, 127);
    if (!validToken(sid, 16) || pitch === null) {
      return "ERR BAD_VALUE";
    }
    const scale = registry.get(sid);
    if (scale === undefined) {
      return "ERR NOT_FOUND id=" + sid;
    }
    if (!scale.pitches.has(pitch)) {
      return "ERR NOT_FOUND id=" + sid + " pitch=" + pitch;
    }
    journal.record(sid, Array.from(scale.pitches.entries()).sort((a, b) => a[0] - b[0]));
    scale.pitches.delete(pitch);
    scale.version += 1;
    return "OK REMOVE id=" + sid + " pitch=" + pitch + " count=" + scale.pitches.size;
  }

  function rollback(tokens) {
    const fields = decode(tokens, ["id"]);
    if (fields === null) {
      return "ERR BAD_ARGS";
    }
    const sid = fields.id;
    if (!validToken(sid, 16)) {
      return "ERR BAD_VALUE";
    }
    const scale = registry.get(sid);
    if (scale === undefined) {
      return "ERR NOT_FOUND id=" + sid;
    }
    const count = journal.rollback(scale);
    if (count === null) {
      return "ERR EMPTY id=" + sid;
    }
    return "OK ROLLBACK id=" + sid + " count=" + count;
  }

  return { define, add, remove, rollback, registry };
}

module.exports = { createOperationEngine };
