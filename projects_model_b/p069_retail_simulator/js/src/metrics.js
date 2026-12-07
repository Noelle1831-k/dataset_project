"use strict";

function truncDiv(value, divisor) {
  if (value >= 0) {
    return Math.floor(value / divisor);
  }
  return -Math.floor(-value / divisor);
}

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function calculateKpis(state) {
  const products = Object.values(state.products);
  const count = products.length;
  let totalPrice = 0;
  let totalStock = 0;
  let totalRevenue = 0;
  let totalMargin = 0;
  let totalSold = 0;
  const prices = [];
  for (const item of products) {
    totalPrice += item.price;
    totalStock += item.stock;
    totalRevenue += item.revenue;
    totalMargin += item.margin;
    totalSold += item.sold;
    prices.push(item.price);
  }
  const avgPrice = count === 0 ? 0 : Math.floor(totalPrice / count);
  const avgStock = count === 0 ? 0 : Math.floor(totalStock / count);
  const marginBps =
    totalRevenue > 0 ? truncDiv(totalMargin * 10000, totalRevenue) : 0;
  return {
    avgPrice,
    medianPrice: median(prices),
    avgStock,
    marginBps,
    revenue: totalRevenue,
    margin: totalMargin,
    sold: totalSold,
  };
}

function renderFilter(matched, rows) {
  const lines = [`FILTER matched=${matched} shown=${rows.length}`];
  for (const item of rows) {
    lines.push(
      `PRODUCT sku=${item.sku} price=${item.price} stock=${item.stock} ` +
        `sold=${item.sold} margin=${item.margin}`
    );
  }
  return lines;
}

function renderReport(summary, kpis, top) {
  const lines = [
    `REPORT tick=${summary.tick} products=${summary.products} ` +
      `capital=${summary.capital} inventory=${summary.inventory} ` +
      `equity=${summary.equity} revenue=${kpis.revenue} ` +
      `margin=${kpis.margin} sold=${kpis.sold} ` +
      `reputation=${summary.reputation} history=${summary.history}`,
    `KPI avg_price=${kpis.avgPrice} median_price=${kpis.medianPrice} ` +
      `avg_stock=${kpis.avgStock} margin_bps=${kpis.marginBps}`,
  ];
  for (let index = 0; index < top.length; index += 1) {
    const item = top[index];
    lines.push(
      `TOP rank=${index + 1} sku=${item.sku} margin=${item.margin} ` +
        `revenue=${item.revenue}`
    );
  }
  return lines;
}

module.exports = { calculateKpis, renderFilter, renderReport, truncDiv };
