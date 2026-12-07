"use strict";

// Predicate filtering, total ordering, and bounded top-K selection.
const { EFFECTS, frameText, photoArea } = require("./domain");
const { ProtocolError, parseIdentifier, parseInteger, requireExact } = require("./lexer");

const MAX_AREA = 100000000;
const SORT_MODES = ["area", "width", "height", "slot", "id"];

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function compareLayers(left, right, mode) {
  let diff = 0;
  if (mode === "area") {
    diff = photoArea(right) - photoArea(left);
  } else if (mode === "width") {
    diff = right.w - left.w;
  } else if (mode === "height") {
    diff = right.h - left.h;
  } else if (mode === "slot") {
    diff = left.slot - right.slot;
  } else {
    diff = compareText(left.id, right.id);
  }
  if (diff !== 0) {
    return diff;
  }
  diff = compareText(left.templateId, right.templateId);
  if (diff !== 0) {
    return diff;
  }
  if (left.slot !== right.slot) {
    return left.slot - right.slot;
  }
  return compareText(left.id, right.id);
}

function parseFilter(fields) {
  const allowed = ["template", "effect", "min_w", "max_w", "min_area",
    "max_area", "sort", "limit"];
  requireExact(fields, [], allowed);
  const result = {
    templateId: null,
    effect: null,
    minW: 0,
    maxW: 10000,
    minArea: 0,
    maxArea: MAX_AREA,
    sort: "area",
    limit: 20,
  };
  if (fields.template !== undefined) {
    result.templateId = parseIdentifier(fields.template);
  }
  if (fields.effect !== undefined) {
    const effect = fields.effect.toLowerCase();
    if (!EFFECTS.includes(effect)) {
      throw new ProtocolError("BAD_ARG");
    }
    result.effect = effect;
  }
  if (fields.min_w !== undefined) {
    result.minW = parseInteger(fields.min_w, 0, 10000);
  }
  if (fields.max_w !== undefined) {
    result.maxW = parseInteger(fields.max_w, 0, 10000);
  }
  if (fields.min_area !== undefined) {
    result.minArea = parseInteger(fields.min_area, 0, MAX_AREA);
  }
  if (fields.max_area !== undefined) {
    result.maxArea = parseInteger(fields.max_area, 0, MAX_AREA);
  }
  if (result.minW > result.maxW || result.minArea > result.maxArea) {
    throw new ProtocolError("BAD_ARG");
  }
  if (fields.sort !== undefined) {
    const mode = fields.sort.toLowerCase();
    if (!SORT_MODES.includes(mode)) {
      throw new ProtocolError("BAD_ARG");
    }
    result.sort = mode;
  }
  if (fields.limit !== undefined) {
    result.limit = parseInteger(fields.limit, 1, 100);
  }
  return result;
}

function selectLayers(photos, fields) {
  const rule = parseFilter(fields);
  const matched = [];
  for (const photo of photos) {
    if (rule.templateId !== null && photo.templateId !== rule.templateId) {
      continue;
    }
    if (rule.effect !== null && photo.effect !== rule.effect) {
      continue;
    }
    const area = photoArea(photo);
    if (photo.w < rule.minW || photo.w > rule.maxW ||
        area < rule.minArea || area > rule.maxArea) {
      continue;
    }
    matched.push(photo);
  }
  matched.sort((left, right) => compareLayers(left, right, rule.sort));
  return matched.slice(0, rule.limit);
}

function renderPhoto(photo) {
  return `PHOTO id=${photo.id} template=${photo.templateId}` +
    ` slot=${photo.slot} frame=${frameText(photo)}` +
    ` border=${photo.border} effect=${photo.effect} area=${photoArea(photo)}`;
}

module.exports = {
  MAX_AREA,
  SORT_MODES,
  compareLayers,
  parseFilter,
  renderPhoto,
  selectLayers,
};
