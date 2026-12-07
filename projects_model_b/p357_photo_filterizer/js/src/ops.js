"use strict";

const { DomainError, createPhoto, decodeFilter, applyEdit, restorePhoto, snapshotOf, scoreOf, validateApply, validateUpdate } = require("./domain");
const { ParseError, decodeId, decodeInt } = require("./lexer");

function requireKeys(fields, required, optional) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ParseError("ARG", `missing ${key}`);
    }
  }
  const allowed = new Set(required);
  for (const key of optional || []) {
    allowed.add(key);
  }
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      throw new ParseError("ARG", `unexpected ${key}`);
    }
  }
}

function createEngine(registry, journal) {
  function load(fields) {
    requireKeys(fields, ["id", "pixels"]);
    const photoId = decodeId(fields.id);
    const pixels = decodeInt(fields.pixels, 1, 1000000);
    const photo = createPhoto(photoId, pixels);
    if (!registry.add(photo)) {
      throw new DomainError("DUPLICATE", "photo already loaded");
    }
    return `OK LOAD id=${photoId} pixels=${pixels} filter=none intensity=0`;
  }

  function apply(fields) {
    requireKeys(fields, ["id", "filter", "intensity"]);
    const photo = registry.requirePhoto(decodeId(fields.id));
    const filterName = decodeFilter(fields.filter);
    const intensity = decodeInt(fields.intensity, 0, 100);
    validateApply(photo, filterName, intensity);
    journal.push(photo.photoId, require("./domain").snapshotOf(photo));
    const alert = applyEdit(photo, filterName, intensity);
    registry.markEdit();
    const suffix = alert ? " alert=high" : "";
    return `OK APPLY id=${photo.photoId} filter=${filterName} intensity=${intensity} revision=${photo.revisions}${suffix}`;
  }

  function update(fields) {
    requireKeys(fields, ["id", "intensity"]);
    const photo = registry.requirePhoto(decodeId(fields.id));
    const intensity = decodeInt(fields.intensity, 0, 100);
    validateUpdate(photo, intensity);
    journal.push(photo.photoId, require("./domain").snapshotOf(photo));
    const alert = applyEdit(photo, photo.filterName, intensity);
    registry.markEdit();
    const suffix = alert ? " alert=high" : "";
    return `OK UPDATE id=${photo.photoId} filter=${photo.filterName} intensity=${intensity} revision=${photo.revisions}${suffix}`;
  }

  function rollback(fields) {
    requireKeys(fields, ["id"]);
    const photo = registry.requirePhoto(decodeId(fields.id));
    const snapshot = journal.pop(photo.photoId);
    if (snapshot === undefined) {
      throw new DomainError("NO_HISTORY", "nothing to roll back");
    }
    restorePhoto(photo, snapshot);
    registry.markRollback();
    return `OK ROLLBACK id=${photo.photoId} filter=${photo.filterName} intensity=${photo.intensity} revision=${photo.revisions}`;
  }

  function inspect(fields) {
    requireKeys(fields, ["id"]);
    const photo = registry.requirePhoto(decodeId(fields.id));
    const score = require("./domain").scoreOf(photo);
    return `INSPECT id=${photo.photoId} pixels=${photo.pixels} filter=${photo.filterName} intensity=${photo.intensity} revisions=${photo.revisions} score=${score}`;
  }

  return { load, apply, update, rollback, inspect };
}

module.exports = { createEngine, requireKeys };
