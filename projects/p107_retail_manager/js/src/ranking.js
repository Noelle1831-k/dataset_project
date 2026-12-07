"use strict";

function profitOf(sku) {
  return sku.revenue - sku.cogs;
}

function rank(state, k) {
  const rows = Array.from(state.skus.values());
  rows.sort((a, b) => {
    const pa = profitOf(a);
    const pb = profitOf(b);
    if (pa !== pb) {
      return pb - pa;
    }
    if (a.revenue !== b.revenue) {
      return b.revenue - a.revenue;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  const lines = [];
  const limit = k < rows.length ? k : rows.length;
  let index = 0;
  while (index < limit) {
    const sku = rows[index];
    lines.push(
      "RANK " +
        (index + 1) +
        " " +
        sku.id +
        " profit=" +
        profitOf(sku) +
        " revenue=" +
        sku.revenue +
        " sold=" +
        sku.sold
    );
    index += 1;
  }
  return lines;
}

module.exports = { profitOf, rank };
