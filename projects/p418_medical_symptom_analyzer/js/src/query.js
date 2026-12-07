"use strict";

const { ParseError, parseSeverity, parseWord } = require("./parser");

function selectedConditions(store, args) {
  if (args.length === 0) {
    return Array.from(store.conditions.values());
  }
  if (args.length === 2) {
    if (args[0].toUpperCase() === "SYM") {
      const symptom = parseWord(args[1].toLowerCase());
      const matches = [];
      for (const condition of store.conditions.values()) {
        if (condition.symptoms.includes(symptom)) {
          matches.push(condition);
        }
      }
      return matches;
    }
    const low = parseSeverity(args[0]);
    const high = parseSeverity(args[1]);
    if (low > high) {
      throw new ParseError("RANGE");
    }
    const ranged = [];
    for (const condition of store.conditions.values()) {
      if (condition.severity >= low && condition.severity <= high) {
        ranged.push(condition);
      }
    }
    return ranged;
  }
  throw new ParseError("SYNTAX");
}

function listConditions(store, args) {
  const conditions = selectedConditions(store, args);
  conditions.sort((left, right) => {
    if (left.severity !== right.severity) {
      return right.severity - left.severity;
    }
    if (left.condId < right.condId) {
      return -1;
    }
    return left.condId > right.condId ? 1 : 0;
  });
  const lines = [];
  for (const condition of conditions) {
    lines.push(
      "COND " + condition.condId + " " + condition.name + " " +
      condition.severity + " " + condition.cost + " " + condition.csv()
    );
  }
  lines.push("END " + conditions.length);
  return lines;
}

module.exports = { selectedConditions, listConditions };
