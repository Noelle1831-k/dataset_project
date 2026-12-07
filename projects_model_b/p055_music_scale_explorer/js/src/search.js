"use strict";

const SORT_FIELDS = ["id", "name", "rating", "span", "degrees", "unique"];

function fieldValue(scale, field) {
  if (field === "id") {
    return scale.scaleId;
  }
  if (field === "name") {
    return scale.name;
  }
  if (field === "rating") {
    return scale.rating;
  }
  if (field === "span") {
    return scale.span();
  }
  if (field === "degrees") {
    return scale.degrees();
  }
  return scale.uniqueCount();
}

function compareScales(left, right, field, descending) {
  if (field === "id") {
    if (left.scaleId === right.scaleId) {
      return 0;
    }
    const idOrder = left.scaleId < right.scaleId ? -1 : 1;
    return descending ? -idOrder : idOrder;
  }
  const a = fieldValue(left, field);
  const b = fieldValue(right, field);
  if (a !== b) {
    const order = a < b ? -1 : 1;
    return descending ? -order : order;
  }
  if (left.scaleId === right.scaleId) {
    return 0;
  }
  return left.scaleId < right.scaleId ? -1 : 1;
}

function selectScales(scales, criteria) {
  const chosen = [];
  for (const scale of scales) {
    if (criteria.root !== null && scale.root !== criteria.root) {
      continue;
    }
    if (scale.degrees() < criteria.minDeg) {
      continue;
    }
    if (scale.degrees() > criteria.maxDeg) {
      continue;
    }
    if (scale.rating < criteria.minRating) {
      continue;
    }
    if (scale.rating > criteria.maxRating) {
      continue;
    }
    chosen.push(scale);
  }
  return chosen;
}

function filterScales(registry, criteria, sortField, descending, limit) {
  const matched = selectScales(registry.allScales(), criteria);
  const ordered = matched.slice().sort(
    (left, right) => compareScales(left, right, sortField, descending)
  );
  const rows = limit > 0 ? ordered.slice(0, limit) : ordered;
  return { matched: matched.length, rows };
}

function topScale(scales) {
  if (scales.length === 0) {
    return null;
  }
  let best = scales[0];
  for (let index = 1; index < scales.length; index += 1) {
    const scale = scales[index];
    if (scale.rating > best.rating) {
      best = scale;
    } else if (scale.rating === best.rating && scale.scaleId < best.scaleId) {
      best = scale;
    }
  }
  return best;
}

module.exports = {
  SORT_FIELDS,
  fieldValue,
  compareScales,
  selectScales,
  filterScales,
  topScale,
};
