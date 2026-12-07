// Predicate filtering, stable multi-key ordering, and bounded result windows.
const { MODES, SORTS, STATUSES } = require("./domain");
const { checkSchema, decodeEnum, decodeId, decodeInt } = require("./lexer");

function hasKey(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

function parseCriteria(pairs) {
  const error = checkSchema(pairs, [], ["r", "mode", "status", "min_total",
    "max_total", "sort", "limit"]);
  if (error) {
    return { criteria: null, error };
  }
  const criteria = { r: null, mode: null, status: null, minTotal: 0,
    maxTotal: 100000000, sort: "id", limit: 20 };
  if (hasKey(pairs, "r")) {
    const decoded = decodeId(pairs.r);
    if (decoded.error) {
      return { criteria: null, error: decoded.error };
    }
    criteria.r = decoded.value;
  }
  if (hasKey(pairs, "mode")) {
    const decoded = decodeEnum(pairs.mode, MODES);
    if (decoded.error) {
      return { criteria: null, error: decoded.error };
    }
    criteria.mode = decoded.value;
  }
  if (hasKey(pairs, "status")) {
    const decoded = decodeEnum(pairs.status, STATUSES);
    if (decoded.error) {
      return { criteria: null, error: decoded.error };
    }
    criteria.status = decoded.value;
  }
  if (hasKey(pairs, "min_total")) {
    const decoded = decodeInt(pairs.min_total, 0, 100000000);
    if (decoded.error) {
      return { criteria: null, error: decoded.error };
    }
    criteria.minTotal = decoded.value;
  }
  if (hasKey(pairs, "max_total")) {
    const decoded = decodeInt(pairs.max_total, 0, 100000000);
    if (decoded.error) {
      return { criteria: null, error: decoded.error };
    }
    criteria.maxTotal = decoded.value;
  }
  if (hasKey(pairs, "sort")) {
    const decoded = decodeEnum(pairs.sort, SORTS);
    if (decoded.error) {
      return { criteria: null, error: decoded.error };
    }
    criteria.sort = decoded.value;
  }
  if (hasKey(pairs, "limit")) {
    const decoded = decodeInt(pairs.limit, 1, 50);
    if (decoded.error) {
      return { criteria: null, error: decoded.error };
    }
    criteria.limit = decoded.value;
  }
  if (criteria.minTotal > criteria.maxTotal) {
    return { criteria: null, error: "ARG" };
  }
  return { criteria, error: null };
}

function predicate(menu, criteria) {
  if (criteria.r !== null && menu.rid !== criteria.r) {
    return false;
  }
  if (criteria.mode !== null && menu.mode !== criteria.mode) {
    return false;
  }
  if (criteria.status !== null && menu.status !== criteria.status) {
    return false;
  }
  if (menu.totalCents < criteria.minTotal || menu.totalCents > criteria.maxTotal) {
    return false;
  }
  return true;
}

function compareMenus(left, right, mode) {
  if (mode === "total" && left.totalCents !== right.totalCents) {
    return left.totalCents - right.totalCents;
  }
  if (mode === "eta" && left.etaMin !== right.etaMin) {
    return left.etaMin - right.etaMin;
  }
  if (left.mid < right.mid) {
    return -1;
  }
  if (left.mid > right.mid) {
    return 1;
  }
  return 0;
}

function searchCommand(repository, pairs) {
  const parsed = parseCriteria(pairs);
  if (parsed.error) {
    return ["ERR " + parsed.error];
  }
  const criteria = parsed.criteria;
  const matched = repository.allMenus().filter((menu) => predicate(menu, criteria));
  matched.sort((left, right) => compareMenus(left, right, criteria.sort));
  const shown = matched.slice(0, criteria.limit);
  const lines = [`OK SEARCH matched=${matched.length} shown=${shown.length}`];
  for (const menu of shown) {
    lines.push(`ROW m=${menu.mid} r=${menu.rid} total_cents=${menu.totalCents} eta_min=${menu.etaMin} status=${menu.status}`);
  }
  return lines;
}

module.exports = { parseCriteria, predicate, compareMenus, searchCommand };
