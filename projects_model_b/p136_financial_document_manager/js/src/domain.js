"use strict";

const STATUS = Object.freeze({ ACTIVE: "ACTIVE", DUE: "DUE", EXPIRED: "EXPIRED" });

function buildDocument(docId, category, amount, retention, security) {
  if (!docId || !category || amount < 0 || retention < 0 || security < 1 || security > 5) {
    return null;
  }
  return { docId, category, amount, retention, security, version: 1 };
}

function withPolicy(doc, amount, retention, security) {
  if (amount < 0 || retention < 0 || security < 1 || security > 5) {
    return null;
  }
  return {
    docId: doc.docId,
    category: doc.category,
    amount,
    retention,
    security,
    version: doc.version + 1,
  };
}

function statusFor(doc, day) {
  if (doc.retention < day) {
    return STATUS.EXPIRED;
  }
  if (doc.retention === day) {
    return STATUS.DUE;
  }
  return STATUS.ACTIVE;
}

function cloneDocument(doc) {
  return {
    docId: doc.docId,
    category: doc.category,
    amount: doc.amount,
    retention: doc.retention,
    security: doc.security,
    version: doc.version,
  };
}

module.exports = { STATUS, buildDocument, withPolicy, statusFor, cloneDocument };
