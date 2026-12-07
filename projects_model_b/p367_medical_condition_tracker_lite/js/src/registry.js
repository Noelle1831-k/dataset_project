"use strict";

const { bandFor, HIGH, MODERATE, LOW } = require("./domain");

function compareIds(left, right) {
  if (left === right) {
    return 0;
  }
  return left < right ? -1 : 1;
}

function createRegistry() {
  const items = Object.create(null);
  return {
    count() {
      return Object.keys(items).length;
    },
    get(id) {
      return items[id];
    },
    contains(id) {
      return Object.prototype.hasOwnProperty.call(items, id);
    },
    insert(record) {
      if (Object.prototype.hasOwnProperty.call(items, record.id)) {
        return false;
      }
      items[record.id] = record;
      return true;
    },
    replace(record) {
      items[record.id] = record;
      return true;
    },
    remove(id) {
      if (!Object.prototype.hasOwnProperty.call(items, id)) {
        return false;
      }
      delete items[id];
      return true;
    },
    allRecords() {
      return Object.keys(items).sort(compareIds).map((id) => items[id]);
    },
    totals() {
      const result = { count: 0, logs: 0, minutes: 0, severitySum: 0, high: 0, moderate: 0, low: 0 };
      for (const record of Object.values(items)) {
        result.count += 1;
        result.logs += record.symptoms.length;
        result.minutes += record.symptoms.reduce((sum, item) => sum + item.minutes, 0);
        result.severitySum += record.severity;
        const band = bandFor(record.severity);
        if (band === HIGH) {
          result.high += 1;
        } else if (band === MODERATE) {
          result.moderate += 1;
        } else if (band === LOW) {
          result.low += 1;
        }
      }
      return result;
    },
  };
}

module.exports = { createRegistry, compareIds };
