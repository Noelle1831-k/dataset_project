'use strict';

// Stateful operations: registration, life-cycle transitions and rollback.

const { LexError, decodeName, requireKeys } = require('./lexer');
const { assertTransition, buildDeal } = require('./domain');
const { formatDeal } = require('./metrics');

const REGISTER_FIELDS = ['id', 'rep', 'region', 'amount', 'units'];
const ID_FIELDS = ['id'];

function createEngine(registry, journal) {
  const stats = { closed: 0, refunded: 0 };

  function commit(kind, target, snapshot, line) {
    journal.record(kind, target, snapshot);
    return [line];
  }

  function register(fields) {
    requireKeys(fields, REGISTER_FIELDS);
    const deal = buildDeal(fields);
    const snapshot = registry.snapshot();
    registry.add(deal);
    return commit('REGISTER', deal.dealId, snapshot, 'OK REGISTER ' + deal.dealId);
  }

  function close(fields) {
    requireKeys(fields, ID_FIELDS);
    const dealId = decodeName(fields.id, 'id');
    const deal = registry.resolve(dealId);
    assertTransition(deal, 'OPEN');
    const snapshot = registry.snapshot();
    deal.status = 'CLOSED';
    registry.credit(deal);
    stats.closed += 1;
    return commit('CLOSE', dealId, snapshot, 'OK CLOSE ' + dealId);
  }

  function refund(fields) {
    requireKeys(fields, ID_FIELDS);
    const dealId = decodeName(fields.id, 'id');
    const deal = registry.resolve(dealId);
    assertTransition(deal, 'CLOSED');
    const snapshot = registry.snapshot();
    deal.status = 'REFUNDED';
    registry.debit(deal);
    stats.refunded += 1;
    return commit('REFUND', dealId, snapshot, 'OK REFUND ' + dealId);
  }

  function inspect(fields) {
    requireKeys(fields, ID_FIELDS);
    const dealId = decodeName(fields.id, 'id');
    if (registry.find(dealId) === null) {
      throw new LexError('ERR NOT_FOUND', dealId);
    }
    return [formatDeal(registry.resolve(dealId))];
  }

  function rollback(fields) {
    const steps = journal.parseDepth(fields);
    const result = journal.rollback(steps);
    registry.restore(result.snapshot);
    stats.closed = Math.max(0, stats.closed - result.undone);
    stats.refunded = Math.max(0, stats.refunded - result.undone);
    return ['OK ROLLBACK undone=' + result.undone + ' seq=' + result.seq];
  }

  return { register, close, refund, inspect, rollback, stats, registry, journal };
}

module.exports = { createEngine };
