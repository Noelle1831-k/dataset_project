"use strict";

const { Card, MAX_CARDS } = require("./store");

function addCard(store, cid, category, difficulty, minutes, score, title) {
  if (store.find(cid) !== null) {
    return "ERR DUP";
  }
  if (store.count() >= MAX_CARDS) {
    return "ERR CAP";
  }
  const card = new Card(cid, category, difficulty, minutes, score, title);
  const placed = store.insert(card);
  if (!placed) {
    return "ERR CAP";
  }
  return "OK " + cid + " " + String(store.count());
}

function updateCard(store, cid, difficulty, minutes, score, title) {
  const card = store.find(cid);
  if (card === null) {
    return "ERR MISSING";
  }
  card.difficulty = difficulty;
  card.minutes = minutes;
  card.score = score;
  if (title !== null && title.length > 0) {
    card.title = title;
  }
  return "OK " + cid + " " + String(store.count());
}

function deleteCard(store, cid) {
  const removed = store.remove(cid);
  if (removed === null) {
    return "ERR MISSING";
  }
  return "OK " + cid + " " + String(store.count());
}

function validateTitle(title) {
  if (title === null || title === undefined) {
    return false;
  }
  if (title.length === 0 || title.length > 120) {
    return false;
  }
  return true;
}

module.exports = { addCard, updateCard, deleteCard, validateTitle };
