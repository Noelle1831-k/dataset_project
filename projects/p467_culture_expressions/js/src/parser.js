"use strict";

const FORMS = ["music", "dance", "art", "story"];
const FIELDS = ["culture", "form", "title", "duration", "rating"];

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseUint(text) {
  if (!text || text.length === 0) {
    return null;
  }
  for (let pos = 0; pos < text.length; pos += 1) {
    const ch = text[pos];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value > 1000000) {
    return null;
  }
  return value;
}

function validToken(text, limit) {
  if (text.length === 0 || text.length > limit) {
    return false;
  }
  for (let pos = 0; pos < text.length; pos += 1) {
    const ch = text[pos];
    const alnum = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9");
    if (pos === 0 && !alnum) {
      return false;
    }
    if (!alnum && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validId(text) {
  return validToken(text, 20);
}

function validName(text) {
  return validToken(text, 20);
}

function validTitle(text) {
  return validToken(text, 32);
}

function validForm(text) {
  return FORMS.includes(text);
}

function fieldIndex(text) {
  return FIELDS.indexOf(text);
}

function splitFilter(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) {
    return [null, null];
  }
  return [token.slice(0, at), token.slice(at + 1)];
}

module.exports = {
  FORMS,
  FIELDS,
  tokenize,
  parseUint,
  validToken,
  validId,
  validName,
  validTitle,
  validForm,
  fieldIndex,
  splitFilter,
};
