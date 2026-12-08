"use strict";

const {
  STYLES,
  createLexError,
  decodeInt,
  decodeStyle,
  decodeTags,
  decodeText
} = require("./lexer");

const DEFAULT_CATEGORY = "-";
const MAX_RATING = 100;
const MAX_USES = 1000000;

function createFilter(fid, name, category, style, rating, tags, uses) {
  // Construct an immutable-shaped record whose copies never alias tag arrays.
  return {
    fid,
    name,
    category,
    style,
    rating,
    tags: tags.slice(),
    uses: uses === undefined ? 0 : uses,
    tagText() {
      return this.tags.length === 0 ? "-" : this.tags.join(",");
    },
    categoryText() {
      return this.category.length === 0 ? DEFAULT_CATEGORY : this.category;
    },
    toRow() {
      return [
        this.fid,
        this.style,
        String(this.rating),
        String(this.uses),
        this.categoryText(),
        this.tagText()
      ].join(" ");
    }
  };
}

function cloneFilter(record) {
  // Copy a record so journal snapshots stay independent from live state.
  if (record === null || record === undefined) {
    return null;
  }
  return createFilter(
    record.fid,
    record.name,
    record.category,
    record.style,
    record.rating,
    record.tags,
    record.uses
  );
}

function checkId(raw) {
  // Validate an identifier: bounded alphanumerics plus "_" and "-".
  if (raw.length === 0 || raw.length > 64) {
    throw createLexError("BAD_SYNTAX");
  }
  if (!/^[A-Za-z0-9_-]+$/.test(raw)) {
    throw createLexError("BAD_SYNTAX");
  }
  return raw;
}

function checkRating(raw) {
  // Coerce lexer range failures into the domain specific rating code.
  try {
    return decodeInt(raw, 0, MAX_RATING);
  } catch (err) {
    throw createLexError("BAD_RATING");
  }
}

function checkUses(raw) {
  // Coerce lexer range failures into the domain specific uses code.
  try {
    return decodeInt(raw, 0, MAX_USES);
  } catch (err) {
    throw createLexError("BAD_USES");
  }
}

function buildFilter(fields) {
  // Decode a REGISTER field map into a validated record.
  const fid = checkId(fields.id === undefined ? "" : fields.id);
  const name = decodeText(fields.name === undefined ? "-" : fields.name, true);
  const category = decodeText(
    fields.category === undefined ? DEFAULT_CATEGORY : fields.category,
    true
  );
  const style = decodeStyle(fields.style === undefined ? "" : fields.style);
  const rating = checkRating(fields.rating === undefined ? "" : fields.rating);
  const tags = decodeTags(fields.tags === undefined ? "-" : fields.tags);
  const uses = fields.uses === undefined ? 0 : checkUses(fields.uses);
  return createFilter(fid, name, category, style, rating, tags, uses);
}

function styleOrder(style) {
  // Report the fixed enum position of a style for deterministic ordering.
  const index = STYLES.indexOf(style);
  return index < 0 ? STYLES.length : index;
}

module.exports = {
  DEFAULT_CATEGORY,
  MAX_RATING,
  MAX_USES,
  STYLES,
  createFilter,
  cloneFilter,
  checkId,
  checkRating,
  checkUses,
  buildFilter,
  styleOrder,
  decodeTags,
  decodeStyle,
  decodeText
};
