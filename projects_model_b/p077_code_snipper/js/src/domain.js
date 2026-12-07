"use strict";

const { CliError, rejectUnknown, requireFields } = require("./lexer");

const LANGUAGES = ["c", "cpp", "cs", "go", "java", "js", "php", "py", "rb", "rs", "ts"];
const MAX_ID = 1000000000;
const MAX_LINES = 1000000;
const MAX_TAGS = 8;
const TAG_MAX = 24;
const TITLE_MAX = 64;

function normalizeTags(raw) {
  if (raw === "" || raw === "-") return "";
  const pieces = raw.split(",");
  if (pieces.length === 0 || pieces.length > MAX_TAGS) throw new CliError("BAD_TAGS");
  const seen = new Set();
  for (const tag of pieces) {
    if (tag.length === 0 || tag.length > TAG_MAX || !/^[A-Za-z0-9_-]+$/.test(tag)) {
      throw new CliError("BAD_TAGS");
    }
    if (seen.has(tag)) throw new CliError("BAD_TAGS");
    seen.add(tag);
  }
  return Array.from(seen).sort().join(",");
}

function validateLang(raw) {
  const lang = raw.toLowerCase();
  if (!LANGUAGES.includes(lang)) throw new CliError("BAD_LANG");
  return lang;
}

function validateTitle(raw) {
  if (raw.length === 0 || raw.length > TITLE_MAX || !/^[A-Za-z0-9_.:+\/-]+$/.test(raw)) {
    throw new CliError("BAD_ARG");
  }
  return raw;
}

function buildSnippet(fields, ident) {
  rejectUnknown(fields, ["id", "lang", "title", "tags", "lines", "quality"]);
  requireFields(fields, ["lang", "title", "tags", "lines", "quality"]);
  if (!/^[0-9]+$/.test(fields.lines) || !/^[0-9]+$/.test(fields.quality)) {
    throw new CliError("BAD_ARG");
  }
  const lines = Number(fields.lines);
  const quality = Number(fields.quality);
  if (lines > MAX_LINES || quality > 100) throw new CliError("BAD_ARG");
  return {
    ident,
    lang: validateLang(fields.lang),
    title: validateTitle(fields.title),
    tags: normalizeTags(fields.tags),
    lines,
    quality,
  };
}

function applyUpdate(old, fields) {
  const allowed = ["lang", "title", "tags", "lines", "quality"];
  rejectUnknown(fields, allowed);
  const keys = Object.keys(fields);
  if (keys.length === 0) throw new CliError("BAD_ARG");
  const fresh = { ...old };
  if (fields.lang !== undefined) fresh.lang = validateLang(fields.lang);
  if (fields.title !== undefined) fresh.title = validateTitle(fields.title);
  if (fields.tags !== undefined) fresh.tags = normalizeTags(fields.tags);
  if (fields.lines !== undefined) {
    if (!/^[0-9]+$/.test(fields.lines)) throw new CliError("BAD_ARG");
    fresh.lines = Number(fields.lines);
  }
  if (fields.quality !== undefined) {
    if (!/^[0-9]+$/.test(fields.quality)) throw new CliError("BAD_ARG");
    fresh.quality = Number(fields.quality);
  }
  if (fresh.lines > MAX_LINES || fresh.quality > 100) throw new CliError("BAD_ARG");
  return fresh;
}

function tagList(snippet) {
  return snippet.tags.length === 0 ? [] : snippet.tags.split(",");
}

module.exports = {
  LANGUAGES, MAX_ID, MAX_LINES, MAX_TAGS, TAG_MAX, TITLE_MAX,
  normalizeTags, validateLang, validateTitle, buildSnippet, applyUpdate, tagList,
};
