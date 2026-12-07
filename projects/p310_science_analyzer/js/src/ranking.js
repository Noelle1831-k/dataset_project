function descendingCompare(a, b) {
  if (a.value !== b.value) {
    return b.value - a.value;
  }
  if (a.ident < b.ident) {
    return -1;
  }
  if (a.ident > b.ident) {
    return 1;
  }
  return 0;
}

function sortDescending(items) {
  const ordered = items.slice();
  ordered.sort(descendingCompare);
  return ordered;
}

function ascendingCompare(a, b) {
  if (a.value !== b.value) {
    return a.value - b.value;
  }
  if (a.ident < b.ident) {
    return -1;
  }
  if (a.ident > b.ident) {
    return 1;
  }
  return 0;
}

function sortByValue(items) {
  const ordered = items.slice();
  ordered.sort(ascendingCompare);
  return ordered;
}

function topK(items, count) {
  if (count <= 0) {
    return [];
  }
  return sortDescending(items).slice(0, count);
}

function byDeviation(items, center) {
  const ranked = items.map((item) => ({
    deviation: Math.abs(item.value - center),
    item,
  }));
  ranked.sort((a, b) => {
    if (a.deviation !== b.deviation) {
      return b.deviation - a.deviation;
    }
    return a.item.ident < b.item.ident ? -1 : 1;
  });
  return ranked.map((pair) => pair.item);
}

module.exports = {
  sortDescending,
  sortByValue,
  topK,
  byDeviation,
};
