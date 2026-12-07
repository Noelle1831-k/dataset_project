"use strict";

function compareProducts(left, right) {
  if (left.revenue !== right.revenue) {
    return right.revenue - left.revenue;
  }
  if (left.sold !== right.sold) {
    return right.sold - left.sold;
  }
  return left.sku - right.sku;
}

function rankProducts(products, limit) {
  const ordered = products.slice();
  ordered.sort(compareProducts);
  if (limit > 0 && limit < ordered.length) {
    ordered.length = limit;
  }
  if (ordered.length === 0) {
    return ["RANK EMPTY"];
  }
  const lines = [];
  for (let i = 0; i < ordered.length; i += 1) {
    const product = ordered[i];
    lines.push("RANK " + (i + 1) + " " + product.sku + " " + product.name +
      " " + product.revenue + " " + product.sold);
  }
  return lines;
}

function leader(products) {
  if (products.length === 0) {
    return null;
  }
  let best = products[0];
  for (let i = 1; i < products.length; i += 1) {
    const product = products[i];
    if (product.revenue > best.revenue) {
      best = product;
    } else if (product.revenue === best.revenue && product.sku < best.sku) {
      best = product;
    }
  }
  return best;
}

module.exports = { compareProducts, rankProducts, leader };
