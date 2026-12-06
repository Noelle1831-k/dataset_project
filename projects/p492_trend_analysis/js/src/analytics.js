const { CATEGORIES, truncDiv } = require("./parser");
const { byCategory, matchCount, scoreOrder } = require("./query");
const { allItems, storeSize, totalViews } = require("./store");

function categoryReport(store, cat) {
  const rows = byCategory(store, cat);
  const count = matchCount(rows);
  if (count === 0) {
    return "CAT " + cat + " 0 0 0 0 0 0";
  }
  let total = 0;
  let mood = 0;
  let best = -1;
  for (let idx = 0; idx < rows.length; idx += 1) {
    const item = rows[idx];
    total = total + item.score;
    mood = mood + item.sent;
    if (item.score > best) {
      best = item.score;
    }
  }
  const avg = truncDiv(total, count);
  const avgMood = truncDiv(mood, count);
  const fields = [cat, String(count), String(total), String(avg), String(best), String(mood), String(avgMood)];
  return "CAT " + fields.join(" ");
}

function medianScore(store) {
  const rows = scoreOrder(store);
  const n = rows.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return rows[Math.floor(n / 2)].score;
  }
  const left = rows[Math.floor(n / 2) - 1].score;
  const right = rows[Math.floor(n / 2)].score;
  return truncDiv(left + right, 2);
}

function distinctCategories(store) {
  let seen = 0;
  for (let idx = 0; idx < CATEGORIES.length; idx += 1) {
    const rows = byCategory(store, CATEGORIES[idx]);
    if (matchCount(rows) > 0) {
      seen = seen + 1;
    }
  }
  return seen;
}

function globalReport(store) {
  const rows = allItems(store);
  const n = storeSize(store);
  let total = 0;
  for (let idx = 0; idx < rows.length; idx += 1) {
    total = total + rows[idx].score;
  }
  const avg = truncDiv(total, n);
  const med = medianScore(store);
  const views = totalViews(store);
  const cats = distinctCategories(store);
  const fields = [String(n), String(total), String(avg), String(med), String(views), String(cats)];
  return "STATS " + fields.join(" ");
}

module.exports = { categoryReport, medianScore, distinctCategories, globalReport };
