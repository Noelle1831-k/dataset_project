"use strict";

// Indexed repository and deterministic lookup helpers for collage state.
const { ProtocolError } = require("./lexer");
const { clonePhoto, cloneTemplate } = require("./domain");

function createRegistry() {
  const templates = new Map();
  const photos = new Map();

  function addTemplate(template) {
    if (templates.has(template.id)) {
      throw new ProtocolError("EXISTS");
    }
    templates.set(template.id, template);
  }

  function getTemplate(templateId) {
    const template = templates.get(templateId);
    if (template === undefined) {
      throw new ProtocolError("NOT_FOUND");
    }
    return template;
  }

  function getTemplateOrNull(templateId) {
    const template = templates.get(templateId);
    return template === undefined ? null : template;
  }

  function slotUsed(templateId, slot) {
    for (const photo of photos.values()) {
      if (photo.templateId === templateId && photo.slot === slot) {
        return true;
      }
    }
    return false;
  }

  function addPhoto(photo) {
    if (photos.has(photo.id)) {
      throw new ProtocolError("EXISTS");
    }
    if (slotUsed(photo.templateId, photo.slot)) {
      throw new ProtocolError("FULL");
    }
    photos.set(photo.id, photo);
  }

  function replacePhoto(photo) {
    photos.set(photo.id, photo);
  }

  function getPhoto(photoId) {
    const photo = photos.get(photoId);
    if (photo === undefined) {
      throw new ProtocolError("NOT_FOUND");
    }
    return photo;
  }

  function getPhotoOrNull(photoId) {
    const photo = photos.get(photoId);
    return photo === undefined ? null : photo;
  }

  function photosFor(templateId) {
    return Array.from(photos.values())
      .filter((photo) => photo.templateId === templateId)
      .sort((left, right) => {
        if (left.slot !== right.slot) {
          return left.slot - right.slot;
        }
        return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
      });
  }

  function allPhotos() {
    return Array.from(photos.values()).sort((left, right) => {
      if (left.templateId !== right.templateId) {
        return left.templateId < right.templateId ? -1 : 1;
      }
      if (left.slot !== right.slot) {
        return left.slot - right.slot;
      }
      return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
    });
  }

  function clone() {
    const copy = createRegistry();
    for (const template of templates.values()) {
      copy.addTemplate(cloneTemplate(template));
    }
    for (const photo of photos.values()) {
      copy.addPhoto(clonePhoto(photo));
    }
    return copy;
  }

  return {
    addPhoto,
    addTemplate,
    allPhotos,
    clone,
    getPhoto,
    getPhotoOrNull,
    getTemplate,
    getTemplateOrNull,
    photosFor,
    replacePhoto,
    slotUsed,
  };
}

module.exports = { createRegistry };
