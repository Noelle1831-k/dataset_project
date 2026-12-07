// Protocol tokenizer and typed decoders with explicit error returns.
const MAX_TOKENS = 9;
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return { command: null, pairs: Object.create(null), error: null, empty: true };
  }
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) {
    return { command: null, pairs: null, error: "SYNTAX", empty: false };
  }
  const command = parts[0].toUpperCase();
  const pairs = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    if (token.split("=").length !== 2) {
      return { command: null, pairs: null, error: "SYNTAX", empty: false };
    }
    const splitAt = token.indexOf("=");
    const key = token.slice(0, splitAt).toLowerCase();
    const value = token.slice(splitAt + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { command: null, pairs: null, error: "SYNTAX", empty: false };
    }
    pairs[key] = value;
  }
  return { command, pairs, error: null, empty: false };
}

function checkSchema(pairs, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(pairs)) {
    if (!allowed.has(key)) {
      return "ARG";
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      return "ARG";
    }
  }
  return null;
}

function decodeInt(text, low, high) {
  if (!text || text.length > 9) {
    return { value: null, error: "ARG" };
  }
  for (const ch of text) {
    if (ch < "0" || ch > "9") {
      return { value: null, error: "ARG" };
    }
  }
  const value = Number.parseInt(text, 10);
  if (value < low || value > high) {
    return { value: null, error: "ARG" };
  }
  return { value, error: null };
}

function decodeId(text) {
  if (!text || text.length > 16 || !ID_PATTERN.test(text)) {
    return { value: null, error: "ARG" };
  }
  return { value: text, error: null };
}

function decodeName(text) {
  if (!text || text.length > 24 || !ID_PATTERN.test(text)) {
    return { value: null, error: "ARG" };
  }
  return { value: text, error: null };
}

function decodeEnum(text, allowed) {
  if (!allowed.includes(text)) {
    return { value: null, error: "ARG" };
  }
  return { value: text, error: null };
}

function decodeCsv(text, limit) {
  const pieces = text.split(",");
  if (!pieces.length || pieces.length > limit) {
    return { value: null, error: "ARG" };
  }
  const values = [];
  for (const piece of pieces) {
    const decoded = decodeId(piece);
    if (decoded.error) {
      return { value: null, error: decoded.error };
    }
    if (values.includes(decoded.value)) {
      return { value: null, error: "ARG" };
    }
    values.push(decoded.value);
  }
  return { value: values, error: null };
}

module.exports = {
  tokenize, checkSchema, decodeInt, decodeId, decodeName, decodeEnum, decodeCsv,
};
