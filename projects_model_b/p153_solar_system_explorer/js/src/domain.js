"use strict";

const { CliError, parseInteger, requireArg } = require("./lexer");

const KINDS = ["star", "planet", "moon", "dwarf", "comet"];
const MUTABLE_FIELDS = ["name", "kind", "parent", "orbit_km", "radius_km", "period_days"];
const ID_RE = /^[a-z][a-z0-9_]{0,23}$/;
const NAME_RE = /^[A-Za-z0-9_.-]{1,24}$/;
const ROOT = "-";

function copyEntity(entity) {
  return {
    ident: entity.ident,
    name: entity.name,
    kind: entity.kind,
    parent: entity.parent,
    orbitKm: entity.orbitKm,
    radiusKm: entity.radiusKm,
    periodDays: entity.periodDays,
    seq: entity.seq,
  };
}

function makeEntity(args, seq) {
  const ident = requireArg(args, "id");
  if (!ID_RE.test(ident)) {
    throw new CliError("ERR ARG");
  }
  const name = requireArg(args, "name");
  if (!NAME_RE.test(name)) {
    throw new CliError("ERR ARG");
  }
  const kind = requireArg(args, "kind");
  if (!KINDS.includes(kind)) {
    throw new CliError("ERR ARG");
  }
  const parent = requireArg(args, "parent");
  if (parent !== ROOT && !ID_RE.test(parent)) {
    throw new CliError("ERR ARG");
  }
  const orbitKm = parseInteger(requireArg(args, "orbit_km"), 0, 10000000000);
  const radiusKm = parseInteger(requireArg(args, "radius_km"), 1, 10000000);
  const periodDays = parseInteger(requireArg(args, "period_days"), 0, 1000000);
  const entity = { ident, name, kind, parent, orbitKm, radiusKm, periodDays, seq };
  checkInvariants(entity);
  return entity;
}

function checkInvariants(entity) {
  if (!ID_RE.test(entity.ident) || !NAME_RE.test(entity.name)) {
    throw new CliError("ERR ARG");
  }
  if (!KINDS.includes(entity.kind)) {
    throw new CliError("ERR ARG");
  }
  if (entity.kind === "star" && entity.parent !== ROOT) {
    throw new CliError("ERR CONSTRAINT");
  }
  if (entity.kind !== "star" && entity.parent === ROOT) {
    throw new CliError("ERR CONSTRAINT");
  }
  if (entity.radiusKm < 1 || entity.orbitKm < 0 || entity.periodDays < 0) {
    throw new CliError("ERR ARG");
  }
}

function applyField(entity, field, text) {
  if (!MUTABLE_FIELDS.includes(field)) {
    throw new CliError("ERR ARG");
  }
  if (field === "name") {
    if (!NAME_RE.test(text)) {
      throw new CliError("ERR ARG");
    }
    entity.name = text;
  } else if (field === "kind") {
    if (!KINDS.includes(text)) {
      throw new CliError("ERR ARG");
    }
    entity.kind = text;
  } else if (field === "parent") {
    if (text !== ROOT && !ID_RE.test(text)) {
      throw new CliError("ERR ARG");
    }
    entity.parent = text;
  } else if (field === "orbit_km") {
    entity.orbitKm = parseInteger(text, 0, 10000000000);
  } else if (field === "radius_km") {
    entity.radiusKm = parseInteger(text, 1, 10000000);
  } else {
    entity.periodDays = parseInteger(text, 0, 1000000);
  }
  checkInvariants(entity);
}

function metricValue(entity, metric) {
  if (metric === "radius") {
    return entity.radiusKm;
  }
  if (metric === "orbit") {
    return entity.orbitKm;
  }
  if (metric === "period") {
    return entity.periodDays;
  }
  throw new CliError("ERR ARG");
}

module.exports = {
  KINDS, MUTABLE_FIELDS, ROOT, copyEntity, makeEntity, checkInvariants,
  applyField, metricValue,
};
