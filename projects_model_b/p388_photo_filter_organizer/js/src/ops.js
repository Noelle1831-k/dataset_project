"use strict";

const {
  createFilter,
  buildFilter,
  checkRating,
  checkUses,
  decodeStyle,
  decodeTags,
  decodeText
} = require("./domain");
const { createLexError } = require("./lexer");

const MUTABLE_KEYS = ["rating", "style", "category", "tags", "uses"];
const LOW_RATING = 60;
const HOT_USES = 500;

function applyRegister(engine, fields) {
  // Validate and insert a brand new filter record.
  const record = buildFilter(fields);
  if (engine.registry.has(record.fid)) {
    throw createLexError("DUP_ID");
  }
  engine.registry.insert(record);
  return {
    ok: true,
    lines: [`OK REGISTERED ${record.fid} ${record.style} ${record.rating}`],
    stop: false
  };
}

function applyUpdate(engine, fields) {
  // Mutate selected fields on an existing record behind a journal snapshot.
  const fid = fields.id === undefined ? "" : fields.id;
  const record = engine.registry.get(fid);
  if (record === undefined) {
    throw createLexError("NOT_FOUND");
  }
  const present = MUTABLE_KEYS.filter((key) => fields[key] !== undefined);
  if (present.length === 0) {
    throw createLexError("NO_FIELDS");
  }
  const draft = createFilter(
    record.fid,
    record.name,
    record.category,
    record.style,
    record.rating,
    record.tags,
    record.uses
  );
  if (fields.rating !== undefined) {
    draft.rating = checkRating(fields.rating);
  }
  if (fields.style !== undefined) {
    draft.style = decodeStyle(fields.style);
  }
  if (fields.category !== undefined) {
    draft.category = decodeText(fields.category, true);
  }
  if (fields.tags !== undefined) {
    draft.tags = decodeTags(fields.tags);
  }
  if (fields.uses !== undefined) {
    draft.uses = checkUses(fields.uses);
  }
  engine.journal.record(record.fid, record);
  engine.registry.replace(draft);
  return {
    ok: true,
    lines: [`OK UPDATED ${draft.fid} ${draft.rating} ${draft.uses}`],
    stop: false
  };
}

function applyRemove(engine, fields) {
  // Delete a record while preserving its pre-image for rollback.
  const fid = fields.id === undefined ? "" : fields.id;
  const record = engine.registry.get(fid);
  if (record === undefined) {
    throw createLexError("NOT_FOUND");
  }
  engine.journal.record(record.fid, record);
  engine.registry.remove(record.fid);
  return {
    ok: true,
    lines: [`OK REMOVED ${record.fid} ${engine.registry.size()}`],
    stop: false
  };
}

function applyRollback(engine, fields) {
  // Replay the journal backwards by a bounded number of steps.
  const raw = fields.steps === undefined ? "" : fields.steps;
  if (!/^[0-9]+$/.test(raw)) {
    throw createLexError("BAD_STEPS");
  }
  const steps = parseInt(raw, 10);
  if (steps > 100000) {
    throw createLexError("BAD_STEPS");
  }
  const applied = engine.journal.replay(engine.registry, steps);
  return {
    ok: true,
    lines: [`OK ROLLED_BACK ${applied} ${engine.journal.depth()}`],
    stop: false
  };
}

function alertLines(registry) {
  // Emit policy alerts for cold ratings and hot usage counts.
  const cold = registry
    .values()
    .filter((record) => record.rating < LOW_RATING)
    .sort((left, right) => left.rating - right.rating || (left.fid < right.fid ? -1 : 1));
  const hot = registry
    .values()
    .filter((record) => record.rating >= LOW_RATING && record.uses >= HOT_USES)
    .sort((left, right) => right.uses - left.uses || (left.fid < right.fid ? -1 : 1));
  const lines = [];
  for (const record of cold) {
    lines.push(`ALERT COLD ${record.fid} ${record.rating}`);
  }
  for (const record of hot) {
    lines.push(`ALERT HOT ${record.fid} ${record.uses}`);
  }
  return lines;
}

module.exports = {
  MUTABLE_KEYS,
  LOW_RATING,
  HOT_USES,
  applyRegister,
  applyUpdate,
  applyRemove,
  applyRollback,
  alertLines
};
