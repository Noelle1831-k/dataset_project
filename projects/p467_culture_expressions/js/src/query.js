"use strict";

const { parseUint, splitFilter, validForm, validName } = require("./parser");

function parseFilters(args) {
  const filters = { culture: null, form: null, maxdur: null, minrating: null };
  for (let pos = 0; pos < args.length; pos += 1) {
    const [key, value] = splitFilter(args[pos]);
    if (key === null) {
      return { filters: null, error: "FILTER" };
    }
    if (key === "culture") {
      if (!validName(value)) {
        return { filters: null, error: "CULTURE" };
      }
      filters.culture = value;
    } else if (key === "form") {
      if (!validForm(value)) {
        return { filters: null, error: "FORM" };
      }
      filters.form = value;
    } else if (key === "maxdur") {
      const number = parseUint(value);
      if (number === null || number > 600) {
        return { filters: null, error: "DURATION" };
      }
      filters.maxdur = number;
    } else if (key === "minrating") {
      const number = parseUint(value);
      if (number === null || number > 100) {
        return { filters: null, error: "RATING" };
      }
      filters.minrating = number;
    } else {
      return { filters: null, error: "FILTER" };
    }
  }
  return { filters, error: "" };
}

function matches(record, filters) {
  if (filters.culture !== null && record.culture !== filters.culture) {
    return false;
  }
  if (filters.form !== null && record.form !== filters.form) {
    return false;
  }
  if (filters.maxdur !== null && record.duration > filters.maxdur) {
    return false;
  }
  if (filters.minrating !== null && record.rating < filters.minrating) {
    return false;
  }
  return true;
}

function listRecords(store, filters) {
  const selected = [];
  for (let pos = 0; pos < store.records.length; pos += 1) {
    const record = store.records[pos];
    if (matches(record, filters)) {
      selected.push(record);
    }
  }
  selected.sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  return selected;
}

module.exports = { parseFilters, matches, listRecords };
