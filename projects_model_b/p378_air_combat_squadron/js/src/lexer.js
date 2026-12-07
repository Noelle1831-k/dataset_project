// Line tokenization and typed field decoding.
const ROLE_NAMES = ["FIGHTER", "INTERCEPTOR", "BOMBER"];
const STATUS_NAMES = ["ACTIVE", "DAMAGED", "DOWN"];
const FILTER_KEYS = ["role", "status", "min_score"];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || !/^-?\d+$/.test(token)) {
    throw new Error("integer");
  }
  const value = Number.parseInt(token, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new Error("range");
  }
  return value;
}

function parseIdent(token) {
  if (!/^[A-Za-z0-9_-]{1,8}$/.test(token || "")) {
    throw new Error("ident");
  }
  return token.toUpperCase();
}

function parseRole(token) {
  const role = String(token || "").toUpperCase();
  if (!ROLE_NAMES.includes(role)) {
    throw new Error("role");
  }
  return role;
}

function parseStatus(token) {
  const status = String(token || "").toUpperCase();
  if (!STATUS_NAMES.includes(status)) {
    throw new Error("status");
  }
  return status;
}

function parseFilter(tokens) {
  const fields = {};
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || !FILTER_KEYS.includes(parts[0])) {
      throw new Error("field");
    }
    const [key, raw] = parts;
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new Error("field");
    }
    if (key === "role") fields[key] = parseRole(raw);
    else if (key === "status") fields[key] = parseStatus(raw);
    else fields[key] = parseInteger(raw, 0, 1000000000);
  }
  if (Object.keys(fields).length === 0) {
    throw new Error("field");
  }
  return fields;
}

module.exports = { tokenize, parseInteger, parseIdent, parseRole, parseStatus, parseFilter };
