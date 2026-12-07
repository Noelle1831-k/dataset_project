"use strict";

const {
  parseInteger, validId, validKind, validText,
} = require("./lexer");

const KINDS = ["image", "icon", "shape", "layer"];
const MIN_WEIGHT = 0;
const MAX_WEIGHT = 1000;
const OUTLIER_BAND = 200;

function cloneElement(element, changes = {}) {
  return {
    id: changes.id === undefined ? element.id : changes.id,
    name: changes.name === undefined ? element.name : changes.name,
    kind: changes.kind === undefined ? element.kind : changes.kind,
    tag: changes.tag === undefined ? element.tag : changes.tag,
    weight: changes.weight === undefined ? element.weight : changes.weight,
  };
}

function buildElement(fields) {
  const required = ["id", "name", "kind", "tag", "weight"];
  const keys = Object.keys(fields);
  if (keys.length !== required.length) return { ok: false, error: "ERR ARG" };
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return { ok: false, error: "ERR ARG" };
    }
  }
  if (!validId(fields.id) || !validText(fields.name) || !validText(fields.tag)
      || !validKind(fields.kind)) {
    return { ok: false, error: "ERR ARG" };
  }
  const parsed = parseInteger(fields.weight, MIN_WEIGHT, MAX_WEIGHT);
  if (!parsed.ok) return { ok: false, error: parsed.error };
  return {
    ok: true,
    element: {
      id: fields.id, name: fields.name, kind: fields.kind,
      tag: fields.tag, weight: parsed.value,
    },
  };
}

function validatePatch(patch) {
  const keys = Object.keys(patch);
  if (keys.length < 1) return "ERR ARG";
  if (patch.name !== undefined && !validText(patch.name)) return "ERR ARG";
  if (patch.tag !== undefined && !validText(patch.tag)) return "ERR ARG";
  if (patch.kind !== undefined && !validKind(patch.kind)) return "ERR ARG";
  if (patch.weight !== undefined) {
    const parsed = parseInteger(patch.weight, MIN_WEIGHT, MAX_WEIGHT);
    if (!parsed.ok) return parsed.error;
    patch.weight = parsed.value;
  }
  return null;
}

module.exports = {
  KINDS, MIN_WEIGHT, MAX_WEIGHT, OUTLIER_BAND, cloneElement, buildElement,
  validatePatch,
};
