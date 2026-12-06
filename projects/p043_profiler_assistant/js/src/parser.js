function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function isBlank(line) {
  return line.trim() === "";
}

function isAsciiDigits(body) {
  if (body === "") {
    return false;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseIntStrict(token, lo, hi) {
  if (typeof token !== "string" || token === "") {
    return null;
  }
  let body = token;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (!isAsciiDigits(body)) {
    return null;
  }
  if (body.length > 18) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseIdent(token) {
  if (typeof token !== "string" || token === "") {
    return null;
  }
  if (token.length > 64) {
    return null;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (ch === "|" || ch === " ") {
      return null;
    }
    if (ch.charCodeAt(0) < 33) {
      return null;
    }
  }
  return token;
}

function boundedPair(loToken, hiToken, lo, hi) {
  const first = parseIntStrict(loToken, lo, hi);
  const second = parseIntStrict(hiToken, lo, hi);
  if (first === null || second === null) {
    return null;
  }
  if (first > second) {
    return null;
  }
  return [first, second];
}

module.exports = { tokenize, isBlank, parseIntStrict, parseIdent, boundedPair };
