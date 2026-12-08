"use strict";

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function has(imageId) {
    return items.has(imageId);
  }

  function get(imageId) {
    return items.get(imageId) || null;
  }

  function put(image) {
    items.set(image.id, image);
  }

  function add(image) {
    if (items.has(image.id)) return false;
    items.set(image.id, image);
    return true;
  }

  function allImages() {
    const images = Array.from(items.values());
    images.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
    return images;
  }

  return { count, has, get, put, add, allImages };
}

module.exports = { createRegistry };
