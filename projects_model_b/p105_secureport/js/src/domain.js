'use strict';

const PROTOCOLS = ['TCP', 'UDP'];
const TIERS = ['TRUSTED', 'GUEST', 'UNKNOWN'];
const FIELDS = ['PORT', 'PROTO', 'PEER', 'TIER', 'RISK'];
const BLOCK_THRESHOLD = 700;

function validIdent(token) {
  return typeof token === 'string' && token.length > 0 && token.length <= 32
    && /^[\x21-\x7e]+$/.test(token);
}

function makeEntry(ident, port, proto, peer, tier, risk) {
  const protocol = String(proto || '').toUpperCase();
  const grade = String(tier || '').toUpperCase();
  if (!validIdent(ident) || port === null || !PROTOCOLS.includes(protocol)) return null;
  if (!peer || peer.length > 64 || !TIERS.includes(grade) || risk === null) return null;
  return { ident, port, proto: protocol, peer, tier: grade, risk, active: true };
}

function cloneEntry(entry) {
  return { ...entry };
}

function isBlocked(entry) {
  return entry.risk >= BLOCK_THRESHOLD;
}

function applyUpdate(entry, field, raw) {
  const key = String(field || '').toUpperCase();
  if (!FIELDS.includes(key)) return false;
  if (key === 'PEER') {
    if (!raw || raw.length > 64) return false;
    entry.peer = raw;
    return true;
  }
  if (key === 'PROTO' || key === 'TIER') {
    const value = String(raw || '').toUpperCase();
    const allowed = key === 'PROTO' ? PROTOCOLS : TIERS;
    if (!allowed.includes(value)) return false;
    entry[key.toLowerCase()] = value;
    return true;
  }
  const { parseIntStrict } = require('./lexer');
  const high = key === 'PORT' ? 65535 : 1000;
  const value = parseIntStrict(raw, 0, high);
  if (value === null) return false;
  entry[key.toLowerCase()] = value;
  return true;
}

module.exports = { PROTOCOLS, TIERS, FIELDS, BLOCK_THRESHOLD, makeEntry, cloneEntry, isBlocked, applyUpdate };
