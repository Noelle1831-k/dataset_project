"use strict";

const MAX_DOCS = 64;
const MAX_BLOCKS = 256;

const STYLE_CAPACITY = { COMPACT: 150, NORMAL: 120, WIDE: 96 };
const TYPE_BONUS = { LETTER: 5, MEMO: 10, REPORT: 15, SLIDES: 20 };

function newState() {
  return { docs: Object.create(null), order: [] };
}

function findDoc(state, docId) {
  if (!(docId in state.docs)) {
    return null;
  }
  return state.docs[docId];
}

function findBlock(doc, secId) {
  if (doc === null || doc === undefined) {
    return null;
  }
  for (let i = 0; i < doc.blocks.length; i += 1) {
    if (doc.blocks[i].id === secId) {
      return doc.blocks[i];
    }
  }
  return null;
}

function blockCost(kind, units) {
  if (kind === "TEXT") {
    return units * 2;
  }
  if (kind === "TABLE") {
    return units * 4 + 6;
  }
  return units * 5;
}

function docCost(doc) {
  let total = 0;
  for (let i = 0; i < doc.blocks.length; i += 1) {
    total += blockCost(doc.blocks[i].kind, doc.blocks[i].units);
  }
  return total;
}

function docScore(doc) {
  const total = docCost(doc);
  const bonus = TYPE_BONUS[doc.type] !== undefined ? TYPE_BONUS[doc.type] : 0;
  return total * 10 + doc.blocks.length * 7 + bonus + doc.title.length * 2;
}

function pageCapacity(doc) {
  const cap = STYLE_CAPACITY[doc.style];
  return cap !== undefined ? cap : STYLE_CAPACITY.NORMAL;
}

function copyState(state) {
  const docs = Object.create(null);
  for (let i = 0; i < state.order.length; i += 1) {
    const docId = state.order[i];
    const src = state.docs[docId];
    const blocks = src.blocks.map((block) => ({
      id: block.id, kind: block.kind, units: block.units, heading: block.heading
    }));
    docs[docId] = { id: src.id, type: src.type, title: src.title,
      style: src.style, blocks: blocks };
  }
  return { docs: docs, order: state.order.slice() };
}

function restoreState(state, snapshot) {
  state.docs = snapshot.docs;
  state.order = snapshot.order;
}

function appendDoc(state, doc) {
  state.docs[doc.id] = doc;
  state.order.push(doc.id);
}

function removeDoc(state, docId) {
  if (docId in state.docs) {
    delete state.docs[docId];
  }
  const index = state.order.indexOf(docId);
  if (index >= 0) {
    state.order.splice(index, 1);
  }
}

module.exports = {
  MAX_DOCS, MAX_BLOCKS, STYLE_CAPACITY, TYPE_BONUS,
  newState, findDoc, findBlock, blockCost, docCost, docScore,
  pageCapacity, copyState, restoreState, appendDoc, removeDoc
};
