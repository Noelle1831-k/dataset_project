"use strict";

const {
  KINDS, STYLES, createDocument, documentScore, needsAlert, touchDocument,
} = require("./domain");
const { fail, parseId, parseIntStrict, parsePairs, requireKey } = require("./lexer");

const CREATE_KEYS = ["id", "kind", "style", "words", "tables", "images"];
const UPDATE_KEYS = ["id", "field", "value"];
const UPDATE_FIELDS = ["words", "tables", "images", "style"];
const FIELD_BOUNDS = {
  words: [0, 100000],
  tables: [0, 1000],
  images: [0, 1000],
};

function hasExactKeys(pairs, keys) {
  const actual = Object.keys(pairs);
  if (actual.length !== keys.length) {
    return false;
  }
  return keys.every((key) => Object.prototype.hasOwnProperty.call(pairs, key));
}

function createEngine(registry, journal) {
  function record() {
    journal.record(registry.snapshot());
  }

  function handleCreate(args) {
    const pairs = parsePairs(args, CREATE_KEYS);
    if (!hasExactKeys(pairs, CREATE_KEYS)) {
      fail("syntax");
    }
    const docId = parseId(requireKey(pairs, "id"));
    const kind = pairs.kind;
    const style = pairs.style;
    if (KINDS.indexOf(kind) < 0 || STYLES.indexOf(style) < 0) {
      fail("bad");
    }
    const words = parseIntStrict(pairs.words, ...FIELD_BOUNDS.words);
    const tables = parseIntStrict(pairs.tables, ...FIELD_BOUNDS.tables);
    const images = parseIntStrict(pairs.images, ...FIELD_BOUNDS.images);
    if (registry.has(docId)) {
      fail("exists");
    }
    record();
    const version = registry.bump();
    const doc = createDocument(docId, kind, style, words, tables, images, version);
    registry.insert(doc);
    const lines = ["OK created id=" + docId + " score=" + documentScore(doc)];
    if (needsAlert(doc)) {
      lines.push("ALERT high_complexity");
    }
    return lines;
  }

  function handleUpdate(args) {
    const pairs = parsePairs(args, UPDATE_KEYS);
    if (!hasExactKeys(pairs, UPDATE_KEYS)) {
      fail("syntax");
    }
    const docId = parseId(requireKey(pairs, "id"));
    const field = pairs.field;
    if (UPDATE_FIELDS.indexOf(field) < 0) {
      fail("bad");
    }
    const doc = registry.find(docId);
    if (doc === undefined) {
      fail("not_found");
    }
    let newValue;
    let rendered;
    if (field === "style") {
      if (STYLES.indexOf(pairs.value) < 0) {
        fail("bad");
      }
      newValue = pairs.value;
      rendered = newValue;
    } else {
      newValue = parseIntStrict(pairs.value, ...FIELD_BOUNDS[field]);
      rendered = String(newValue);
    }
    record();
    const version = registry.bump();
    const next = touchDocument(doc, version);
    next[field] = newValue;
    registry.insert(next);
    const lines = [
      "OK updated id=" + docId + " " + field + "=" + rendered +
      " score=" + documentScore(next),
    ];
    if (needsAlert(next)) {
      lines.push("ALERT high_complexity");
    }
    return lines;
  }

  function handleRemove(args) {
    const pairs = parsePairs(args, ["id"]);
    if (!hasExactKeys(pairs, ["id"])) {
      fail("syntax");
    }
    const docId = parseId(requireKey(pairs, "id"));
    if (!registry.has(docId)) {
      fail("not_found");
    }
    record();
    registry.bump();
    registry.remove(docId);
    return ["OK removed id=" + docId];
  }

  function handleRollback(args) {
    const pairs = parsePairs(args, ["steps"]);
    if (!hasExactKeys(pairs, ["steps"])) {
      fail("syntax");
    }
    const steps = parseIntStrict(requireKey(pairs, "steps"), 1, 100);
    const result = journal.replay(steps);
    if (result === null) {
      fail("empty");
    }
    registry.restore(result.state.version, result.state.docs);
    return [
      "OK rollback applied=" + result.applied + " version=" + result.state.version,
    ];
  }

  function dispatch(command, args) {
    if (command === "CREATE") {
      return handleCreate(args);
    }
    if (command === "UPDATE") {
      return handleUpdate(args);
    }
    if (command === "REMOVE") {
      return handleRemove(args);
    }
    return handleRollback(args);
  }

  return {
    handleCreate: handleCreate,
    handleUpdate: handleUpdate,
    handleRemove: handleRemove,
    handleRollback: handleRollback,
    dispatch: dispatch,
  };
}

module.exports = { createEngine, hasExactKeys };
