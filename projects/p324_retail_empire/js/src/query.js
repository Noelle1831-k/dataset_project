"use strict";

function sortedProducts(store) {
  const keys = Array.from(store.products.keys());
  keys.sort(function (a, b) {
    return a - b;
  });
  const result = [];
  for (let i = 0; i < keys.length; i += 1) {
    result.push(store.products.get(keys[i]));
  }
  return result;
}

function byCategory(store, category) {
  const result = [];
  const products = sortedProducts(store);
  for (let i = 0; i < products.length; i += 1) {
    if (products[i].category === category) {
      result.push(products[i]);
    }
  }
  return result;
}

function totalUnits(products) {
  let total = 0;
  for (let i = 0; i < products.length; i += 1) {
    total += products[i].stock;
  }
  return total;
}

function countInStock(products) {
  let count = 0;
  for (let i = 0; i < products.length; i += 1) {
    if (products[i].stock > 0) {
      count += 1;
    }
  }
  return count;
}

function inventoryValue(products) {
  let value = 0;
  for (let i = 0; i < products.length; i += 1) {
    value += products[i].cost * products[i].stock;
  }
  return value;
}

function cogsFor(products) {
  let value = 0;
  for (let i = 0; i < products.length; i += 1) {
    value += products[i].cost * products[i].sold;
  }
  return value;
}

function averagePrice(products) {
  if (products.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < products.length; i += 1) {
    total += products[i].price;
  }
  return Math.floor(total / products.length);
}

function bestSeller(products) {
  if (products.length === 0) {
    return -1;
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
  return best.sku;
}

module.exports = {
  sortedProducts, byCategory, totalUnits, countInStock,
  inventoryValue, cogsFor, averagePrice, bestSeller
};
