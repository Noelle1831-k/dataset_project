"use strict";
// Identity-keyed photo repository built as a module closure.
const MAX_PHOTOS = 200;

function createRegistry() {
  const photos = new Map();

  function count() {
    return photos.size;
  }

  function get(photoId) {
    return photos.get(photoId);
  }

  function add(photo) {
    if (photos.has(photo.photo_id) || photos.size >= MAX_PHOTOS) {
      return false;
    }
    photos.set(photo.photo_id, photo);
    return true;
  }

  function replace(photo) {
    if (!photos.has(photo.photo_id)) return false;
    photos.set(photo.photo_id, photo);
    return true;
  }

  function all() {
    return Array.from(photos.keys())
      .sort((left, right) => (left < right ? -1 : left > right ? 1 : 0))
      .map((key) => photos.get(key));
  }

  function styleCounts() {
    const counts = { color: 0, blur: 0, gradient: 0 };
    for (const photo of photos.values()) {
      counts[photo.bg_style] += 1;
    }
    return counts;
  }

  function totalMaskPx() {
    let total = 0;
    for (const photo of photos.values()) total += photo.mask_px;
    return total;
  }

  return { count, get, add, replace, all, styleCounts, totalMaskPx };
}

module.exports = { createRegistry, MAX_PHOTOS };
