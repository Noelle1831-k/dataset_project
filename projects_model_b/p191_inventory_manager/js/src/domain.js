"use strict";

const SKU_MAX = 32;
const STATUS_OUT = "OUT";
const STATUS_LOW = "LOW";
const STATUS_OK = "OK";
const MAX_MONEY = 1000000000;
const MAX_UNITS = 1000000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validateSku(sku) {
  if (typeof sku !== "string" || sku.length < 1 || sku.length > SKU_MAX) {
    throw new DomainError("ARG");
  }
  for (let index = 0; index < sku.length; index += 1) {
    if (!/[A-Za-z0-9_-]/.test(sku[index])) {
      throw new DomainError("ARG");
    }
  }
  return sku;
}

function createItem(sku, price, unitCost, reorder) {
  return {
    sku,
    price,
    unitCost,
    reorder,
    stock: 0,
    received: 0,
    sold: 0,
    stockouts: 0,
  };
}

function buildItem(sku, price, unitCost, reorder) {
  validateSku(sku);
  if (price < 0 || unitCost < 0 || reorder < 0) {
    throw new DomainError("ARG");
  }
  return createItem(sku, price, unitCost, reorder);
}

function cloneItem(item) {
  if (item === null || item === undefined) {
    return null;
  }
  const copy = createItem(item.sku, item.price, item.unitCost, item.reorder);
  copy.stock = item.stock;
  copy.received = item.received;
  copy.sold = item.sold;
  copy.stockouts = item.stockouts;
  return copy;
}

function itemValue(item) {
  return item.stock * item.unitCost;
}

function stockStatus(item) {
  if (item.stock === 0) {
    return STATUS_OUT;
  }
  if (item.stock <= item.reorder) {
    return STATUS_LOW;
  }
  return STATUS_OK;
}

function weightedCost(stock, oldCost, qty, incomingCost) {
  const totalUnits = stock + qty;
  if (totalUnits === 0) {
    return 0;
  }
  return Math.floor((stock * oldCost + qty * incomingCost) / totalUnits);
}

module.exports = {
  DomainError,
  MAX_MONEY,
  MAX_UNITS,
  STATUS_LOW,
  STATUS_OK,
  STATUS_OUT,
  buildItem,
  cloneItem,
  createItem,
  itemValue,
  stockStatus,
  validateSku,
  weightedCost,
};
