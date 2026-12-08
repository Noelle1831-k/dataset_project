// Snippet factories, identifier policy and deterministic score computation.
"use strict";

const { CommandError, TEXT_RE } = require("./lexer");

const MAX_RECORDS = 512;
const MAX_ID_LEN = 16;
const MAX_TITLE = 80;
const MAX_BODY = 80;
const MAX_DESC = 120;
const MAX_TAGS = 8;
const MAX_TAG_LEN = 12;
const ID_RE = /^[A-Za-z0-9_-]+$/;
const TAG_RE = /^[A-Za-z0-9_-]+$/;

function validateId(value) {
  if (value.length < 1 || value.length > MAX_ID_LEN || !ID_RE.test(value)) {
    throw new CommandError("ARG");
  }
  return value;
}

function normalizeTags(raw) {
  const pieces = raw.split(",");
  if (pieces.length > MAX_TAGS) {
    throw new CommandError("ARG");
  }
  const tags = [];
  for (const piece of pieces) {
    const tag = piece.toLowerCase();
    if (tag.length < 1 || tag.length > MAX_TAG_LEN || !TAG_RE.test(tag)) {
      throw new CommandError("ARG");
    }
    if (!tags.includes(tag)) {
      tags.push(tag);
    }
  }
  return tags.sort();
}

function scoreFor(title, body, desc, tags) {
  return 3 * title.length + 2 * body.length + desc.length + 11 * tags.length;
}

function refreshSnippet(item) {
  item.score = scoreFor(item.title, item.body, item.desc, item.tags);
  return item.score;
}

function cloneSnippet(item) {
  return {
    id: item.id,
    title: item.title,
    body: item.body,
    desc: item.desc,
    tags: item.tags.slice(),
    rev: item.rev,
    seq: item.seq,
    score: item.score,
  };
}

function tagsText(item) {
  return item.tags.length ? item.tags.join(",") : "-";
}

function buildSnippet(id, title, body, desc, tags, seq) {
  validateId(id);
  if (title.length < 1 || title.length > MAX_TITLE || !TEXT_RE.test(title)) {
    throw new CommandError("ARG");
  }
  if (body.length < 1 || body.length > MAX_BODY || !TEXT_RE.test(body)) {
    throw new CommandError("ARG");
  }
  if (desc.length > MAX_DESC || !TEXT_RE.test(desc)) {
    throw new CommandError("ARG");
  }
  const item = { id, title, body, desc, tags: tags.slice(), rev: 0, seq, score: 0 };
  refreshSnippet(item);
  return item;
}

module.exports = {
  MAX_RECORDS,
  MAX_TITLE,
  MAX_BODY,
  MAX_DESC,
  MAX_TAGS,
  MAX_TAG_LEN,
  validateId,
  normalizeTags,
  scoreFor,
  buildSnippet,
  cloneSnippet,
  refreshSnippet,
  tagsText,
};
