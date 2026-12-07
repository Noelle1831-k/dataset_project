const { scan } = require("./query");

function compareText(left, right) {
  return left < right ? -1 : left > right ? 1 : 0;
}

function rankCompare(left, right) {
  if (left.amount !== right.amount) {
    return right.amount - left.amount;
  }
  if (left.day !== right.day) {
    return left.day - right.day;
  }
  return compareText(left.id, right.id);
}

function orderedEntries(store, low, high, kind) {
  const found = scan(store, low, high, kind);
  found.sort(rankCompare);
  return found;
}

function trimTop(found, limit) {
  if (limit <= 0) {
    return [];
  }
  if (limit >= found.length) {
    return found.slice();
  }
  return found.slice(0, limit);
}

function rankSchedule(store, low, high, limit, kind) {
  const found = orderedEntries(store, low, high, kind);
  const total = found.length;
  if (total === 0) {
    return [[], 0];
  }
  return [trimTop(found, limit), total];
}

module.exports = { compareText, rankCompare, orderedEntries, trimTop, rankSchedule };
