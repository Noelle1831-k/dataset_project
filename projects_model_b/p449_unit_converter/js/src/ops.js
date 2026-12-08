"use strict";

const {
  ProtocolError, decodeName, decodeInt, decodeQuantity, parsePairs, requireKeys,
} = require("./lexer");
const { createRecord, cloneRecord, applyUpdate, convertValue } = require("./domain");

const DEFINE_FIELDS = ["id", "category", "from", "to", "factor", "offset"];
const UPDATE_FIELDS = ["id", "factor", "offset"];

function createOperationEngine(repository, journal) {
  return {
    define(tokens) {
      const pairs = parsePairs(tokens, DEFINE_FIELDS);
      requireKeys(pairs, DEFINE_FIELDS);
      const names = {
        id: decodeName(pairs.id),
        category: decodeName(pairs.category),
        from: decodeName(pairs.from),
        to: decodeName(pairs.to),
      };
      const factor = decodeInt(pairs.factor);
      const offset = decodeInt(pairs.offset);
      if (repository.get(names.id) !== undefined) {
        throw new ProtocolError("DUPLICATE");
      }
      const record = createRecord({ ...names, factor, offset });
      journal.capture(repository, "DEFINE");
      repository.add(record);
      return ["OK DEFINED id=" + names.id];
    },

    update(tokens) {
      const pairs = parsePairs(tokens, UPDATE_FIELDS);
      requireKeys(pairs, ["id"], ["factor", "offset"]);
      const id = decodeName(pairs.id);
      const hasFactor = Object.prototype.hasOwnProperty.call(pairs, "factor");
      const hasOffset = Object.prototype.hasOwnProperty.call(pairs, "offset");
      if (!hasFactor && !hasOffset) {
        throw new ProtocolError("BAD_SYNTAX");
      }
      const factor = hasFactor ? decodeInt(pairs.factor) : undefined;
      const offset = hasOffset ? decodeInt(pairs.offset) : undefined;
      const record = repository.get(id);
      if (record === undefined) {
        throw new ProtocolError("NOT_FOUND");
      }
      applyUpdate(cloneRecord(record), factor, offset);
      journal.capture(repository, "UPDATE");
      applyUpdate(record, factor, offset);
      return ["OK UPDATED id=" + id + " factor=" + record.factor +
              " offset=" + record.offset];
    },

    remove(tokens) {
      const pairs = parsePairs(tokens, ["id"]);
      requireKeys(pairs, ["id"]);
      const id = decodeName(pairs.id);
      if (repository.get(id) === undefined) {
        throw new ProtocolError("NOT_FOUND");
      }
      journal.capture(repository, "REMOVE");
      repository.remove(id);
      return ["OK REMOVED id=" + id];
    },

    convert(tokens) {
      const pairs = parsePairs(tokens, ["id", "value"]);
      requireKeys(pairs, ["id", "value"]);
      const id = decodeName(pairs.id);
      const value = decodeQuantity(pairs.value);
      const record = repository.get(id);
      if (record === undefined) {
        throw new ProtocolError("NOT_FOUND");
      }
      const out = convertValue(record, value);
      journal.capture(repository, "CONVERT");
      record.uses += 1;
      return ["RESULT id=" + id + " value=" + value + " out=" + out +
              " from=" + record.from + " to=" + record.to];
    },
  };
}

module.exports = { createOperationEngine };
