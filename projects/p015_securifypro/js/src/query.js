function predicate(record, category, low, high) {
  if (category !== "ALL" && record.category !== category) {
    return false;
  }
  const severity = record.severity;
  return low <= severity && severity <= high;
}

function filterRecords(store, category, low, high) {
  const selected = [];
  for (const record of store.allRecords()) {
    if (predicate(record, category, low, high)) {
      selected.push(Object.assign({}, record));
    }
  }
  selected.sort((left, right) => {
    if (left.severity !== right.severity) {
      return right.severity - left.severity;
    }
    return left.id - right.id;
  });
  return selected;
}

function scanSources(store, fragment) {
  const hits = [];
  const lowered = fragment.toLowerCase();
  for (const record of store.allRecords()) {
    if (record.source.toLowerCase().includes(lowered)) {
      hits.push(Object.assign({}, record));
    }
  }
  return hits;
}

function categoryScan(store, category) {
  const matches = [];
  for (const record of store.allRecords()) {
    if (record.category === category) {
      matches.push(record.id);
    }
  }
  return matches;
}

function rangeBounds(records, low, high) {
  let inside = 0;
  let outside = 0;
  for (const record of records) {
    if (low <= record.severity && record.severity <= high) {
      inside += 1;
    } else {
      outside += 1;
    }
  }
  return { inside, outside };
}

module.exports = { filterRecords, scanSources, categoryScan, rangeBounds };
