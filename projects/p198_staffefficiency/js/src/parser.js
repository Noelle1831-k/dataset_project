class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const tokens = [];
  let current = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function isWordChar(ch) {
  if (ch >= "a" && ch <= "z") {
    return true;
  }
  if (ch >= "A" && ch <= "Z") {
    return true;
  }
  if (ch >= "0" && ch <= "9") {
    return true;
  }
  return ch === "_" || ch === "-";
}

function parseIntRange(token, low, high) {
  if (token.length === 0) {
    throw new ParseError("ARG");
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    throw new ParseError("ARG");
  }
  for (let i = start; i < token.length; i += 1) {
    if (token[i] < "0" || token[i] > "9") {
      throw new ParseError("ARG");
    }
  }
  const value = parseInt(token, 10);
  if (value < low || value > high) {
    throw new ParseError("ARG");
  }
  return value;
}

function parseWord(token, maxLen = 16) {
  if (token.length < 1 || token.length > maxLen) {
    throw new ParseError("ARG");
  }
  for (const ch of token) {
    if (!isWordChar(ch)) {
      throw new ParseError("ARG");
    }
  }
  return token;
}

function requireCount(tokens, count) {
  if (tokens.length !== count) {
    throw new ParseError("ARG");
  }
}

module.exports = {
  ParseError,
  splitLine,
  isWordChar,
  parseIntRange,
  parseWord,
  requireCount,
};
