const TERRAINS = ["savanna", "delta", "highland"];
const TERRAIN_FACTOR = { savanna: 1, delta: 2, highland: 3 };

function parse_int(token) {
  if (!token) {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    if (token[0] === "-") {
      sign = -1;
    }
    index = 1;
  }
  if (index >= token.length) {
    return null;
  }
  let value = 0;
  while (index < token.length) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 1000000000) {
      value = 1000000001;
    }
    index += 1;
  }
  return value * sign;
}

function in_range(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function valid_terrain(token) {
  return TERRAINS.indexOf(token) >= 0;
}

function valid_word(token, maxLen, dash) {
  if (!token || token.length > maxLen) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const alnum = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
    if (!(alnum || ch === "_" || (dash && ch === "-"))) {
      return false;
    }
  }
  return true;
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

module.exports = { TERRAINS, TERRAIN_FACTOR, parse_int, in_range, valid_terrain, valid_word, tokenize };
