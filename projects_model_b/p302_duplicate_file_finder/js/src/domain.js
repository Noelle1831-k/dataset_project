"use strict";

const lexer = require("./lexer");

const ID_CHARS = new Set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-".split(""));
const NAME_CHARS = new Set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-".split(""));
const PATH_CHARS = new Set([...NAME_CHARS, "/"]);
const MAX_SIZE = 2000000000;
const MAX_ACTIVE = 1000;
const MAX_TOP = 20;
const MAX_LIMIT = 50;
const MAX_ROLLBACK = 1000;

function validId(raw) {
  return lexer.checkText(raw, ID_CHARS, 1, 16);
}

function validName(raw) {
  return lexer.checkText(raw, NAME_CHARS, 1, 32);
}

function validHash(raw) {
  if (typeof raw !== "string" || raw.length !== 8 || ![...raw].every((ch) => lexer.HEX.has(ch))) {
    throw new lexer.ProtocolError("ERR ARG");
  }
  return raw;
}

function validPath(raw) {
  if (!raw.startsWith("/") || raw.includes("//")) throw new lexer.ProtocolError("ERR ARG");
  return lexer.checkText(raw, PATH_CHARS, 1, 80);
}

function createRecord(fields) {
  for (const key of ["id", "name", "size", "hash"]) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new lexer.ProtocolError("ERR ARG");
  }
  const name = validName(fields.name);
  return {
    id: validId(fields.id), name,
    size: lexer.parseUint(fields.size, 0, MAX_SIZE),
    hash: validHash(fields.hash),
    path: fields.path === undefined ? "/" + name : validPath(fields.path),
  };
}

function updateRecord(record, fields) {
  return {
    id: record.id,
    name: fields.name === undefined ? record.name : validName(fields.name),
    size: fields.size === undefined ? record.size : lexer.parseUint(fields.size, 0, MAX_SIZE),
    hash: fields.hash === undefined ? record.hash : validHash(fields.hash),
    path: fields.path === undefined ? record.path : validPath(fields.path),
  };
}

function fileLine(record, withSize = false) {
  if (withSize) {
    return `FILE id=${record.id} name=${record.name} size=${record.size} hash=${record.hash} path=${record.path}`;
  }
  return `FILE id=${record.id} name=${record.name} path=${record.path}`;
}

function compareText(a, b) {
  return a < b ? -1 : a > b ? 1 : 0;
}

function sortFiles(records) {
  return records.slice().sort((a, b) => compareText(a.name, b.name) || compareText(a.path, b.path) || compareText(a.id, b.id));
}

module.exports = { NAME_CHARS, MAX_SIZE, MAX_ACTIVE, MAX_TOP, MAX_LIMIT, MAX_ROLLBACK, validId, validName, validHash, validPath, createRecord, updateRecord, fileLine, sortFiles, compareText };
