"use strict";
function compareItems(left, right) {
  if (left.rate !== right.rate) return right.rate - left.rate;
  if (left.games !== right.games) return right.games - left.games;
  return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
}
function ranked(items) {
    return items.slice().sort(compareItems);
}
function filterItems(items, archetype) {
  const chosen = archetype === "ALL" ? items : items.filter((item) => item.archetype === archetype);
  return ranked(chosen);
}
function countItems(items) {
  let total = 0;
  for (const item of items) total += 1;
  return total;
}
function topK(items, k) {
  return ranked(items).slice(0, Math.max(0, k));
}
function rowText(item) {
  return `${item.id} rate=${item.rate} games=${item.games} wins=${item.wins}`;
}
module.exports = { compareItems, ranked, filterItems, countItems, topK, rowText };
