"use strict";

function createRegistry() {
  const images = new Map();
  const order = [];

  function add(image) {
    if (images.has(image.imageId)) {
      return false;
    }
    images.set(image.imageId, image);
    order.push(image.imageId);
    return true;
  }

  function find(imageId) {
    return images.get(imageId);
  }

  function all() {
    const result = [];
    for (let index = 0; index < order.length; index += 1) {
      result.push(images.get(order[index]));
    }
    return result;
  }

  function count() {
    return order.length;
  }

  return { add, find, all, count };
}

module.exports = { createRegistry };
