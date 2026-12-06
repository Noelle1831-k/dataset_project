"use strict";

const { copyObject, newObject } = require("./store");

const RA_MAX = 359999;
const DEC_MIN = -90000;
const DEC_MAX = 90000;
const MAG_MIN = -30000;
const MAG_MAX = 30000;
const LAT_MIN = -90000;
const LAT_MAX = 90000;
const LON_MIN = -180000;
const LON_MAX = 180000;
const UTC_MIN = 0;
const UTC_MAX = 1439;
const UPDATABLE = ["ra", "dec", "mag", "name", "kind", "const"];
const FIELD_RANGES = { ra: [0, RA_MAX], dec: [DEC_MIN, DEC_MAX], mag: [MAG_MIN, MAG_MAX] };

function validCoords(ra, dec, mag) {
  if (ra < 0 || ra > RA_MAX) {
    return false;
  }
  if (dec < DEC_MIN || dec > DEC_MAX) {
    return false;
  }
  if (mag < MAG_MIN || mag > MAG_MAX) {
    return false;
  }
  return true;
}

function addObject(catalog, history, obj) {
  if (catalog.find(obj.id) !== null) {
    return "EXISTS";
  }
  if (catalog.full()) {
    return "FULL";
  }
  history.record(obj.id, null);
  if (!catalog.insert(copyObject(obj))) {
    return "FULL";
  }
  return null;
}

function deleteObject(catalog, history, oid) {
  const target = catalog.find(oid);
  if (target === null) {
    return "NOT_FOUND";
  }
  history.record(oid, copyObject(target));
  catalog.remove(oid);
  return null;
}

function fieldRange(field) {
  if (Object.prototype.hasOwnProperty.call(FIELD_RANGES, field)) {
    return FIELD_RANGES[field];
  }
  return null;
}

function updateObject(catalog, history, oid, field, textValue, intValue) {
  const target = catalog.find(oid);
  if (target === null) {
    return "NOT_FOUND";
  }
  if (UPDATABLE.indexOf(field) < 0) {
    return "ARG";
  }
  const bounds = fieldRange(field);
  if (bounds !== null) {
    if (intValue === null || intValue === undefined) {
      return "ARG";
    }
    if (intValue < bounds[0] || intValue > bounds[1]) {
      return "RANGE";
    }
  } else if (field === "name" || field === "const") {
    if (textValue === null || textValue.length === 0) {
      return "ARG";
    }
  }
  history.record(oid, copyObject(target));
  if (bounds !== null) {
    target[field] = intValue;
  } else {
    target[field] = textValue;
  }
  return null;
}

function configureObserver(observer, lat, lon, utc) {
  if (lat < LAT_MIN || lat > LAT_MAX) {
    return "RANGE";
  }
  if (lon < LON_MIN || lon > LON_MAX) {
    return "RANGE";
  }
  if (utc < UTC_MIN || utc > UTC_MAX) {
    return "RANGE";
  }
  observer.configure(lat, lon, utc);
  return null;
}

function buildObject(oid, name, kind, ra, dec, mag, constellation) {
  return newObject(oid, name, kind, ra, dec, mag, constellation);
}

module.exports = {
  UPDATABLE,
  validCoords,
  addObject,
  deleteObject,
  fieldRange,
  updateObject,
  configureObserver,
  buildObject,
};
