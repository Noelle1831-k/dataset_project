"use strict";

const LANGS = ["c", "cpp", "go", "java", "js", "py", "rs", "sql"];
const SORTS = ["score", "id", "size"];
const ORDERS = ["asc", "desc"];

const SCORE_MIN = 0;
const SCORE_MAX = 10000;
const SIZE_MIN = 1;
const SIZE_MAX = 1000000;
const TAGS_MAX = 4;
const TAG_LEN_MAX = 12;
const ID_LEN_MAX = 24;

const LOWER = "abcdefghijklmnopqrstuvwxyz";
const DIGITS = "0123456789";
const ID_EXTRA = "_-";

function isId(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > ID_LEN_MAX) {
    return false;
  }
  for (let index = 0; index < value.length; index += 1) {
    const ch = value[index];
    if (LOWER.indexOf(ch) < 0 && DIGITS.indexOf(ch) < 0 && ID_EXTRA.indexOf(ch) < 0) {
      return false;
    }
  }
  return true;
}

function isTag(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > TAG_LEN_MAX) {
    return false;
  }
  for (let index = 0; index < value.length; index += 1) {
    const ch = value[index];
    if (LOWER.indexOf(ch) < 0 && DIGITS.indexOf(ch) < 0 && ID_EXTRA.indexOf(ch) < 0) {
      return false;
    }
  }
  return true;
}

function isLang(value) {
  return LANGS.indexOf(value) >= 0;
}

function isSort(value) {
  return SORTS.indexOf(value) >= 0;
}

function isOrder(value) {
  return ORDERS.indexOf(value) >= 0;
}

// Split, validate, de-duplicate and sort a comma separated tag list.
function canonicalTags(raw) {
  if (typeof raw !== "string" || raw === "") {
    return null;
  }
  const parts = raw.split(",");
  if (parts.length < 1 || parts.length > TAGS_MAX) {
    return null;
  }
  const accepted = [];
  for (let index = 0; index < parts.length; index += 1) {
    const part = parts[index];
    if (!isTag(part) || accepted.indexOf(part) >= 0) {
      return null;
    }
    accepted.push(part);
  }
  accepted.sort();
  return accepted;
}

function joinTags(tags) {
  if (!tags || tags.length === 0) {
    return "-";
  }
  return tags.join(",");
}

function createSnippet(sid, lang, tags, score, size, version) {
  const snippet = {
    sid,
    lang,
    tags: tags.slice(),
    score,
    size,
    version: version === undefined ? 1 : version,
    copy() {
      return createSnippet(this.sid, this.lang, this.tags, this.score, this.size, this.version);
    },
    snapshot() {
      return { sid: this.sid, lang: this.lang, tags: this.tags.slice(), score: this.score, size: this.size, version: this.version };
    },
    stamp() {
      return [this.sid, this.lang, this.score, this.size, joinTags(this.tags)].join("|");
    },
    rankRow() {
      return [this.sid, this.score, this.lang].join("|");
    },
  };
  return snippet;
}

function restoreSnippet(snapshot) {
  return createSnippet(snapshot.sid, snapshot.lang, snapshot.tags, snapshot.score, snapshot.size, snapshot.version);
}

module.exports = {
  LANGS,
  SORTS,
  ORDERS,
  SCORE_MIN,
  SCORE_MAX,
  SIZE_MIN,
  SIZE_MAX,
  TAGS_MAX,
  TAG_LEN_MAX,
  ID_LEN_MAX,
  isId,
  isTag,
  isLang,
  isSort,
  isOrder,
  canonicalTags,
  joinTags,
  createSnippet,
  restoreSnippet,
};
