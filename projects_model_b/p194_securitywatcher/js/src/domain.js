"use strict";

const KINDS = ["process", "file", "log"];
const STATUSES = ["active", "quarantined", "removed"];
const HIGH_RISK = 75;
const MAX_ID = 20;
const MAX_NAME = 28;

function isValidToken(text, limit) {
  if (typeof text !== "string" || text.length === 0 || text.length > limit) {
    return false;
  }
  for (const char of text) {
    const alphaNumeric = /^[A-Za-z0-9]$/.test(char);
    if (!alphaNumeric && char !== "_" && char !== "-") {
      return false;
    }
  }
  return true;
}

function buildEntity(values) {
  const ident = values.id;
  const name = values.name;
  if (!isValidToken(ident, MAX_ID)) {
    return { entity: null, code: "BAD_ID" };
  }
  if (!isValidToken(name, MAX_NAME)) {
    return { entity: null, code: "BAD_NAME" };
  }
  if (!KINDS.includes(values.kind)) {
    return { entity: null, code: "BAD_KIND" };
  }
  if (!Number.isInteger(values.risk) || values.risk < 0 || values.risk > 100) {
    return { entity: null, code: "BAD_RISK" };
  }
  const entity = {
    ident,
    name,
    kind: values.kind,
    risk: values.risk,
    status: "active",
    seq: values.seq,
  };
  return { entity, code: null };
}

function cloneEntity(entity) {
  if (entity === null || entity === undefined) {
    return null;
  }
  return {
    ident: entity.ident,
    name: entity.name,
    kind: entity.kind,
    risk: entity.risk,
    status: entity.status,
    seq: entity.seq,
  };
}

function isAlert(entity) {
  return entity.status === "active" && entity.risk >= HIGH_RISK;
}

module.exports = {
  KINDS,
  STATUSES,
  HIGH_RISK,
  isValidToken,
  buildEntity,
  cloneEntity,
  isAlert,
};
