'use strict';

const { LexError, decodeInt } = require('./lexer');
const { CLASSES, WEATHERS } = require('./domain');

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function rangeValue(params, key, fallback) {
  return params[key] !== undefined ? decodeInt(params[key], 0, 999999) : fallback;
}

function sortRows(registry, rows, sort, order) {
  const ranked = (row) => [0, row.time_ms, row.stage, row.id, row.weather];
  rows.sort((left, right) => {
    let cmp = 0;
    if (sort === 'time') {
      const lrank = left.status === 'finished' ? 0 : 1;
      const rrank = right.status === 'finished' ? 0 : 1;
      if (lrank !== rrank) return lrank - rrank;
      cmp = left.time_ms - right.time_ms;
      if (cmp === 0) cmp = compareText(left.id, right.id);
      if (cmp === 0) cmp = left.stage - right.stage;
      if (cmp === 0) cmp = compareText(left.weather, right.weather);
    } else if (sort === 'id') {
      cmp = compareText(left.id, right.id);
      if (cmp === 0) cmp = left.stage - right.stage;
      if (cmp === 0) cmp = compareText(left.weather, right.weather);
    } else if (sort === 'stage') {
      cmp = left.stage - right.stage;
      if (cmp === 0) cmp = left.time_ms - right.time_ms;
      if (cmp === 0) cmp = compareText(left.id, right.id);
    } else {
      cmp = compareText(registry.get(left.id).klass, registry.get(right.id).klass);
      if (cmp === 0) cmp = compareText(left.id, right.id);
      if (cmp === 0) cmp = left.stage - right.stage;
    }
    return cmp;
  });
  if (order === 'desc') rows.reverse();
  return rows;
}

function query(registry, params) {
  const allowed = ['class', 'status', 'stage', 'weather', 'min_time', 'max_time',
    'sort', 'order', 'limit'];
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) throw new LexError('BAD_KEY');
  }
  if ('status' in params && !['finished', 'dnf'].includes(params.status)) {
    throw new LexError('BAD_STATUS');
  }
  if ('weather' in params && !(params.weather in WEATHERS)) {
    throw new LexError('BAD_WEATHER');
  }
  const sort = params.sort !== undefined ? params.sort : 'time';
  if (!['time', 'id', 'stage', 'class'].includes(sort)) throw new LexError('BAD_SORT');
  const order = params.order !== undefined ? params.order : 'asc';
  if (!['asc', 'desc'].includes(order)) throw new LexError('BAD_ORDER');
  const limit = decodeInt(params.limit !== undefined ? params.limit : '20', 1, 100);
  const haveRange = 'min_time' in params || 'max_time' in params;
  if (haveRange && rangeValue(params, 'min_time', 0) > rangeValue(params, 'max_time', 999999)) {
    throw new LexError('BAD_RANGE');
  }
  if ('class' in params && !CLASSES.includes(params.class)) throw new LexError('BAD_CLASS');

  const chosen = registry.allResults().filter((row) => {
    const car = registry.get(row.id);
    if (car === null) return false;
    if ('class' in params && car.klass !== params.class) return false;
    if ('status' in params && row.status !== params.status) return false;
    if ('stage' in params && row.stage !== decodeInt(params.stage, 1, 12)) return false;
    if ('weather' in params && row.weather !== params.weather) return false;
    if (haveRange && row.status !== 'finished') return false;
    if ('min_time' in params && row.time_ms < rangeValue(params, 'min_time', 0)) return false;
    if ('max_time' in params && row.time_ms > rangeValue(params, 'max_time', 999999)) return false;
    return true;
  });
  const total = chosen.length;
  sortRows(registry, chosen, sort, order);
  const lines = [`RESULT count=${Math.min(total, limit)} total=${total}`];
  for (const row of chosen.slice(0, limit)) {
    const car = registry.get(row.id);
    lines.push(`ROW id=${row.id} class=${car.klass} stage=${row.stage} ` +
      `weather=${row.weather} status=${row.status} time_ms=${row.time_ms} wear=${row.wear}`);
  }
  return lines;
}

function leaderboard(registry, params) {
  const allowed = ['stage', 'class', 'weather', 'limit'];
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) throw new LexError('BAD_KEY');
  }
  if (!('stage' in params)) throw new LexError('SYNTAX');
  const stage = decodeInt(params.stage, 1, 12);
  const limit = decodeInt(params.limit !== undefined ? params.limit : '10', 1, 100);
  if ('weather' in params && !(params.weather in WEATHERS)) throw new LexError('BAD_WEATHER');
  const best = {};
  for (const row of registry.allResults()) {
    if (row.stage !== stage || row.status !== 'finished') continue;
    const car = registry.get(row.id);
    if ('class' in params && car.klass !== params.class) continue;
    if ('weather' in params && row.weather !== params.weather) continue;
    if (best[row.id] === undefined || row.time_ms < best[row.id]) best[row.id] = row.time_ms;
  }
  const entries = Object.keys(best).map((id) => [best[id], id]);
  entries.sort((left, right) => left[0] - right[0] || compareText(left[1], right[1]));
  const lines = [`LEADERBOARD stage=${stage} entries=${entries.length}`];
  entries.slice(0, limit).forEach((entry, index) => {
    lines.push(`RANK rank=${index + 1} id=${entry[1]} time_ms=${entry[0]}`);
  });
  return lines;
}

module.exports = { query, leaderboard, compareText };
