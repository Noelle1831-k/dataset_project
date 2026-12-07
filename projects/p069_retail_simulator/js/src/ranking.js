"use strict";

function profitOf(product) {
  return product.revenue - product.cost * product.sold;
}

function compareWords(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function topProducts(store, limit, category) {
  const candidates = [];
  for (const product of store.products) {
    if (category === "*" || product.category === category) {
      candidates.push(product);
    }
  }
  candidates.sort((a, b) => {
    const profitA = profitOf(a);
    const profitB = profitOf(b);
    if (profitA !== profitB) {
      return profitB - profitA;
    }
    if (a.sold !== b.sold) {
      return b.sold - a.sold;
    }
    return compareWords(a.id, b.id);
  });
  const result = [];
  for (const product of candidates) {
    if (result.length >= limit) {
      break;
    }
    result.push([product, profitOf(product)]);
  }
  return result;
}

module.exports = { profitOf, topProducts };
