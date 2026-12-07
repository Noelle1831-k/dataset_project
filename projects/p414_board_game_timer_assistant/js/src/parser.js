function tokenize(line) {
  return line.trim().split(/\s+/).filter((word) => word.length > 0);
}

function parseInteger(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function validPlayerId(value, count) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= 1 && value <= count;
}

function validName(text) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const lower = code >= 97 && code <= 122;
    const upper = code >= 65 && code <= 90;
    const digit = code >= 48 && code <= 57;
    if (!lower && !upper && !digit && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function parseCommand(line) {
  const words = tokenize(line);
  if (words.length === 0) {
    return null;
  }
  return { command: words[0].toUpperCase(), args: words.slice(1) };
}

module.exports = {
  tokenize,
  parseInteger,
  inRange,
  validPlayerId,
  validName,
  parseCommand,
};
