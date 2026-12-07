'use strict';

// Predicate filtering, multi-key ordering and leaderboard aggregation.

const { LexError, decodeChoice, decodeInt, MAX_AMOUNT } = require('./lexer');
const { REGIONS, STATUSES, SORT_KEYS } = require('./domain');

const FILTER_FIELDS = ['region', 'status', 'min', 'max', 'sort', 'desc', 'limit'];
const DEFAULT_LIMIT = 50;
const MAX_LIMIT = 50;
const MAX_K = 20;
const SORT_CHOICES = ['AMOUNT', 'UNITS', 'ID', 'REP'];

function rejectUnknown(fields, allowed) {
  Object.keys(fields).forEach((key) => {
    if (!allowed.includes(key)) {
      throw new LexError('ERR BAD_ARG', 'unknown:' + key);
    }
  });
}

function parseFilter(fields) {
  rejectUnknown(fields, FILTER_FIELDS);
  let region = null;
  let status = null;
  let low = 0;
  let high = MAX_AMOUNT;
  if ('region' in fields) {
    region = decodeChoice(fields.region, REGIONS, 'region');
  }
  if ('status' in fields) {
    status = decodeChoice(fields.status, STATUSES, 'status');
  }
  if ('min' in fields) {
    low = decodeInt(fields.min, 0, MAX_AMOUNT, 'min');
  }
  if ('max' in fields) {
    high = decodeInt(fields.max, 0, MAX_AMOUNT, 'max');
  }
  if (low > high) {
    throw new LexError('ERR BAD_ARG', 'range');
  }
  let sortKey = 'id';
  if ('sort' in fields) {
    const choice = decodeChoice(fields.sort, SORT_CHOICES, 'sort');
    sortKey = choice.toLowerCase();
  }
  let descending = 0;
  if ('desc' in fields) {
    descending = decodeInt(fields.desc, 0, 1, 'desc');
  }
  let limit = DEFAULT_LIMIT;
  if ('limit' in fields) {
    limit = decodeInt(fields.limit, 1, MAX_LIMIT, 'limit');
  }
  if (!SORT_KEYS.includes(sortKey)) {
    throw new LexError('ERR BAD_ARG', 'sort');
  }
  return { region, status, low, high, sortKey, descending, limit };
}

function matches(deal, criteria) {
  if (criteria.region !== null && deal.region !== criteria.region) {
    return false;
  }
  if (criteria.status !== null && deal.status !== criteria.status) {
    return false;
  }
  return deal.amount >= criteria.low && deal.amount <= criteria.high;
}

function primary(deal, sortKey) {
  if (sortKey === 'amount') {
    return deal.amount;
  }
  if (sortKey === 'units') {
    return deal.units;
  }
  if (sortKey === 'rep') {
    return deal.rep;
  }
  return deal.dealId;
}

function orderDeals(deals, sortKey, descending) {
  const ranked = deals.slice().sort((a, b) => {
    if (a.dealId < b.dealId) {
      return -1;
    }
    return a.dealId > b.dealId ? 1 : 0;
  });
  ranked.sort((left, right) => {
    const x = primary(left, sortKey);
    const y = primary(right, sortKey);
    if (x < y) {
      return descending ? 1 : -1;
    }
    if (x > y) {
      return descending ? -1 : 1;
    }
    return 0;
  });
  return ranked;
}

function select(registry, fields) {
  const criteria = parseFilter(fields);
  const picked = registry.all().filter((deal) => matches(deal, criteria));
  const ranked = orderDeals(picked, criteria.sortKey, criteria.descending);
  return ranked.slice(0, criteria.limit);
}

function leaderboard(registry, fields) {
  rejectUnknown(fields, ['k']);
  if (!('k' in fields)) {
    throw new LexError('ERR BAD_ARG', 'missing:k');
  }
  const k = decodeInt(fields.k, 1, MAX_K, 'k');
  const buckets = new Map();
  registry.all().forEach((deal) => {
    if (deal.status !== 'CLOSED') {
      return;
    }
    const bucket = buckets.get(deal.rep) || { revenue: 0, deals: 0 };
    bucket.revenue += deal.amount;
    bucket.deals += 1;
    buckets.set(deal.rep, bucket);
  });
  const rows = [];
  buckets.forEach((bucket, rep) => rows.push({ rep, revenue: bucket.revenue, deals: bucket.deals }));
  rows.sort((a, b) => {
    if (a.revenue !== b.revenue) {
      return b.revenue - a.revenue;
    }
    if (a.deals !== b.deals) {
      return b.deals - a.deals;
    }
    return a.rep < b.rep ? -1 : a.rep > b.rep ? 1 : 0;
  });
  return rows.slice(0, k);
}

module.exports = { FILTER_FIELDS, parseFilter, matches, orderDeals, select, leaderboard };
