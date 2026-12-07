"use strict";
const { ProtocolError, parseInteger } = require("./lexer");
const MAX_ID = 1000000;
const MAX_VALUE = 1000000;
const TOKEN_PATTERN = /^[A-Za-z0-9_]{1,12}$/;

function validToken(text) {
  return typeof text === "string" && TOKEN_PATTERN.test(text);
}

function requireToken(text, code) {
  if (!validToken(text)) throw new ProtocolError(code);
  return text;
}

function createObservation(idText, group, valueText, tag) {
  const id = parseInteger(idText, 1, MAX_ID, "BAD_ID");
  const value = parseInteger(valueText, 0, MAX_VALUE, "BAD_VALUE");
  return {
    id,
    group: requireToken(group, "BAD_GROUP"),
    value,
    tag: requireToken(tag, "BAD_TAG"),
  };
}

function renderRow(record) {
  return `ROW id=${record.id} group=${record.group} value=${record.value} tag=${record.tag}`;
}

module.exports = { MAX_ID, MAX_VALUE, validToken, requireToken, createObservation, renderRow };
