"use strict";

const NAME_LIMIT = 16;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (text[0] === "-") {
    if (text.length === 1) {
      return null;
    }
    start = 1;
    sign = -1;
  } else if (text[0] === "+") {
    return null;
  }
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text.slice(start));
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return sign < 0 ? -value : value;
}

function validName(name) {
  if (name === undefined || name === null) {
    return false;
  }
  if (name.length < 1 || name.length > NAME_LIMIT) {
    return false;
  }
  const first = name.charCodeAt(0);
  if (!((first >= 65 && first <= 90) || (first >= 97 && first <= 122))) {
    return false;
  }
  for (let index = 1; index < name.length; index += 1) {
    const code = name.charCodeAt(index);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && code !== 95) {
      return false;
    }
  }
  return true;
}

function parseClasses(text) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  let mask = 0;
  for (let index = 0; index < text.length; index += 1) {
    let bit = 0;
    if (text[index] === "u") {
      bit = 1;
    } else if (text[index] === "l") {
      bit = 2;
    } else if (text[index] === "d") {
      bit = 4;
    } else if (text[index] === "s") {
      bit = 8;
    } else {
      return null;
    }
    if ((mask & bit) !== 0) {
      return null;
    }
    mask |= bit;
  }
  return mask;
}

function classesText(mask) {
  let text = "";
  if ((mask & 1) !== 0) {
    text += "u";
  }
  if ((mask & 2) !== 0) {
    text += "l";
  }
  if ((mask & 4) !== 0) {
    text += "d";
  }
  if ((mask & 8) !== 0) {
    text += "s";
  }
  return text;
}

function parseFlag(text) {
  if (text === "0") {
    return 0;
  }
  if (text === "1") {
    return 1;
  }
  return null;
}

function validPassword(text) {
  if (text === undefined || text === null || text.length < 1 || text.length > 128) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

module.exports = {
  NAME_LIMIT,
  tokenize,
  parseIntStrict,
  validName,
  parseClasses,
  classesText,
  parseFlag,
  validPassword,
};
