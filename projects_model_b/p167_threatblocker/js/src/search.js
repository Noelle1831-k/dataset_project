"use strict";

const domain = require("./domain");

function compareId(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function matches(entity, crit) {
  if (crit.channel !== null && entity.channel !== crit.channel) {
    return false;
  }
  if (crit.status !== null && entity.status !== crit.status) {
    return false;
  }
  const score = domain.scoreOf(entity);
  return score >= crit.minScore && score <= crit.maxScore;
}

function sortRows(rows, mode) {
  const ordered = rows.slice();
  if (mode === "id") {
    ordered.sort(compareId);
  } else if (mode === "bytes") {
    ordered.sort((left, right) => (right.nbytes - left.nbytes) || compareId(left, right));
  } else {
    ordered.sort((left, right) => (domain.scoreOf(right) - domain.scoreOf(left))
      || compareId(left, right));
  }
  return ordered;
}

function selectRows(entities, crit, mode, limit) {
  const picked = entities.filter((entity) => matches(entity, crit));
  const ordered = sortRows(picked, mode);
  if (limit > 0) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

module.exports = { matches, sortRows, selectRows };
