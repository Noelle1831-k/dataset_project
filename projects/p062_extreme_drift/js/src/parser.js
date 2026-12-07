function splitLine(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "+" || token[0] === "-") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  let value = 0;
  for (let index = start; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > 100000000) {
      return null;
    }
  }
  return token[0] === "-" ? -value : value;
}

function parseBounded(token, low, high) {
  const value = parseInteger(token);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (token === undefined || token === null || token.length === 0 || token.length > 16) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const letter = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!letter && !digit && code !== 95) {
      return false;
    }
  }
  return true;
}

module.exports = { splitLine, parseInteger, parseBounded, validId };
