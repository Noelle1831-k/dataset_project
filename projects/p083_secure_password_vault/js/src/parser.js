"use strict";

const MAX_ID_DIGITS = 9;
const PASSWORD_MIN = 1;
const PASSWORD_MAX = 64;
const NAME_MAX = 20;
const SITE_MAX = 40;
const SEARCH_MAX = 32;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseUint(token, low, high) {
  if (token === undefined || token === null) {
    return null;
  }
  if (token.length === 0 || token.length > MAX_ID_DIGITS) {
    return null;
  }
  let value = 0;
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > high) {
      return null;
    }
  }
  if (value < low) {
    return null;
  }
  return value;
}

function isAlnum(code) {
  if (code >= 97 && code <= 122) {
    return true;
  }
  if (code >= 65 && code <= 90) {
    return true;
  }
  return code >= 48 && code <= 57;
}

function validVaultName(token) {
  if (token === undefined || token.length === 0 || token.length > NAME_MAX) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (!isAlnum(code) && code !== 95) {
      return false;
    }
  }
  return true;
}

function validSite(token) {
  if (token === undefined || token.length === 0 || token.length > SITE_MAX) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const punctuation = code === 46 || code === 45 || code === 95;
    if (!isAlnum(code) && !punctuation) {
      return false;
    }
  }
  return true;
}

function validSearch(token) {
  if (token === undefined || token.length === 0 || token.length > SEARCH_MAX) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function validPassword(token) {
  if (token === undefined) {
    return false;
  }
  const size = token.length;
  if (size < PASSWORD_MIN || size > PASSWORD_MAX) {
    return false;
  }
  for (let index = 0; index < size; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function charClass(ch) {
  const code = ch.charCodeAt(0);
  if (code >= 97 && code <= 122) {
    return 0;
  }
  if (code >= 65 && code <= 90) {
    return 1;
  }
  if (code >= 48 && code <= 57) {
    return 2;
  }
  return 3;
}

function modeClasses(mode) {
  if (mode === undefined || mode.length === 0 || mode.length > 4) {
    return null;
  }
  const ids = [];
  for (let index = 0; index < mode.length; index += 1) {
    let cid = -1;
    if (mode[index] === "L") {
      cid = 0;
    } else if (mode[index] === "U") {
      cid = 1;
    } else if (mode[index] === "D") {
      cid = 2;
    } else if (mode[index] === "S") {
      cid = 3;
    } else {
      return null;
    }
    if (ids.indexOf(cid) < 0) {
      ids.push(cid);
    }
  }
  return ids;
}

module.exports = {
  MAX_ID_DIGITS,
  PASSWORD_MIN,
  PASSWORD_MAX,
  NAME_MAX,
  SITE_MAX,
  tokenize,
  parseUint,
  validVaultName,
  validSite,
  validSearch,
  validPassword,
  charClass,
  modeClasses,
};
