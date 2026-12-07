'use strict';

const { LIMIT, MAX_POW, isName, parseInteger, truncDiv, opCode } = require('./parser');
const { resolveOperand } = require('./query');

const UNITS = {
  mm: ['LEN', 1], cm: ['LEN', 10], m: ['LEN', 1000],
  km: ['LEN', 1000000], in: ['LEN', 254], ft: ['LEN', 3048],
  mg: ['MAS', 1], g: ['MAS', 1000], kg: ['MAS', 1000000],
  lb: ['MAS', 453592], oz: ['MAS', 28350],
  ms: ['TIM', 1], s: ['TIM', 1000], min: ['TIM', 60000],
  h: ['TIM', 3600000],
};

function cmdSet(store, hist, args) {
  if (args.length !== 2) {
    return ['ERR ARG SET'];
  }
  const name = args[0];
  if (!isName(name)) {
    return ['ERR NAME ' + name];
  }
  const parsed = parseInteger(args[1]);
  if (!parsed.ok) {
    return ['ERR NUM ' + args[1]];
  }
  hist.record('SET', name, store.has(name), store.get(name));
  store.put(name, parsed.value);
  hist.annotate('SET ' + name + ' ' + String(parsed.value));
  return ['OK SET ' + name + ' ' + String(parsed.value)];
}

function cmdDel(store, hist, args) {
  if (args.length !== 1) {
    return ['ERR ARG DEL'];
  }
  const name = args[0];
  if (!isName(name)) {
    return ['ERR NAME ' + name];
  }
  if (!store.has(name)) {
    return ['ERR NOENT ' + name];
  }
  const old = store.get(name);
  hist.record('DEL', name, true, old);
  hist.annotate('DEL ' + name + ' ' + String(old));
  store.remove(name);
  return ['OK DEL ' + name];
}

function applyOp(op, a, b) {
  let value = 0;
  if (op === 'ADD') {
    value = a + b;
  } else if (op === 'SUB') {
    value = a - b;
  } else if (op === 'MUL') {
    value = a * b;
  } else if (op === 'DIV') {
    if (b === 0) {
      return { value: 0, err: 'DIVZERO' };
    }
    return { value: truncDiv(a, b), err: '' };
  } else if (op === 'MOD') {
    if (b === 0) {
      return { value: 0, err: 'DIVZERO' };
    }
    return { value: a - truncDiv(a, b) * b, err: '' };
  } else if (op === 'POW') {
    if (b < 0 || b > MAX_POW) {
      return { value: 0, err: 'RANGE' };
    }
    value = 1;
    let step = 0;
    while (step < b) {
      value *= a;
      if (value > LIMIT || value < -LIMIT) {
        return { value: 0, err: 'RANGE' };
      }
      step += 1;
    }
  } else if (op === 'PCT') {
    value = truncDiv(a * b, 100);
  } else {
    return { value: 0, err: 'BADARG' };
  }
  if (value > LIMIT || value < -LIMIT) {
    return { value: 0, err: 'RANGE' };
  }
  return { value, err: '' };
}

function cmdCalc(store, hist, args) {
  if (args.length !== 4) {
    return ['ERR ARG CALC'];
  }
  const name = args[0];
  const opTok = args[1];
  if (!isName(name)) {
    return ['ERR NAME ' + name];
  }
  const op = opCode(opTok);
  if (op === null) {
    return ['ERR BADARG ' + opTok];
  }
  const left = resolveOperand(store, args[2]);
  if (left.status !== 'OK') {
    return ['ERR ' + left.status + ' ' + args[2]];
  }
  const right = resolveOperand(store, args[3]);
  if (right.status !== 'OK') {
    return ['ERR ' + right.status + ' ' + args[3]];
  }
  const result = applyOp(op, left.value, right.value);
  if (result.err !== '') {
    return ['ERR ' + result.err];
  }
  hist.record('CALC', name, store.has(name), store.get(name));
  hist.annotate('CALC ' + name + ' ' + op + ' ' + args[2] + ' ' + args[3] + ' ' + String(result.value));
  store.put(name, result.value);
  return ['OK CALC ' + name + ' ' + String(result.value)];
}

function cmdConv(store, hist, args) {
  if (args.length !== 4) {
    return ['ERR ARG CONV'];
  }
  const name = args[0];
  const src = args[1];
  const dst = args[2];
  if (!isName(name)) {
    return ['ERR NAME ' + name];
  }
  if (!(src in UNITS)) {
    return ['ERR UNIT ' + src];
  }
  if (!(dst in UNITS)) {
    return ['ERR UNIT ' + dst];
  }
  const srcDim = UNITS[src][0];
  const dstDim = UNITS[dst][0];
  if (srcDim !== dstDim) {
    return ['ERR DIM ' + src + ' ' + dst];
  }
  const parsed = parseInteger(args[3]);
  if (!parsed.ok) {
    return ['ERR NUM ' + args[3]];
  }
  const scaled = parsed.value * UNITS[src][1];
  const result = truncDiv(scaled, UNITS[dst][1]);
  if (result > LIMIT || result < -LIMIT) {
    return ['ERR RANGE'];
  }
  hist.record('CONV', name, store.has(name), store.get(name));
  hist.annotate('CONV ' + name + ' ' + src + ' ' + dst + ' ' + String(parsed.value) + ' ' + String(result));
  store.put(name, result);
  return ['OK CONV ' + name + ' ' + String(result)];
}

module.exports = { UNITS, cmdSet, cmdDel, applyOp, cmdCalc, cmdConv };
