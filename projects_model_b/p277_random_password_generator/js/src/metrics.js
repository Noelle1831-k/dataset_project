"use strict";

function meanLength(recipes) {
  if (recipes.length === 0) return 0;
  let total = 0;
  for (const recipe of recipes) total += recipe.length;
  return Math.floor(total / recipes.length);
}

function medianLength(recipes) {
  const lengths = recipes.map((recipe) => recipe.length);
  lengths.sort((left, right) => left - right);
  if (lengths.length === 0) return 0;
  const middle = Math.floor(lengths.length / 2);
  if (lengths.length % 2 === 1) return lengths[middle];
  return Math.floor((lengths[middle - 1] + lengths[middle]) / 2);
}

function maxScore(recipes) {
  let best = 0;
  for (const recipe of recipes) {
    if (recipe.score > best) best = recipe.score;
  }
  return best;
}

function outlierCount(recipes) {
  let total = 0;
  for (const recipe of recipes) {
    if (recipe.generated && recipe.score === 0) total += 1;
  }
  return total;
}

function renderFilter(recipes) {
  const lines = ["FILTER count=" + recipes.length +
    " avg_len=" + meanLength(recipes) +
    " median_len=" + medianLength(recipes) +
    " max_score=" + maxScore(recipes)];
  for (const recipe of recipes) {
    const classes = recipe.upper + recipe.lower + recipe.digits + recipe.symbols;
    lines.push("REC id=" + recipe.rid + " len=" + recipe.length +
      " classes=" + classes + " generated=" + (recipe.generated ? 1 : 0) +
      " score=" + recipe.score);
  }
  return lines;
}

function renderRank(ordered, total) {
  const lines = ["RANK count=" + ordered.length + " total=" + total];
  let position = 1;
  for (const recipe of ordered) {
    lines.push("TOP rank=" + position + " id=" + recipe.rid +
      " score=" + recipe.score + " len=" + recipe.length);
    position += 1;
  }
  return lines;
}

module.exports = { meanLength, medianLength, maxScore, outlierCount, renderFilter, renderRank };
