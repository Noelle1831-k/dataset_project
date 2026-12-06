const STATUSES = ["plan", "active", "progressing", "done"];
const FIELDS = ["title", "priority", "duration", "slot", "progress"];

function parseLine(raw) {
  const text = raw.replace(/\r/g, "").trim();
  if (text.length === 0) {
    return { skip: true };
  }
  const tokens = text.split(/\s+/);
  return { skip: false, cmd: tokens[0], args: tokens.slice(1) };
}

function isStatus(name) {
  return STATUSES.indexOf(name) >= 0;
}

function isField(name) {
  return FIELDS.indexOf(name) >= 0;
}

function parseStart(token) {
  if (token === undefined || token.length === 0) {
    return -1;
  }
  let i = 0;
  if (token[0] === "-" || token[0] === "+") {
    if (token.length === 1) {
      return -1;
    }
    i = 1;
  }
  while (i < token.length) {
    const ch = token.charCodeAt(i);
    if (ch < 48 || ch > 57) {
      return -1;
    }
    i++;
  }
  return i;
}

function parseInteger(token) {
  const start = parseStart(token);
  if (start < 0) {
    return null;
  }
  if (token[0] === "+") {
    return parseInt(token.slice(1), 10);
  }
  return parseInt(token, 10);
}

function checkRange(value, lo, hi) {
  return value !== null && value !== undefined && value >= lo && value <= hi;
}

function fmt2(value) {
  const v = Math.abs(value) < 1e-9 ? 0.0 : value;
  return v.toFixed(2);
}

module.exports = { STATUSES, FIELDS, parseLine, isStatus, isField, parseInteger, checkRange, fmt2 };
