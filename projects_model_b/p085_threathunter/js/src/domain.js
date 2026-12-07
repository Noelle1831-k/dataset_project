"use strict";

const { InputError, bounded, decodeId, decodeInt, decodeText } = require("./lexer");

const STATUSES = ["OPEN", "INVESTIGATING", "MITIGATED", "CLOSED"];

function validateStatus(status) {
  if (!STATUSES.includes(status)) {
    throw new InputError("BAD_ARG");
  }
  return status;
}

function validateSeverity(value) {
  return bounded(value, 1, 5);
}

function validateConfidence(value) {
  return bounded(value, 0, 100);
}

function riskScore(record) {
  return record.severity * 200 + record.confidence;
}

function makeRecord(idRaw, severityRaw, confidenceRaw, status, sourceRaw, hostRaw) {
  return {
    id: decodeId(idRaw),
    severity: validateSeverity(decodeInt(severityRaw)),
    confidence: validateConfidence(decodeInt(confidenceRaw)),
    status: validateStatus(status),
    source: decodeText(sourceRaw),
    host: decodeText(hostRaw),
  };
}

function applyUpdate(record, changes) {
  const updated = { ...record };
  for (const [key, value] of Object.entries(changes)) {
    if (key === "severity") {
      updated.severity = validateSeverity(decodeInt(value));
    } else if (key === "confidence") {
      updated.confidence = validateConfidence(decodeInt(value));
    } else if (key === "status") {
      updated.status = validateStatus(value);
    } else if (key === "source") {
      updated.source = decodeText(value);
    } else if (key === "host") {
      updated.host = decodeText(value);
    } else {
      throw new InputError("BAD_ARG");
    }
  }
  return updated;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = {
  STATUSES, validateStatus, validateSeverity, validateConfidence,
  riskScore, makeRecord, applyUpdate, compareIds,
};
