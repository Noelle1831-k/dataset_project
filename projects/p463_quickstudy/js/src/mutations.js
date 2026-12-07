"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function error(code) {
  return ["ERR " + code];
}

function doAdd(payload) {
  const fields = parser.splitFields(payload);
  if (fields.length !== 5) {
    return error("SYNTAX");
  }
  const itemId = fields[0];
  const title = fields[1];
  const categoryInput = fields[2];
  if (!parser.validId(itemId)) {
    return error("INVALID_ID");
  }
  if (title.length < 1 || title.length > 120) {
    return error("INVALID_TITLE");
  }
  if (!parser.validCategory(categoryInput)) {
    return error("INVALID_CATEGORY");
  }
  const minutes = parser.parseRange(fields[3], 1, 600);
  if (minutes === null) {
    return error("INVALID_MINUTES");
  }
  const rating = parser.parseRange(fields[4], 1, 5);
  if (rating === null) {
    return error("INVALID_RATING");
  }
  if (store.size() >= store.MAX_ITEMS) {
    return error("LIMIT");
  }
  if (store.findIndex(itemId) >= 0) {
    return error("DUP_ID");
  }
  history.record("ADD", itemId);
  const record = {
    id: itemId,
    title: title,
    category: categoryInput.toLowerCase(),
    minutes: minutes,
    rating: rating,
  };
  store.insert(record);
  return ["OK ADD " + itemId];
}

function doUpdate(payload) {
  const fields = parser.splitFields(payload);
  if (fields.length !== 3) {
    return error("SYNTAX");
  }
  const itemId = fields[0];
  if (!parser.validId(itemId)) {
    return error("INVALID_ID");
  }
  const minutes = parser.parseRange(fields[1], 1, 600);
  if (minutes === null) {
    return error("INVALID_MINUTES");
  }
  const rating = parser.parseRange(fields[2], 1, 5);
  if (rating === null) {
    return error("INVALID_RATING");
  }
  const record = store.get(itemId);
  if (record === null) {
    return error("NOT_FOUND");
  }
  history.record("UPDATE", itemId);
  record.minutes = minutes;
  record.rating = rating;
  return ["OK UPDATE " + itemId];
}

function doDelete(payload) {
  const fields = parser.splitFields(payload);
  if (fields.length !== 1) {
    return error("SYNTAX");
  }
  const itemId = fields[0];
  if (!parser.validId(itemId)) {
    return error("INVALID_ID");
  }
  const index = store.findIndex(itemId);
  if (index < 0) {
    return error("NOT_FOUND");
  }
  history.record("DELETE", itemId);
  store.removeAt(index);
  return ["OK DELETE " + itemId];
}

module.exports = { doAdd, doUpdate, doDelete };
