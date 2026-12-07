"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  const photos = new Map();
  const insertionOrder = [];
  let loadCount = 0;
  let editCount = 0;
  let rollbackCount = 0;

  function add(photo) {
    if (photos.has(photo.photoId)) {
      return false;
    }
    photos.set(photo.photoId, photo);
    insertionOrder.push(photo.photoId);
    loadCount += 1;
    return true;
  }

  function get(photoId) {
    return photos.get(photoId);
  }

  function requirePhoto(photoId) {
    const photo = photos.get(photoId);
    if (photo === undefined) {
      throw new DomainError("NOT_FOUND", "photo not found");
    }
    return photo;
  }

  function all() {
    return Array.from(photos.values());
  }

  function ordered() {
    return insertionOrder.map((key) => photos.get(key));
  }

  function filterCounts() {
    const counts = {};
    for (const photo of photos.values()) {
      counts[photo.filterName] = (counts[photo.filterName] || 0) + 1;
    }
    return counts;
  }

  function totalPixels() {
    let total = 0;
    for (const photo of photos.values()) {
      total += photo.pixels;
    }
    return total;
  }

  return {
    add,
    get,
    requirePhoto,
    all,
    ordered,
    filterCounts,
    totalPixels,
    markEdit() { editCount += 1; },
    markRollback() { rollbackCount += 1; },
    size() { return photos.size; },
    getEditCount() { return editCount; },
    getRollbackCount() { return rollbackCount; },
    getLoadCount() { return loadCount; }
  };
}

module.exports = { createRegistry };
