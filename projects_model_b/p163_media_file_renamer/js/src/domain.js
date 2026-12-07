"use strict";
// Media entities, filename splitting and field invariants.
const lexer = require("./lexer");

const KINDS = ["audio", "image", "video"];
const FIELDS = ["name", "kind", "size", "folder"];
const FILE_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-";

function createMediaFile(fid, name, kind, size, folder) {
  return { fid, name, kind, size, folder };
}

function cloneRecord(record) {
  return createMediaFile(record.fid, record.name, record.kind, record.size, record.folder);
}

function splitName(name) {
  const dot = name.lastIndexOf(".");
  if (dot <= 0) {
    return { stem: null, ext: null };
  }
  const stem = name.slice(0, dot);
  const ext = name.slice(dot + 1);
  if (!stem || !ext || ext.length > 5 || !/^[A-Za-z0-9]+$/.test(ext)) {
    return { stem: null, ext: null };
  }
  return { stem, ext };
}

function validName(name) {
  if (!name || name.length > 60 || !lexer.charsOk(name, FILE_CHARS)) {
    return false;
  }
  const parts = splitName(name);
  return parts.stem !== null && parts.stem.length <= 55;
}

function validId(fid) {
  return lexer.parseId(fid).error === null;
}

function buildRecord(fid, name, kind, size, folder) {
  if (!validId(fid) || !validName(name)) {
    return { record: null, error: "VALUE" };
  }
  if (!KINDS.includes(kind) || size < 0 || size > lexer.MAX_SIZE) {
    return { record: null, error: "VALUE" };
  }
  if (lexer.parseFolder(folder).error !== null) {
    return { record: null, error: "VALUE" };
  }
  return { record: createMediaFile(fid, name, kind, size, folder), error: null };
}

function decodeField(field, raw) {
  if (field === "name") {
    return validName(raw)
      ? { value: raw, error: null }
      : { value: null, error: "VALUE" };
  }
  if (field === "kind") {
    return lexer.parseEnum(raw, KINDS);
  }
  if (field === "size") {
    return lexer.parseSize(raw);
  }
  if (field === "folder") {
    return lexer.parseFolder(raw);
  }
  return { value: null, error: "ARG" };
}

function assignField(record, field, value) {
  if (field === "name") {
    record.name = value;
  } else if (field === "kind") {
    record.kind = value;
  } else if (field === "size") {
    record.size = value;
  } else {
    record.folder = value;
  }
}

module.exports = {
  KINDS,
  FIELDS,
  FILE_CHARS,
  createMediaFile,
  cloneRecord,
  splitName,
  validName,
  buildRecord,
  decodeField,
  assignField
};
