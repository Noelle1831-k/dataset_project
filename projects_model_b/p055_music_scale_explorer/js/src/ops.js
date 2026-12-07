"use strict";

const {
  DEFAULT_RATING,
  MAX_RATING,
  buildScale,
  changedScale,
} = require("./domain");
const {
  ParseError,
  decodeEnum,
  decodeFields,
  decodeFlag,
  decodeId,
  decodeInt,
  decodeName,
  decodePattern,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { SORT_FIELDS, filterScales } = require("./search");
const {
  evaluateMetrics,
  renderFilterRow,
  renderReport,
  renderScale,
} = require("./metrics");

const DEFINE_KEYS = ["id", "name", "root", "pattern", "rating"];
const UPDATE_KEYS = ["id", "name", "root", "pattern", "rating"];
const FILTER_KEYS = [
  "root",
  "min_deg",
  "max_deg",
  "min_rating",
  "max_rating",
  "sort",
  "desc",
  "limit",
];

function requireFields(fields, names) {
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(fields, name)) {
      throw new ParseError("ARG");
    }
  }
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = { registry, journal };

  function commit() {
    registry.revision += 1;
    journal.capture();
  }

  function applyDefine(tokens) {
    const fields = decodeFields(tokens, DEFINE_KEYS);
    requireFields(fields, ["id", "name", "root", "pattern"]);
    const scale = buildScale({
      id: decodeId(fields.id),
      name: decodeName(fields.name),
      root: decodeInt(fields.root, 0, 11),
      rating: decodeInt(
        fields.rating !== undefined ? fields.rating : String(DEFAULT_RATING),
        0,
        MAX_RATING
      ),
      pattern: decodePattern(fields.pattern),
    });
    registry.add(scale);
    commit();
    return [
      `OK DEFINE id=${scale.scaleId} rev=${registry.revision} count=${registry.count()}`,
    ];
  }

  function applyUpdate(tokens) {
    const fields = decodeFields(tokens, UPDATE_KEYS);
    requireFields(fields, ["id"]);
    const scaleId = decodeId(fields.id);
    const current = registry.get(scaleId);
    if (current === undefined) {
      throw new ParseError("NOT_FOUND");
    }
    const updates = {};
    if (fields.name !== undefined) {
      updates.name = decodeName(fields.name);
    }
    if (fields.root !== undefined) {
      updates.root = decodeInt(fields.root, 0, 11);
    }
    if (fields.pattern !== undefined) {
      updates.pattern = decodePattern(fields.pattern);
    }
    if (fields.rating !== undefined) {
      updates.rating = decodeInt(fields.rating, 0, MAX_RATING);
    }
    if (Object.keys(updates).length === 0) {
      throw new ParseError("ARG");
    }
    registry.replace(changedScale(current, updates));
    commit();
    return [`OK UPDATE id=${scaleId} rev=${registry.revision}`];
  }

  function applyRemove(tokens) {
    const fields = decodeFields(tokens, ["id"]);
    requireFields(fields, ["id"]);
    const scaleId = decodeId(fields.id);
    registry.remove(scaleId);
    commit();
    return [
      `OK REMOVE id=${scaleId} rev=${registry.revision} count=${registry.count()}`,
    ];
  }

  function applyInspect(tokens) {
    const fields = decodeFields(tokens, ["id"]);
    requireFields(fields, ["id"]);
    const scale = registry.get(decodeId(fields.id));
    if (scale === undefined) {
      throw new ParseError("NOT_FOUND");
    }
    return [renderScale(scale)];
  }

  function applyFilter(tokens) {
    const fields = decodeFields(tokens, FILTER_KEYS);
    const criteria = {
      root: null,
      minDeg: 0,
      maxDeg: 12,
      minRating: 0,
      maxRating: MAX_RATING,
    };
    if (fields.root !== undefined) {
      criteria.root = decodeInt(fields.root, 0, 11);
    }
    if (fields.min_deg !== undefined) {
      criteria.minDeg = decodeInt(fields.min_deg, 0, 12);
    }
    if (fields.max_deg !== undefined) {
      criteria.maxDeg = decodeInt(fields.max_deg, 0, 12);
    }
    if (fields.min_rating !== undefined) {
      criteria.minRating = decodeInt(fields.min_rating, 0, MAX_RATING);
    }
    if (fields.max_rating !== undefined) {
      criteria.maxRating = decodeInt(fields.max_rating, 0, MAX_RATING);
    }
    if (criteria.minDeg > criteria.maxDeg) {
      throw new ParseError("RANGE");
    }
    if (criteria.minRating > criteria.maxRating) {
      throw new ParseError("RANGE");
    }
    const sortField = decodeEnum(
      fields.sort !== undefined ? fields.sort : "id",
      SORT_FIELDS
    );
    const descending = decodeFlag(fields.desc !== undefined ? fields.desc : "0") === 1;
    const limit = decodeInt(fields.limit !== undefined ? fields.limit : "0", 0, 64);
    const result = filterScales(registry, criteria, sortField, descending, limit);
    const lines = [`OK FILTER matched=${result.matched} returned=${result.rows.length}`];
    for (const scale of result.rows) {
      lines.push(renderFilterRow(scale));
    }
    return lines;
  }

  function applyReport(tokens) {
    if (tokens.length !== 0) {
      throw new ParseError("ARG");
    }
    return [renderReport(evaluateMetrics(registry.allScales()))];
  }

  function applyRollback(tokens) {
    const fields = decodeFields(tokens, ["steps"]);
    const steps = decodeInt(fields.steps !== undefined ? fields.steps : "1", 1, 128);
    journal.rollback(steps);
    return [
      `OK ROLLBACK steps=${steps} rev=${registry.revision} count=${registry.count()} history=${journal.history()}`,
    ];
  }

  const handlers = {
    DEFINE: applyDefine,
    UPDATE: applyUpdate,
    REMOVE: applyRemove,
    INSPECT: applyInspect,
    FILTER: applyFilter,
    REPORT: applyReport,
    ROLLBACK: applyRollback,
  };

  engine.execute = function execute(command, tokens) {
    const handler = handlers[command];
    if (handler === undefined) {
      return ["ERR CMD"];
    }
    try {
      return handler(tokens);
    } catch (error) {
      if (error && typeof error.code === "string") {
        return [`ERR ${error.code}`];
      }
      throw error;
    }
  };

  return engine;
}

module.exports = { createOperationEngine };
