function matches(item, typeFilter, category, startDate, endDate) {
  if (typeFilter !== "A" && item.type !== typeFilter) {
    return false;
  }
  if (category !== null && item.category !== category) {
    return false;
  }
  if (item.date < startDate || item.date > endDate) {
    return false;
  }
  return true;
}

function scanRange(store, typeFilter, category, startDate, endDate) {
  const selected = [];
  for (const item of store.orderedItems()) {
    if (matches(item, typeFilter, category, startDate, endDate)) {
      selected.push(item);
    }
  }
  return selected;
}

function orderKey(left, right) {
  if (left.date !== right.date) {
    return left.date - right.date;
  }
  return left.id - right.id;
}

function orderedSelection(store, typeFilter, category, startDate, endDate) {
  const selected = scanRange(store, typeFilter, category, startDate, endDate);
  selected.sort(orderKey);
  return selected;
}

function countSelection(store, typeFilter, category, startDate, endDate) {
  let count = 0;
  for (const item of store.items.values()) {
    if (matches(item, typeFilter, category, startDate, endDate)) {
      count += 1;
    }
  }
  return count;
}

function firstInRange(store, startDate, endDate) {
  const selected = orderedSelection(store, "A", null, startDate, endDate);
  if (selected.length === 0) {
    return null;
  }
  return selected[0];
}

function collectExpenses(store) {
  const values = [];
  for (const item of store.items.values()) {
    if (item.type === "E") {
      values.push(item.amount);
    }
  }
  return values;
}

module.exports = {
  matches,
  scanRange,
  orderedSelection,
  countSelection,
  firstInRange,
  collectExpenses,
};
