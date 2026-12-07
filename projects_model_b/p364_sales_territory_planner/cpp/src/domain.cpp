#include "common.hpp"
using namespace std;
using namespace engine;

void engine::checkRange(i64 value, i64 low, i64 high) {
    if (value < low || value > high) throw ProtocolError("RANGE");
}

Territory engine::makeTerritory(const string &id, const string &region,
                                const string &segment, const string &product,
                                i64 quota, const string &rep, i64 revenue,
                                i64 customers, i64 share) {
    checkRange(quota, 0, 1000000000LL);
    checkRange(revenue, 0, 1000000000LL);
    checkRange(customers, 0, 1000000000LL);
    checkRange(share, 0, 10000);
    Territory entity;
    entity.id = id;
    entity.region = region;
    entity.segment = segment;
    entity.product = product;
    entity.quota = quota;
    entity.rep = rep;
    entity.revenue = revenue;
    entity.customers = customers;
    entity.share = share;
    return entity;
}

Territory engine::applyUpdates(const Territory &entity, const NumericUpdates &updates) {
    Territory next = entity;
    if (updates.hasQuota) next.quota = updates.quota;
    if (updates.hasRevenue) next.revenue = updates.revenue;
    if (updates.hasCustomers) next.customers = updates.customers;
    if (updates.hasShare) next.share = updates.share;
    if (updates.hasRep) next.rep = updates.rep;
    checkRange(next.quota, 0, 1000000000LL);
    checkRange(next.revenue, 0, 1000000000LL);
    checkRange(next.customers, 0, 1000000000LL);
    checkRange(next.share, 0, 10000);
    return next;
}

i64 engine::attainmentBps(const Territory &entity) {
    if (entity.quota <= 0) return 0;
    return min((entity.revenue * 10000LL) / entity.quota, 10000LL);
}

i64 engine::customerBps(const Territory &entity) {
    return min(entity.customers * 100LL, 10000LL);
}

i64 engine::territoryScore(const Territory &entity) {
    i64 total = attainmentBps(entity) * 50 + entity.share * 25 + customerBps(entity) * 25;
    return total / 100;
}

string engine::coverageLabel(i64 score) {
    if (score < 4000) return "LOW";
    if (score >= 7000) return "STRONG";
    return "BALANCED";
}
