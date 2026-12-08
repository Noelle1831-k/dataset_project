"use strict";

const lexer = require("./lexer");

const FILTER_KEYS = new Set(["id", "min_len", "max_len", "generated", "min_score", "has_symbols", "ambiguous"]);

function filterRecipes(registry, values) {
  lexer.rejectUnknown(values, FILTER_KEYS);
  const wantedId = lexer.parseId(values, "id", false);
  const minLength = lexer.parseInteger(values, "min_len", 0, 128, 0, false);
  const maxLength = lexer.parseInteger(values, "max_len", 0, 128, 128, false);
  const minScore = lexer.parseInteger(values, "min_score", 0, 1000000000, 0, false);
  const generated = lexer.parseBool(values, "generated", false, null);
  const hasSymbols = lexer.parseBool(values, "has_symbols", false, null);
  const ambiguous = lexer.parseBool(values, "ambiguous", false, null);
  if (minLength > maxLength) throw lexer.makeError("E_RANGE", "min_len exceeds max_len");
  const matches = [];
  for (const recipe of registry.allRecipes()) {
    if (wantedId !== null && recipe.rid !== wantedId) continue;
    if (recipe.length < minLength || recipe.length > maxLength) continue;
    if (generated !== null && (recipe.generated ? 1 : 0) !== generated) continue;
    if (minScore > 0 && recipe.score < minScore) continue;
    if (hasSymbols !== null && recipe.symbols !== hasSymbols) continue;
    if (ambiguous !== null && recipe.ambiguous !== ambiguous) continue;
    matches.push(recipe);
  }
  return matches;
}

function rankRecipes(registry, limit) {
  const recipes = registry.allRecipes();
  if (recipes.length === 0) throw lexer.makeError("E_EMPTY", "no recipes to rank");
  recipes.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.length !== right.length) return right.length - left.length;
    if (left.rid < right.rid) return -1;
    if (left.rid > right.rid) return 1;
    return 0;
  });
  return recipes.slice(0, limit);
}

function scanIds(registry, prefix) {
  const found = [];
  for (const recipe of registry.allRecipes()) {
    if (recipe.rid.startsWith(prefix)) found.push(recipe.rid);
  }
  return found;
}

module.exports = { filterRecipes, rankRecipes, scanIds };
