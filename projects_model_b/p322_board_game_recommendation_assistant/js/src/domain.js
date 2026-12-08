"use strict";

const lexer = require("./lexer");

const GAME_KEYS = ["id", "name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"];
const PATCH_KEYS = ["name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"];
const LIMITS = { playerMin: 1, playerMax: 12, minuteMin: 5, minuteMax: 600, complexityMin: 1,
  complexityMax: 5, ratingMin: 0, ratingMax: 100, topMin: 1, topMax: 50 };

class DomainError extends Error {
  constructor(code, field = null) {
    super(code);
    this.code = code;
    this.field = field;
  }
}

function token(raw, limit, lower = false) {
  if (raw.length < 1 || raw.length > limit || !/^[A-Za-z0-9_-]+$/.test(raw)) return null;
  return lower ? raw.toLowerCase() : raw;
}

function parseThemes(raw) {
  const pieces = raw.split(",");
  if (pieces.length < 1 || pieces.length > 4) throw new DomainError("BAD_ARG", "themes");
  const clean = [];
  for (const item of pieces) {
    const value = token(item, 16, true);
    if (value === null || clean.includes(value)) throw new DomainError("BAD_ARG", "themes");
    clean.push(value);
  }
  return clean.sort();
}

function validateGame(game) {
  if (token(game.id, 24) === null) throw new DomainError("BAD_ARG", "id");
  if (token(game.name, 40) === null) throw new DomainError("BAD_ARG", "name");
  if (game.min_players < LIMITS.playerMin || game.min_players > LIMITS.playerMax) throw new DomainError("BAD_ARG", "min_players");
  if (game.max_players < LIMITS.playerMin || game.max_players > LIMITS.playerMax) throw new DomainError("BAD_ARG", "max_players");
  if (game.min_players > game.max_players) throw new DomainError("BAD_ARG", "players");
  if (game.minutes < LIMITS.minuteMin || game.minutes > LIMITS.minuteMax) throw new DomainError("BAD_ARG", "minutes");
  if (game.complexity < LIMITS.complexityMin || game.complexity > LIMITS.complexityMax) throw new DomainError("BAD_ARG", "complexity");
  if (game.rating < LIMITS.ratingMin || game.rating > LIMITS.ratingMax) throw new DomainError("BAD_ARG", "rating");
  if (game.themes.length < 1 || game.themes.length > 4) throw new DomainError("BAD_ARG", "themes");
  return game;
}

function buildGame(args) {
  lexer.ensureAllowed(args, GAME_KEYS);
  lexer.ensureRequired(args, GAME_KEYS);
  const game = {
    id: args.id,
    name: args.name,
    min_players: lexer.decodeInt(args, "min_players"),
    max_players: lexer.decodeInt(args, "max_players"),
    minutes: lexer.decodeInt(args, "minutes"),
    complexity: lexer.decodeInt(args, "complexity"),
    rating: lexer.decodeInt(args, "rating"),
    themes: parseThemes(args.themes),
  };
  return validateGame(game);
}

function applyPatch(game, args) {
  const patch = {};
  for (const key of PATCH_KEYS) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) continue;
    if (key === "name") patch[key] = token(args[key], 40) || "";
    else if (key === "themes") patch[key] = parseThemes(args[key]);
    else patch[key] = lexer.decodeInt(args, key, true);
  }
  if (Object.keys(patch).length === 0) throw new lexer.LexError("MISSING", "field");
  const fresh = { ...game, ...patch };
  return validateGame(fresh);
}

function buildPreferences(args) {
  const allowed = ["players", "minutes", "complexity", "themes", "top"];
  lexer.ensureAllowed(args, allowed);
  lexer.ensureRequired(args, ["players", "minutes", "complexity"]);
  const pref = {
    players: lexer.decodeInt(args, "players"),
    minutes: lexer.decodeInt(args, "minutes"),
    complexity: lexer.decodeInt(args, "complexity"),
    themes: Object.prototype.hasOwnProperty.call(args, "themes") ? parseThemes(args.themes) : [],
    top: lexer.decodeInt(args, "top", false, 5),
  };
  if (pref.players < LIMITS.playerMin || pref.players > LIMITS.playerMax) throw new DomainError("BAD_ARG", "players");
  if (pref.minutes < LIMITS.minuteMin || pref.minutes > LIMITS.minuteMax) throw new DomainError("BAD_ARG", "minutes");
  if (pref.complexity < LIMITS.complexityMin || pref.complexity > LIMITS.complexityMax) throw new DomainError("BAD_ARG", "complexity");
  if (pref.top < LIMITS.topMin || pref.top > LIMITS.topMax) throw new DomainError("BAD_ARG", "top");
  return pref;
}

module.exports = { DomainError, GAME_KEYS, PATCH_KEYS, LIMITS, parseThemes, validateGame, buildGame, applyPatch, buildPreferences };
