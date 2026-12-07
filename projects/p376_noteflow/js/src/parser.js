const ID_RE = /^[a-z0-9_]+$/;
const TITLE_RE = /^[A-Za-z0-9_.\-]+$/;
const INT_RE = /^-?[0-9]+$/;

const TEMPLATES = ["plain", "grid", "dots"];
const COLORS = ["red", "blue", "green", "amber", "violet"];
const FONTS = ["sans", "serif", "mono"];
const FIELDS = ["title", "template", "color", "font", "priority"];

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  return text.split(/\s+/);
}

function parseIntRange(text, low, high) {
  if (!INT_RE.test(text)) {
    return null;
  }
  const value = Number(text);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  return text.length > 0 && text.length <= 24 && ID_RE.test(text);
}

function validTitle(text) {
  return text.length > 0 && text.length <= 32 && TITLE_RE.test(text);
}

function enumIndex(text, values) {
  for (let i = 0; i < values.length; i += 1) {
    if (text === values[i]) {
      return i;
    }
  }
  return -1;
}

function parseDepth(text) {
  return parseIntRange(text, 0, 64);
}

function parseMode(text) {
  return parseIntRange(text, 0, 1);
}

function validateField(field, value) {
  if (field === "title") {
    if (!validTitle(value)) {
      return { value: null, error: "TITLE" };
    }
    return { value, error: null };
  }
  if (field === "template") {
    const index = enumIndex(value, TEMPLATES);
    return index < 0 ? { value: null, error: "TEMPLATE" } : { value: index, error: null };
  }
  if (field === "color") {
    const index = enumIndex(value, COLORS);
    return index < 0 ? { value: null, error: "COLOR" } : { value: index, error: null };
  }
  if (field === "font") {
    const index = enumIndex(value, FONTS);
    return index < 0 ? { value: null, error: "FONT" } : { value: index, error: null };
  }
  if (field === "priority") {
    const number = parseIntRange(value, 1, 100);
    return number === null ? { value: null, error: "PRIORITY" } : { value: number, error: null };
  }
  return { value: null, error: "FIELD" };
}

module.exports = {
  ID_RE, TITLE_RE, INT_RE, TEMPLATES, COLORS, FONTS, FIELDS,
  tokenize, parseIntRange, validId, validTitle, enumIndex,
  parseDepth, parseMode, validateField,
};
