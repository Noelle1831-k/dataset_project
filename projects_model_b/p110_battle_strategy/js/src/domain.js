'use strict';

const { makeError, decodeInt, decodeEnum } = require('./lexer');

const SIDES = ['BLUE', 'RED'];
const CLASSES = ['INF', 'CAV', 'ART'];
const MAX_ZONES = 8;
const MAX_UNITS = 32;
const STR_MIN = 1;
const STR_MAX = 999;
const MORALE_MAX = 100;
const MOVE_MORALE_FLOOR = 20;
const ADVANCE_LOW_STR = 25;
const COUNTER_DIVISOR = 4;
const MATCHUP = { 'INF>ART': 130, 'ART>CAV': 130, 'CAV>INF': 130 };

function matchupMultiplier(attackerCls, defenderCls) {
  if (attackerCls === defenderCls) {
    return 100;
  }
  const key = attackerCls + '>' + defenderCls;
  const found = MATCHUP[key];
  return found === undefined ? 80 : found;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function unitUid(seq) {
  return 'U' + seq;
}

function buildUnit(seq, fields) {
  const missing = ['side', 'cls', 'str', 'morale', 'zone'].filter(
    (key) => !Object.prototype.hasOwnProperty.call(fields, key),
  );
  if (missing.length > 0) {
    throw makeError('SYNTAX');
  }
  const side = decodeEnum(fields.side, SIDES);
  const cls = decodeEnum(fields.cls, CLASSES);
  const strength = decodeInt(fields.str, STR_MIN, STR_MAX);
  const morale = decodeInt(fields.morale, 0, MORALE_MAX);
  const zone = decodeInt(fields.zone, 1, MAX_ZONES);
  return {
    uid: unitUid(seq), seq, side, cls, str: strength, morale, zone, active: true,
  };
}

function cloneUnit(unit) {
  return {
    uid: unit.uid, seq: unit.seq, side: unit.side, cls: unit.cls,
    str: unit.str, morale: unit.morale, zone: unit.zone, active: unit.active,
  };
}

function renderUnit(unit) {
  return 'UNIT id=' + unit.uid + ' side=' + unit.side + ' cls=' + unit.cls
    + ' str=' + unit.str + ' morale=' + unit.morale + ' zone=' + unit.zone;
}

module.exports = {
  SIDES, CLASSES, MAX_ZONES, MAX_UNITS, STR_MIN, STR_MAX, MORALE_MAX,
  MOVE_MORALE_FLOOR, ADVANCE_LOW_STR, COUNTER_DIVISOR,
  matchupMultiplier, clamp, unitUid, buildUnit, cloneUnit, renderUnit,
};
