"use strict";
const CATEGORIES = Object.freeze(["museum", "landmark", "festival", "gallery", "heritage"]);
function isCategory(value) {
  return CATEGORIES.includes(value);
}
function createSite(sid, country, city, category, rating, cost) {
  if (!isCategory(category) || !Number.isInteger(rating) || !Number.isInteger(cost)) {
    return null;
  }
  if (rating < 0 || rating > 100 || cost < 0 || cost > 1000000) {
    return null;
  }
  return { sid, country, city, category, rating, cost };
}
function copySite(site) {
  return createSite(site.sid, site.country, site.city, site.category, site.rating, site.cost);
}
function scoreFor(site) {
  return site.rating * 100 + Math.floor((1000000 - site.cost) / 1000);
}
function siteLine(site) {
  return `${site.sid} ${site.country} ${site.city} ${site.category} ${site.rating} ${site.cost}`;
}
function canonicalSite(site) {
  const score = scoreFor(site);
  return `SITE id=${site.sid} country=${site.country} city=${site.city} category=${site.category} rating=${site.rating} cost=${site.cost} score=${score}`;
}
module.exports = { CATEGORIES, isCategory, createSite, copySite, scoreFor, siteLine, canonicalSite };
