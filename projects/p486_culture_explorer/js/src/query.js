"use strict";

function match(rec, medium, culture) {
  if (medium !== "*" && rec.medium !== medium) {
    return false;
  }
  if (culture !== "*" && rec.culture !== culture) {
    return false;
  }
  return true;
}

function listItems(store, medium, culture) {
  const out = [];
  for (const rec of store.ordered()) {
    if (match(rec, medium, culture)) {
      out.push(rec);
    }
  }
  return out;
}

function render(rows) {
  const lines = ["LIST " + rows.length];
  for (const rec of rows) {
    lines.push(
      "ROW " + rec.id + " " + rec.medium + " " + rec.culture + " " + rec.year + " " + rec.score
    );
  }
  return lines;
}

module.exports = { match, listItems, render };
