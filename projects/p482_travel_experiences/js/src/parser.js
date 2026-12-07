const CATEGORIES = ["adventure", "culture", "cuisine", "wellness", "nature"];
const SORTED_CATEGORIES = ["adventure", "culture", "cuisine", "nature", "wellness"];
const FIELDS = ["name", "category", "locality", "duration", "cost", "seats", "rating"];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(tok, lo, hi) {
  if (typeof tok !== "string" || !/^[+-]?[0-9]+$/.test(tok)) {
    return null;
  }
  const value = Number(tok);
  if (!Number.isInteger(value) || value < lo || value > hi) {
    return null;
  }
  return value;
}

function validToken(tok) {
  return typeof tok === "string" && tok.length >= 1 && tok.length <= 24 &&
    /^[A-Za-z0-9_-]+$/.test(tok);
}

function validCategory(tok) {
  return CATEGORIES.indexOf(tok) >= 0;
}

function validField(tok) {
  return FIELDS.indexOf(tok) >= 0;
}

module.exports = {
  CATEGORIES,
  SORTED_CATEGORIES,
  FIELDS,
  tokenize,
  parseInteger,
  validToken,
  validCategory,
  validField,
};
