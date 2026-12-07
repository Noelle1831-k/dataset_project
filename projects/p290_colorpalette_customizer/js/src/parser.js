function cleanLine(line) {
  return line.trim();
}

function splitTokens(line) {
  return line.split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(text) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || Math.abs(value) > 1000000) {
    return null;
  }
  return value;
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function asciiLetter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function asciiDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function validId(text) {
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  let i = 0;
  while (i < text.length) {
    const ch = text[i];
    if (!asciiLetter(ch) && !asciiDigit(ch) && ch !== "_") {
      return false;
    }
    i += 1;
  }
  return true;
}

function validName(text) {
  if (text.length < 1 || text.length > 24) {
    return false;
  }
  let i = 0;
  while (i < text.length) {
    const ch = text[i];
    if (!asciiLetter(ch) && !asciiDigit(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
    i += 1;
  }
  return true;
}

function parseHex(text) {
  if (!/^#[0-9A-Fa-f]{6}$/.test(text)) {
    return null;
  }
  return [
    parseInt(text.slice(1, 3), 16),
    parseInt(text.slice(3, 5), 16),
    parseInt(text.slice(5, 7), 16),
  ];
}

function byteHex(value) {
  const code = value.toString(16).toUpperCase();
  return code.length === 1 ? "0" + code : code;
}

function formatHex(r, g, b) {
  return "#" + byteHex(r) + byteHex(g) + byteHex(b);
}

module.exports = {
  cleanLine,
  splitTokens,
  parseInteger,
  inRange,
  validId,
  validName,
  parseHex,
  formatHex,
};
