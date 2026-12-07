const { sortDescending } = require("./ranking");

function itemLines(items) {
  const lines = [];
  for (const item of items) {
    lines.push("ITEM " + item.ident + " " + String(item.value));
  }
  return lines;
}

function metricItems(store, metric) {
  const rawItems = store.forMetric(metric);
  const ordered = sortDescending(rawItems);
  return ordered;
}

function cmdList(store, metric) {
  const items = metricItems(store, metric);
  const lines = ["LIST " + String(items.length)];
  lines.push(...itemLines(items));
  return lines;
}

function cmdRank(store, metric, count) {
  const items = metricItems(store, metric);
  const chosen = items.slice(0, count);
  const lines = ["RANK " + String(chosen.length)];
  lines.push(...itemLines(chosen));
  return lines;
}

module.exports = { itemLines, metricItems, cmdList, cmdRank };
