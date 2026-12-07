'use strict';

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const words = line.trim().split(/\s+/);
  if (words.length === 1 && words[0] === '') return { command: '', options: {} };
  const command = words[0].toUpperCase();
  const options = {};
  for (let index = 1; index < words.length; index += 1) {
    const word = words[index];
    const parts = word.split('=');
    if (parts.length !== 2 || parts[0] === '' || parts[1] === '') throw new ParseError('SYNTAX');
    const key = parts[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(options, key)) throw new ParseError('SYNTAX');
    options[key] = parts[1];
  }
  return { command, options };
}

function allowOnly(options, allowed) {
  for (const key of Object.keys(options)) {
    if (!allowed.includes(key)) throw new ParseError('SYNTAX');
  }
}

function intArg(options, key, low, high, fallback) {
  if (!(key in options)) {
    if (fallback !== undefined) return fallback;
    throw new ParseError('ARG');
  }
  const raw = options[key];
  if (!/^[+-]?\d+$/.test(raw)) throw new ParseError('ARG');
  const value = Number.parseInt(raw, 10);
  if (value < low || value > high) throw new ParseError('ARG');
  return value;
}

function textArg(options, key, allowed, maximum) {
  const value = options[key];
  if (value === undefined || value.length > (maximum || 12)) throw new ParseError('ARG');
  if (allowed && !allowed.includes(value)) throw new ParseError('ARG');
  return value;
}

function missionId(options) {
  const value = textArg(options, 'id', null, 8);
  if (!/^[A-Z0-9]+$/.test(value)) throw new ParseError('ARG');
  return value;
}

module.exports = { ParseError, tokenize, allowOnly, intArg, textArg, missionId };
