// Strict line and expression tokenizer for the calculator CLI.
const MAX_INPUT = 1e12;

class LexError extends Error {
  constructor(message) {
    super(message);
    this.name = "LexError";
  }
}

function splitLine(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseIntStrict(text) {
  if (!text || !/^[+-]?\d+$/.test(text)) {
    throw new LexError("bad integer");
  }
  const digits = text.replace(/^[+-]/, "");
  if (digits.length > 15) {
    throw new LexError("integer overflow");
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_INPUT) {
    throw new LexError("integer overflow");
  }
  return value;
}

function isIdentifier(text) {
  return typeof text === "string" && /^[A-Za-z][A-Za-z0-9_]{0,23}$/.test(text);
}

function tokenize(expr) {
  const tokens = [];
  let index = 0;
  while (index < expr.length) {
    const ch = expr[index];
    if (/\s/.test(ch)) {
      index += 1;
    } else if (/\d/.test(ch)) {
      let end = index + 1;
      while (end < expr.length && /\d/.test(expr[end])) end += 1;
      tokens.push({ kind: "NUM", text: expr.slice(index, end) });
      index = end;
    } else if (/[A-Za-z_]/.test(ch)) {
      let end = index + 1;
      while (end < expr.length && /[A-Za-z0-9_]/.test(expr[end])) end += 1;
      tokens.push({ kind: "IDENT", text: expr.slice(index, end) });
      index = end;
    } else {
      const kind = ch === "(" ? "LP" : ch === ")" ? "RP" :
        ch === "," ? "COMMA" : "+-*/%^".includes(ch) ? "OP" : null;
      if (kind === null) throw new LexError("unknown character");
      tokens.push({ kind, text: ch });
      index += 1;
    }
  }
  tokens.push({ kind: "EOF", text: "" });
  return tokens;
}

function normalized(tokens) {
  return tokens.filter((token) => token.kind !== "EOF")
    .map((token) => token.text).join("");
}

module.exports = { LexError, splitLine, parseIntStrict, isIdentifier, tokenize, normalized };
