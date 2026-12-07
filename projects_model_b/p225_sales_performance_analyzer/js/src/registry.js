'use strict';

// Indexed deal repository exposed as a closure-based factory.

const { LexError } = require('./lexer');
const { MAX_DEALS, cloneDeal } = require('./domain');

function createRegistry() {
  const byId = new Map();
  const order = [];
  let closedRevenue = 0;
  let closedUnits = 0;

  function add(deal) {
    if (byId.has(deal.dealId)) {
      throw new LexError('ERR DUP_ID', deal.dealId);
    }
    if (order.length >= MAX_DEALS) {
      throw new LexError('ERR LIMIT', 'capacity');
    }
    byId.set(deal.dealId, deal);
    order.push(deal.dealId);
    return deal;
  }

  function resolve(dealId) {
    const deal = byId.get(dealId);
    if (deal === undefined) {
      throw new LexError('ERR NOT_FOUND', dealId);
    }
    return deal;
  }

  function find(dealId) {
    return byId.get(dealId) === undefined ? null : byId.get(dealId);
  }

  function all() {
    return order.map((key) => byId.get(key));
  }

  function size() {
    return order.length;
  }

  function countStatus(status) {
    let total = 0;
    for (const deal of all()) {
      if (deal.status === status) {
        total += 1;
      }
    }
    return total;
  }

  function snapshot() {
    return {
      deals: all().map((deal) => cloneDeal(deal)),
      revenue: closedRevenue,
      units: closedUnits,
    };
  }

  function restore(state) {
    byId.clear();
    order.length = 0;
    for (const stored of state.deals) {
      const copy = cloneDeal(stored);
      byId.set(copy.dealId, copy);
      order.push(copy.dealId);
    }
    closedRevenue = state.revenue;
    closedUnits = state.units;
  }

  function credit(deal) {
    closedRevenue += deal.amount;
    closedUnits += deal.units;
  }

  function debit(deal) {
    closedRevenue -= deal.amount;
    closedUnits -= deal.units;
  }

  return {
    add,
    resolve,
    find,
    all,
    size,
    countStatus,
    snapshot,
    restore,
    credit,
    debit,
    get revenue() {
      return closedRevenue;
    },
    get units() {
      return closedUnits;
    },
  };
}

module.exports = { createRegistry };
