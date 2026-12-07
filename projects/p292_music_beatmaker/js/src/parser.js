const ID_RE = /^[A-Za-z0-9_]{1,20}$/;
const SOUND_RE = /^[a-z0-9_]{1,16}$/;
const INT_RE = /^[+-]?[0-9]+$/;
const FIELDS = ["sound", "step", "vel"];

function tokenize(line) {
  const stripped = line.trim();
  if (!stripped) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseStrictInt(token) {
  if (!INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function isId(token) {
  return ID_RE.test(token);
}

function isSound(token) {
  return SOUND_RE.test(token);
}

function isField(token) {
  return FIELDS.includes(token);
}

function bounded(token, low, high) {
  const value = parseStrictInt(token);
  if (value === null) {
    return [null, "ARGS"];
  }
  if (value < low || value > high) {
    return [null, "RANGE"];
  }
  return [value, null];
}

module.exports = { tokenize, parseStrictInt, isId, isSound, isField, bounded };
