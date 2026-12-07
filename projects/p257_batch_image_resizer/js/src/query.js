const { CliError } = require("./parser");
const store = require("./store");

function filterImages(state, status) {
  let normalized = status;
  if (normalized !== null && normalized !== undefined) {
    normalized = normalized.toUpperCase();
    if (normalized !== "PENDING" && normalized !== "DONE") {
      throw new CliError("BAD_STATUS");
    }
  }
  const result = [];
  for (const item of store.sortedImages(state)) {
    if (normalized === null || normalized === undefined || item.status === normalized) {
      result.push(item);
    }
  }
  return result;
}

function formatItem(item) {
  return [
    "ITEM", item.imageId, item.fmt, item.srcW, item.srcH,
    item.boxW, item.boxH, item.mode, item.algo, item.status,
    item.outW, item.outH, item.outBytes, item.saved,
  ].join(" ");
}

function listLines(state, status) {
  const items = filterImages(state, status);
  const lines = ["LIST " + items.length];
  for (const item of items) {
    lines.push(formatItem(item));
  }
  return lines;
}

function pendingIds(state) {
  const result = [];
  for (const item of store.sortedImages(state)) {
    if (item.status === "PENDING") {
      result.push(item.imageId);
    }
  }
  return result;
}

function countStatus(state, status) {
  let total = 0;
  for (const item of state.images.values()) {
    if (item.status === status) {
      total += 1;
    }
  }
  return total;
}

module.exports = { filterImages, formatItem, listLines, pendingIds, countStatus };
