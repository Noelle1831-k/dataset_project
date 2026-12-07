'use strict';

// Domain entities, status constants and invariant helpers.

const { LexError, decodeChoice, decodeInt, decodeName, MAX_AMOUNT, MAX_UNITS } = require('./lexer');

const REGIONS = ['NORTH', 'SOUTH', 'EAST', 'WEST'];
const STATUSES = ['OPEN', 'CLOSED', 'REFUNDED'];
const SORT_KEYS = ['amount', 'units', 'id', 'rep'];
const MAX_DEALS = 128;

function createDeal(dealId, rep, region, amount, units, status) {
  return {
    dealId,
    rep,
    region,
    amount,
    units,
    status: status || 'OPEN',
    isOpen() {
      return this.status === 'OPEN';
    },
    isClosed() {
      return this.status === 'CLOSED';
    },
  };
}

function buildDeal(fields) {
  const dealId = decodeName(fields.id, 'id');
  const rep = decodeName(fields.rep, 'rep');
  const region = decodeChoice(fields.region, REGIONS, 'region');
  const amount = decodeInt(fields.amount, 0, MAX_AMOUNT, 'amount');
  const units = decodeInt(fields.units, 1, MAX_UNITS, 'units');
  return createDeal(dealId, rep, region, amount, units, 'OPEN');
}

function cloneDeal(deal) {
  return createDeal(deal.dealId, deal.rep, deal.region, deal.amount, deal.units, deal.status);
}

function assertTransition(deal, expected) {
  if (deal.status !== expected) {
    throw new LexError('ERR BAD_STATE', 'state:' + deal.status);
  }
  return deal;
}

function regionRank(region) {
  return REGIONS.indexOf(region);
}

function statusWeight(status) {
  return STATUSES.indexOf(status);
}

module.exports = {
  REGIONS,
  STATUSES,
  SORT_KEYS,
  MAX_DEALS,
  createDeal,
  buildDeal,
  cloneDeal,
  assertTransition,
  regionRank,
  statusWeight,
};
