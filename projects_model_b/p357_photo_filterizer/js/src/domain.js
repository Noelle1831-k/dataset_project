"use strict";

const EDIT_FILTERS = ["bw", "sepia", "vintage", "artistic"];
const HIGH_INTENSITY = 90;

class DomainError extends Error {
  constructor(code, message) {
    super(message || "domain rule");
    this.code = code;
  }
}

function createPhoto(photoId, pixels) {
  return {
    photoId,
    pixels,
    filterName: "none",
    intensity: 0,
    revisions: 0
  };
}

function scoreOf(photo) {
  return Math.floor(photo.pixels / 100) + photo.intensity * 7 + photo.revisions * 3;
}

function snapshotOf(photo) {
  return {
    filterName: photo.filterName,
    intensity: photo.intensity,
    revisions: photo.revisions
  };
}

function restorePhoto(photo, snapshot) {
  photo.filterName = snapshot.filterName;
  photo.intensity = snapshot.intensity;
  photo.revisions = snapshot.revisions;
  return photo;
}

function decodeFilter(name) {
  if (!EDIT_FILTERS.includes(name)) {
    throw new DomainError("ARG", "unknown filter");
  }
  return name;
}

function validateApply(photo, filterName, intensity) {
  if (filterName === "artistic" && photo.pixels < 10000) {
    throw new DomainError("POLICY", "artistic needs 10000 pixels");
  }
  if (intensity < 0 || intensity > 100) {
    throw new DomainError("RANGE", "intensity outside domain");
  }
  return true;
}

function validateUpdate(photo, intensity) {
  if (photo.filterName === "none") {
    throw new DomainError("POLICY", "update requires a filter");
  }
  if (intensity < 0 || intensity > 100) {
    throw new DomainError("RANGE", "intensity outside domain");
  }
  return true;
}

function applyEdit(photo, filterName, intensity) {
  photo.filterName = filterName;
  photo.intensity = intensity;
  photo.revisions += 1;
  return intensity >= HIGH_INTENSITY;
}

module.exports = {
  EDIT_FILTERS,
  DomainError,
  createPhoto,
  scoreOf,
  snapshotOf,
  restorePhoto,
  decodeFilter,
  validateApply,
  validateUpdate,
  applyEdit
};
