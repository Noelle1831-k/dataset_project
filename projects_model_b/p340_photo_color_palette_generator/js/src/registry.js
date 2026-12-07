"use strict";

const { MAX_PHOTOS } = require("./domain");
const { LexError } = require("./lexer");

function createRegistry() {
  const photos = new Map();

  function has(id) {
    return photos.has(id);
  }

  function get(id) {
    return photos.get(id) || null;
  }

  function requirePhoto(id) {
    const photo = photos.get(id);
    if (!photo) throw new LexError("NOT_FOUND");
    return photo;
  }

  function put(photo) {
    if (!photos.has(photo.id) && photos.size >= MAX_PHOTOS) throw new LexError("LIMIT");
    photos.set(photo.id, photo);
  }

  function remove(id) {
    photos.delete(id);
  }

  function active() {
    return Array.from(photos.keys()).sort().map((key) => photos.get(key));
  }

  return { has, get, requirePhoto, put, remove, active, size: () => photos.size };
}

module.exports = { createRegistry };
