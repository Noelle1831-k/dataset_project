const ID_RE = /^[A-Za-z0-9_-]{1,24}$/;
const TEAM_RE = /^[A-Za-z0-9_.-]{1,24}$/;

function splitLine(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseIntToken(token) {
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  return Number.isSafeInteger(value) ? value : null;
}

function positiveInt(token) {
  const value = parseIntToken(token);
  return value !== null && value > 0 ? value : null;
}

function nonnegativeInt(token) {
  const value = parseIntToken(token);
  return value !== null && value >= 0 ? value : null;
}

function validId(token) {
  return typeof token === "string" && ID_RE.test(token);
}

function validTeam(token) {
  return typeof token === "string" && TEAM_RE.test(token);
}

function parseOutcome(token) {
  const value = token.toUpperCase();
  return value === "H" || value === "D" || value === "A" ? value : null;
}

function parseOdds(token) {
  const value = parseIntToken(token);
  return value !== null && value >= 101 && value <= 100000 ? value : null;
}

function parseForm(token) {
  const value = parseIntToken(token);
  return value !== null && value >= 0 && value <= 100 ? value : null;
}

module.exports = {
  splitLine,
  parseIntToken,
  positiveInt,
  nonnegativeInt,
  validId,
  validTeam,
  parseOutcome,
  parseOdds,
  parseForm,
};
