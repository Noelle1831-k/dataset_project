const { CliError } = require("./parser");
const store = require("./store");

function doneRows(state) {
  const rows = [];
  for (const item of store.sortedImages(state)) {
    if (item.status === "DONE") {
      rows.push(item);
    }
  }
  rows.sort((left, right) => {
    if (left.saved !== right.saved) {
      return right.saved - left.saved;
    }
    return left.imageId - right.imageId;
  });
  return rows;
}

function rankImages(state, limit) {
  if (limit < 1) {
    throw new CliError("BAD_K");
  }
  const rows = doneRows(state);
  if (rows.length === 0) {
    throw new CliError("NO_DATA");
  }
  const lines = ["RANK " + Math.min(limit, rows.length)];
  const count = Math.min(limit, rows.length);
  for (let index = 0; index < count; index += 1) {
    const item = rows[index];
    const source = store.sourceBytes(item);
    const ratioBp = Math.floor(item.outBytes * 10000 / source);
    lines.push("R " + (index + 1) + " " + item.imageId + " " +
      item.saved + " " + ratioBp);
  }
  return lines;
}

function bestSaved(state) {
  const rows = doneRows(state);
  if (rows.length === 0) {
    return [0, 0];
  }
  return [rows[0].imageId, rows[0].saved];
}

function rankDepth(state) {
  return doneRows(state).length;
}

module.exports = { doneRows, rankImages, bestSaved, rankDepth };
