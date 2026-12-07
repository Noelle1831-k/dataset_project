"use strict";

const { Item } = require("./store");
const { parseInteger, validId, validText } = require("./parser");

function addItem(store, history, args) {
  if (args.length !== 5) {
    return "ERR ARG";
  }
  const [ident, title, category, yearText, ratingText] = args;
  if (!validId(ident) || !validText(title, 48) || !validText(category, 24)) {
    return "ERR ARG";
  }
  const year = parseInteger(yearText);
  const rating = parseInteger(ratingText);
  if (year === null || rating === null) {
    return "ERR ARG";
  }
  if (year < 0 || year > 2100 || rating < 0 || rating > 100) {
    return "ERR RANGE";
  }
  if (store.exists(ident)) {
    return "ERR DUP";
  }
  if (store.count() >= store.capacity) {
    return "ERR FULL";
  }
  history.record(store, "ADD " + ident);
  store.insert(new Item(ident, title, category, year, rating));
  return "OK ADD " + ident;
}

function editItem(store, history, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const [ident, field, value] = args;
  if (!validId(ident)) {
    return "ERR ARG";
  }
  const item = store.find(ident);
  if (item === undefined) {
    return "ERR MISS";
  }
  if (field === "title" || field === "category" || field === "note") {
    const limit = field === "category" ? 24 : 48;
    if (!validText(value, limit)) {
      return "ERR ARG";
    }
    if (field === "note" && item.notes.length >= 16) {
      return "ERR LIMIT";
    }
  } else if (["year", "rating", "bookmark", "highlight"].includes(field)) {
    const number = parseInteger(value);
    if (number === null) {
      return "ERR ARG";
    }
    if (field === "year" && (number < 0 || number > 2100)) {
      return "ERR RANGE";
    }
    if (field === "rating" && (number < 0 || number > 100)) {
      return "ERR RANGE";
    }
    if ((field === "bookmark" || field === "highlight") && (number < 0 || number > 1)) {
      return "ERR RANGE";
    }
  } else {
    return "ERR FIELD";
  }
  history.record(store, "EDIT " + ident + " " + field);
  if (field === "title") {
    item.title = value;
  } else if (field === "category") {
    item.category = value;
  } else if (field === "year") {
    item.year = parseInteger(value);
  } else if (field === "rating") {
    item.rating = parseInteger(value);
  } else if (field === "bookmark") {
    item.bookmark = parseInteger(value);
  } else if (field === "highlight") {
    item.highlight = parseInteger(value);
  } else {
    item.notes.push(value);
  }
  return "OK EDIT " + ident + " " + field;
}

function deleteItem(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const ident = args[0];
  if (!validId(ident)) {
    return "ERR ARG";
  }
  if (!store.exists(ident)) {
    return "ERR MISS";
  }
  history.record(store, "DEL " + ident);
  store.remove(ident);
  return "OK DEL " + ident;
}

module.exports = { addItem, editItem, deleteItem };
