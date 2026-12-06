"use strict";

const { fieldIndex, parseUint, validForm, validId, validName, validTitle } = require("./parser");
const { cloneRecord } = require("./store");

function addRecord(store, history, args) {
  if (args.length !== 6) {
    return "SYNTAX";
  }
  const [ident, culture, form, title, durationRaw, ratingRaw] = args;
  if (!validId(ident)) {
    return "ID";
  }
  if (!validName(culture)) {
    return "CULTURE";
  }
  if (!validForm(form)) {
    return "FORM";
  }
  if (!validTitle(title)) {
    return "TITLE";
  }
  const duration = parseUint(durationRaw);
  if (duration === null || duration < 1 || duration > 600) {
    return "DURATION";
  }
  const rating = parseUint(ratingRaw);
  if (rating === null || rating > 100) {
    return "RATING";
  }
  if (store.find(ident) !== undefined) {
    return "DUP";
  }
  if (store.count() >= 200) {
    return "CAPACITY";
  }
  const record = { id: ident, culture, form, title, duration, rating };
  if (!store.add(record)) {
    return "CAPACITY";
  }
  history.record("add", null, cloneRecord(record));
  return "";
}

function updateRecord(store, history, args) {
  if (args.length !== 3) {
    return { error: "SYNTAX", value: null };
  }
  const [ident, field, value] = args;
  if (!validId(ident)) {
    return { error: "ID", value: null };
  }
  const index = fieldIndex(field);
  if (index < 0) {
    return { error: "FIELD", value: null };
  }
  const old = store.find(ident);
  if (old === undefined) {
    return { error: "NOT_FOUND", value: null };
  }
  const updated = cloneRecord(old);
  let normalized = value;
  if (field === "culture") {
    if (!validName(value)) {
      return { error: "CULTURE", value: null };
    }
    updated.culture = value;
  } else if (field === "form") {
    if (!validForm(value)) {
      return { error: "FORM", value: null };
    }
    updated.form = value;
  } else if (field === "title") {
    if (!validTitle(value)) {
      return { error: "TITLE", value: null };
    }
    updated.title = value;
  } else if (field === "duration") {
    const number = parseUint(value);
    if (number === null || number < 1 || number > 600) {
      return { error: "DURATION", value: null };
    }
    updated.duration = number;
    normalized = String(number);
  } else {
    const number = parseUint(value);
    if (number === null || number > 100) {
      return { error: "RATING", value: null };
    }
    updated.rating = number;
    normalized = String(number);
  }
  if (!store.replace(updated)) {
    return { error: "NOT_FOUND", value: null };
  }
  history.record("update", cloneRecord(old), cloneRecord(updated));
  return { error: "", value: normalized };
}

function removeRecord(store, history, args) {
  if (args.length !== 1) {
    return "SYNTAX";
  }
  const ident = args[0];
  if (!validId(ident)) {
    return "ID";
  }
  const old = store.find(ident);
  if (old === undefined) {
    return "NOT_FOUND";
  }
  if (!store.remove(ident)) {
    return "NOT_FOUND";
  }
  history.record("remove", cloneRecord(old), null);
  return "";
}

module.exports = { addRecord, updateRecord, removeRecord };
