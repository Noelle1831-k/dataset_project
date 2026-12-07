// Line tokenizer and typed primitive decoders for the art ledger.
const INT_RE = /^-?[0-9]+$/;
const ID_RE = /^[A-Z0-9_]{1,16}$/;
const MAX_TOKENS = 24;

function decodeInt(raw) {
  if (raw === undefined || raw === null || typeof raw !== "string" || !INT_RE.test(raw)) {
    return null;
  }
  const value = Number(raw);
  return Number.isSafeInteger(value) ? value : null;
}

function validateId(raw) {
  if (raw === undefined || raw === null) {
    return null;
  }
  const text = String(raw).toUpperCase();
  return ID_RE.test(text) ? text : null;
}

function parseLine(line) {
  const text = String(line).trim();
  if (!text || text.length > 512) {
    return null;
  }
  const parts = text.split(/\s+/);
  if (!parts.length || parts.length > MAX_TOKENS) {
    return null;
  }
  const cmd = parts[0].toUpperCase();
  const fields = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
      return null;
    }
    const key = pieces[0].toLowerCase();
    if (key in fields) {
      return null;
    }
    fields[key] = pieces[1];
  }
  return { cmd, fields };
}

module.exports = { decodeInt, validateId, parseLine };
