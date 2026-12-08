"use strict";
// Snapshot journal with replay and per-photo history truncation.
const { clonePhoto } = require("./domain");

function createJournal() {
  const history = new Map();

  function record(photo) {
    if (!history.has(photo.photo_id)) history.set(photo.photo_id, []);
    history.get(photo.photo_id).push(clonePhoto(photo));
    return photo.version;
  }

  function depth(photoId) {
    const list = history.get(photoId);
    return list ? list.length : 0;
  }

  function rewind(photoId, steps) {
    const list = history.get(photoId);
    if (!list || steps < 1 || steps >= list.length) return null;
    const target = list.length - 1 - steps;
    const snapshot = clonePhoto(list[target]);
    list.splice(target + 1);
    return snapshot;
  }

  function clear(photoId) {
    history.delete(photoId);
  }

  return { record, depth, rewind, clear };
}

module.exports = { createJournal };
