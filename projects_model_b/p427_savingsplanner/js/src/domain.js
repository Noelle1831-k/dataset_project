'use strict';

const { ProtocolError } = require('./lexer');

const MAX_ID_LEN = 24;
const MAX_CATEGORY_LEN = 24;
const MAX_AMOUNT = 10000000;
const MAX_TARGET = 10000000;
const MAX_DUE_DAY = 1000000;
const BP_SCALE = 10000;
const STATUS_COMPLETE = 'COMPLETE';
const STATUS_ACTIVE = 'ACTIVE';
const STATUS_IDLE = 'IDLE';
const STATUS_ALL = [STATUS_COMPLETE, STATUS_ACTIVE, STATUS_IDLE];
const ALERT_THRESHOLDS = [5000, 9000];

// Goal entities stay flat so snapshot cloning is a plain field copy.
function createGoal(goalId, targetCents, dueDay, seq) {
  return {
    goalId,
    targetCents,
    fundedCents: 0,
    dueDay,
    seq,
    progressBp() {
      return scaleBp(this.fundedCents, this.targetCents);
    },
    gapCents() {
      return gapOf(this.fundedCents, this.targetCents);
    },
    status() {
      return statusFor(this.progressBp());
    }
  };
}

function scaleBp(funded, target) {
  if (target <= 0) {
    return 0;
  }
  const bp = Math.floor((funded * BP_SCALE) / target);
  if (bp > BP_SCALE) {
    return BP_SCALE;
  }
  return bp < 0 ? 0 : bp;
}

function gapOf(funded, target) {
  const missing = target - funded;
  return missing > 0 ? missing : 0;
}

function statusFor(bp) {
  if (bp >= BP_SCALE) {
    return STATUS_COMPLETE;
  }
  return bp > 0 ? STATUS_ACTIVE : STATUS_IDLE;
}

function validateId(value) {
  if (value.length === 0 || value.length > MAX_ID_LEN) {
    throw new ProtocolError('RANGE');
  }
  if (value.includes('=') || value.includes(',')) {
    throw new ProtocolError('SYNTAX');
  }
  return value;
}

function validateCategory(value) {
  if (value.length === 0 || value.length > MAX_CATEGORY_LEN) {
    throw new ProtocolError('RANGE');
  }
  if (value.includes('=')) {
    throw new ProtocolError('SYNTAX');
  }
  return value;
}

function validateAmount(value, allowZero = false) {
  if (value < 0 || (value === 0 && !allowZero)) {
    throw new ProtocolError('RANGE');
  }
  if (value > MAX_AMOUNT) {
    throw new ProtocolError('RANGE');
  }
  return value;
}

function validateTarget(value) {
  if (value <= 0 || value > MAX_TARGET) {
    throw new ProtocolError('RANGE');
  }
  return value;
}

function validateDue(value) {
  if (value < 0 || value > MAX_DUE_DAY) {
    throw new ProtocolError('RANGE');
  }
  return value;
}

function validateStatus(value) {
  if (!STATUS_ALL.includes(value)) {
    throw new ProtocolError('RANGE');
  }
  return value;
}

function buildGoal(goalId, targetCents, dueDay, seq) {
  validateId(goalId);
  validateTarget(targetCents);
  validateDue(dueDay);
  return createGoal(goalId, targetCents, dueDay, seq);
}

module.exports = { BP_SCALE, MAX_AMOUNT, MAX_TARGET, MAX_GOAL_ID: MAX_ID_LEN,
  STATUS_ALL, STATUS_COMPLETE, STATUS_ACTIVE, STATUS_IDLE, ALERT_THRESHOLDS,
  createGoal, scaleBp, gapOf, statusFor, validateId, validateCategory,
  validateAmount, validateTarget, validateDue, validateStatus, buildGoal };
