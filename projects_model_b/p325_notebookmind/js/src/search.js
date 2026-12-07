"use strict";

const {
  COLORS, TOOLS, WEIGHT_MIN, WEIGHT_MAX, LIMIT_MIN, LIMIT_MAX, BOARD_K_MAX,
  decodeFields, inRange, parseInteger, validId, validLabel, errLine,
} = require("./lexer");
const { evaluateRollup, renderFind, renderBoard } = require("./metrics");

const SORT_KEYS = ["weight", "id", "label", "seq"];
const DIRECTIONS = ["asc", "desc"];
const FIND_LIMIT_DEFAULT = 10;
const BOARD_WIDTH_DEFAULT = 5;

function compareText(left, right) {
  return left < right ? -1 : left > right ? 1 : 0;
}

function orderIdeas(rows, sortKey, descending) {
  rows.sort((left, right) => {
    let primary = 0;
    if (sortKey === "id") {
      primary = compareText(left.ideaId, right.ideaId);
    } else if (sortKey === "label") {
      primary = compareText(left.label, right.label);
    } else if (sortKey === "seq") {
      primary = left.seq - right.seq;
    } else {
      primary = left.weight - right.weight;
    }
    if (primary !== 0) {
      return descending ? -primary : primary;
    }
    return compareText(left.ideaId, right.ideaId);
  });
  return rows;
}

function runFind(registry, fields) {
  const parsed = decodeFields(fields, ["nb"], ["page", "tool", "color", "label",
    "min", "max", "sort", "dir", "limit"]);
  if (parsed.error !== null) {
    return [parsed.error];
  }
  const data = parsed.data;
  const nbId = data.nb;
  if (!validId(nbId)) {
    return [errLine("ARG")];
  }
  if (registry.notebook(nbId) === undefined) {
    return [errLine("NOTFOUND", "id=" + nbId)];
  }
  if (Object.prototype.hasOwnProperty.call(data, "page")) {
    if (!validId(data.page)) {
      return [errLine("ARG")];
    }
    const page = registry.page(data.page);
    if (page === undefined || page.nbId !== nbId) {
      return [errLine("NOTFOUND", "id=" + data.page)];
    }
  }
  if (Object.prototype.hasOwnProperty.call(data, "tool") && TOOLS.indexOf(data.tool) < 0) {
    return [errLine("TOOL", "tool=" + data.tool)];
  }
  if (Object.prototype.hasOwnProperty.call(data, "color") && COLORS.indexOf(data.color) < 0) {
    return [errLine("COLOR", "color=" + data.color)];
  }
  if (Object.prototype.hasOwnProperty.call(data, "label") && !validLabel(data.label)) {
    return [errLine("ARG")];
  }
  const low = Object.prototype.hasOwnProperty.call(data, "min")
    ? parseInteger(data.min) : WEIGHT_MIN;
  const high = Object.prototype.hasOwnProperty.call(data, "max")
    ? parseInteger(data.max) : WEIGHT_MAX;
  if (!inRange(low, WEIGHT_MIN, WEIGHT_MAX) || !inRange(high, WEIGHT_MIN, WEIGHT_MAX)) {
    return [errLine("ARG")];
  }
  if (low > high) {
    return [errLine("ARG")];
  }
  const sortKey = Object.prototype.hasOwnProperty.call(data, "sort") ? data.sort : "weight";
  if (SORT_KEYS.indexOf(sortKey) < 0) {
    return [errLine("ARG")];
  }
  const direction = Object.prototype.hasOwnProperty.call(data, "dir") ? data.dir : "asc";
  if (DIRECTIONS.indexOf(direction) < 0) {
    return [errLine("ARG")];
  }
  const limit = Object.prototype.hasOwnProperty.call(data, "limit")
    ? parseInteger(data.limit) : FIND_LIMIT_DEFAULT;
  if (!inRange(limit, LIMIT_MIN, LIMIT_MAX)) {
    return [errLine("ARG")];
  }

  function keep(idea) {
    if (Object.prototype.hasOwnProperty.call(data, "page") && idea.pageId !== data.page) {
      return false;
    }
    if (Object.prototype.hasOwnProperty.call(data, "tool") && idea.tool !== data.tool) {
      return false;
    }
    if (Object.prototype.hasOwnProperty.call(data, "color") && idea.color !== data.color) {
      return false;
    }
    if (Object.prototype.hasOwnProperty.call(data, "label") && idea.label !== data.label) {
      return false;
    }
    return low <= idea.weight && idea.weight <= high;
  }

  const all = registry.ideasOf(nbId);
  const matched = all.filter(keep);
  orderIdeas(matched, sortKey, direction === "desc");
  return renderFind(nbId, all.length, matched.length, matched.slice(0, limit));
}

function pageLadder(registry, nbId) {
  const rows = [];
  for (const page of registry.pagesOf(nbId)) {
    const ideas = registry.pageIdeas(page.pageId);
    let score = 0;
    for (const idea of ideas) {
      score += idea.weight;
    }
    rows.push({ pageId: page.pageId, score, count: ideas.length, order: page.order });
  }
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.order !== right.order) {
      return left.order - right.order;
    }
    return compareText(left.pageId, right.pageId);
  });
  return rows;
}

function runBoard(registry, fields) {
  const parsed = decodeFields(fields, ["nb"], ["k"]);
  if (parsed.error !== null) {
    return [parsed.error];
  }
  const data = parsed.data;
  if (!validId(data.nb)) {
    return [errLine("ARG")];
  }
  if (registry.notebook(data.nb) === undefined) {
    return [errLine("NOTFOUND", "id=" + data.nb)];
  }
  let width = BOARD_WIDTH_DEFAULT;
  if (Object.prototype.hasOwnProperty.call(data, "k")) {
    width = parseInteger(data.k);
    if (!inRange(width, 1, BOARD_K_MAX)) {
      return [errLine("ARG")];
    }
  }
  const all = registry.ideasOf(data.nb);
  const weights = all.map((idea) => idea.weight);
  return renderBoard(data.nb, pageLadder(registry, data.nb), evaluateRollup(weights), width);
}

module.exports = {
  SORT_KEYS, DIRECTIONS, FIND_LIMIT_DEFAULT, BOARD_WIDTH_DEFAULT,
  compareText, orderIdeas, runFind, pageLadder, runBoard,
};
