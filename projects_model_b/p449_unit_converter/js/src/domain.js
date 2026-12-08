"use strict";

const { ProtocolError } = require("./lexer");

const SCALE = 1000000;
const DEFAULT_K = 3;
const RECORD_STATUS = Object.freeze({ ACTIVE: "ACTIVE" });
const MAX_JOURNAL = 256;

function createRecord(values) {
  const factor = values.factor;
  if (!Number.isInteger(factor) || factor < 1 || factor > 1000000000) {
    throw new ProtocolError("BAD_INT");
  }
  return {
    id: values.id,
    category: values.category,
    from: values.from,
    to: values.to,
    factor,
    offset: values.offset,
    uses: 0,
    status: RECORD_STATUS.ACTIVE,
  };
}

function cloneRecord(record) {
  return { ...record };
}

function applyUpdate(record, factor, offset) {
  if (factor === undefined && offset === undefined) {
    throw new ProtocolError("BAD_SYNTAX");
  }
  if (factor !== undefined) {
    if (!Number.isInteger(factor) || factor < 1 || factor > 1000000000) {
      throw new ProtocolError("BAD_INT");
    }
    record.factor = factor;
  }
  if (offset !== undefined) {
    record.offset = offset;
  }
  return record;
}

function truncDiv(numerator, denominator) {
  const magnitude = Math.floor(Math.abs(numerator) / denominator);
  return numerator < 0 ? -magnitude : magnitude;
}

function convertValue(record, value) {
  return truncDiv(value * record.factor, SCALE) + record.offset;
}

module.exports = {
  SCALE, DEFAULT_K, RECORD_STATUS, MAX_JOURNAL, createRecord,
  cloneRecord, applyUpdate, truncDiv, convertValue,
};
