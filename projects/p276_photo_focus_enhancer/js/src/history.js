"use strict";

const storeModule = require("./store");

function pushSnapshot(image) {
  if (image.history.length >= storeModule.MAX_HISTORY) {
    return false;
  }
  image.history.push(image.pixels.slice());
  return true;
}

function popSnapshot(image) {
  if (image.history.length === 0) {
    return null;
  }
  return image.history.pop();
}

function historySize(image) {
  return image.history.length;
}

function undoLast(store, ident) {
  const image = store.get(ident);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  const snapshot = popSnapshot(image);
  if (snapshot === null) {
    return "ERR NO_UNDO";
  }
  image.pixels = snapshot;
  let total = 0;
  for (const value of snapshot) {
    total += value;
  }
  return "OK " + ident + " " + historySize(image) + " " + total;
}

module.exports = { pushSnapshot, popSnapshot, historySize, undoLast };
