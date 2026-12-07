"use strict";

const parser = require("./parser");
const store = require("./store");

function applyDoc(state, tokens) {
  if (tokens.length !== 4) {
    return parser.ERR_SYNTAX;
  }
  const docId = tokens[1];
  const docType = tokens[2];
  const title = tokens[3];
  if (!parser.isValidId(docId)) {
    return parser.ERR_ID;
  }
  if (!parser.isValidType(docType)) {
    return parser.ERR_TYPE;
  }
  if (!parser.isValidTitle(title)) {
    return parser.ERR_ARG;
  }
  if (store.findDoc(state, docId) !== null) {
    return parser.ERR_DUP;
  }
  if (state.order.length >= store.MAX_DOCS) {
    return parser.ERR_LIMIT;
  }
  store.appendDoc(state, { id: docId, type: docType, title: title,
    style: "NORMAL", blocks: [] });
  return null;
}

function applyAdd(state, tokens) {
  if (tokens.length !== 6) {
    return parser.ERR_SYNTAX;
  }
  const docId = tokens[1];
  const secId = tokens[2];
  const kind = tokens[3];
  const heading = tokens[5];
  if (!parser.isValidId(docId) || !parser.isValidId(secId)) {
    return parser.ERR_ID;
  }
  if (!parser.isValidKind(kind)) {
    return parser.ERR_TYPE;
  }
  const units = parser.isPlainInt(tokens[4], 1, 9999);
  if (units === null) {
    return parser.ERR_ARG;
  }
  if (!parser.isValidTitle(heading)) {
    return parser.ERR_ARG;
  }
  const doc = store.findDoc(state, docId);
  if (doc === null) {
    return parser.ERR_NOENT;
  }
  if (store.findBlock(doc, secId) !== null) {
    return parser.ERR_DUP;
  }
  if (doc.blocks.length >= store.MAX_BLOCKS) {
    return parser.ERR_LIMIT;
  }
  doc.blocks.push({ id: secId, kind: kind, units: units, heading: heading });
  return null;
}

function applyEdit(state, tokens) {
  if (tokens.length !== 4) {
    return parser.ERR_SYNTAX;
  }
  const docId = tokens[1];
  const secId = tokens[2];
  if (!parser.isValidId(docId) || !parser.isValidId(secId)) {
    return parser.ERR_ID;
  }
  const units = parser.isPlainInt(tokens[3], 1, 9999);
  if (units === null) {
    return parser.ERR_ARG;
  }
  const doc = store.findDoc(state, docId);
  if (doc === null) {
    return parser.ERR_NOENT;
  }
  const block = store.findBlock(doc, secId);
  if (block === null) {
    return parser.ERR_NOENT;
  }
  block.units = units;
  return null;
}

function applyDel(state, tokens) {
  if (tokens.length !== 3) {
    return parser.ERR_SYNTAX;
  }
  const docId = tokens[1];
  const secId = tokens[2];
  if (!parser.isValidId(docId) || !parser.isValidId(secId)) {
    return parser.ERR_ID;
  }
  const doc = store.findDoc(state, docId);
  if (doc === null) {
    return parser.ERR_NOENT;
  }
  const block = store.findBlock(doc, secId);
  if (block === null) {
    return parser.ERR_NOENT;
  }
  const index = doc.blocks.indexOf(block);
  doc.blocks.splice(index, 1);
  return null;
}

function applyLayout(state, tokens) {
  if (tokens.length !== 3) {
    return parser.ERR_SYNTAX;
  }
  const docId = tokens[1];
  const style = tokens[2];
  if (!parser.isValidId(docId)) {
    return parser.ERR_ID;
  }
  if (!parser.isValidStyle(style)) {
    return parser.ERR_TYPE;
  }
  const doc = store.findDoc(state, docId);
  if (doc === null) {
    return parser.ERR_NOENT;
  }
  doc.style = style;
  return null;
}

const MUTATORS = {
  DOC: applyDoc, ADD: applyAdd, EDIT: applyEdit, DEL: applyDel, LAYOUT: applyLayout
};

module.exports = { applyDoc, applyAdd, applyEdit, applyDel, applyLayout, MUTATORS };
