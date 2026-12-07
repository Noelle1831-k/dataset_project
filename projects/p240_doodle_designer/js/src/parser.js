"use strict";

function parseInteger(token, minimum, maximum) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0) {
    return null;
  }
  let sign = 1;
  let index = 0;
  if (token[0] === "+") {
    index = 1;
  } else if (token[0] === "-") {
    sign = -1;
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
    if (value > 100000000) {
      return null;
    }
    index += 1;
  }
  value *= sign;
  if (value < minimum || value > maximum) {
    return null;
  }
  return value;
}

function parseColor(token) {
  if (!token || token.length !== 7 || token[0] !== "#") {
    return null;
  }
  let value = 0;
  let index = 1;
  while (index < 7) {
    const ch = token[index].toUpperCase();
    let digit;
    if (ch >= "0" && ch <= "9") {
      digit = ch.charCodeAt(0) - 48;
    } else if (ch >= "A" && ch <= "F") {
      digit = ch.charCodeAt(0) - 55;
    } else {
      return null;
    }
    value = value * 16 + digit;
    index += 1;
  }
  return value;
}

function colorText(value) {
  const digits = "0123456789ABCDEF";
  let result = "#";
  let shift = 20;
  while (shift >= 0) {
    result += digits[(value >> shift) & 15];
    shift -= 4;
  }
  return result;
}

module.exports = { parseInteger, parseColor, colorText };
