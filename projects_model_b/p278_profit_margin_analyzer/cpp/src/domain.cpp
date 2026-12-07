#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::truncDiv(i64 numerator, i64 denominator) {
    if (denominator == 0) {
        return 0;
    }
    const bool negative = (numerator < 0) != (denominator < 0);
    const i64 quotient = llabs(numerator) / llabs(denominator);
    return negative ? -quotient : quotient;
}

i64 engine::marginBps(i64 revenue, i64 cost) {
    if (revenue <= 0) {
        return 0;
    }
    return truncDiv((revenue - cost) * MARGIN_SCALE, revenue);
}

string engine::formatPct(i64 bps) {
    const i64 value = llabs(bps);
    ostringstream out;
    if (bps < 0) {
        out << "-";
    }
    out << value / 100 << "." << setw(2) << setfill('0') << value % 100;
    return out.str();
}

bool engine::validId(const string &value) {
    if (value.empty() || value.size() > static_cast<size_t>(MAX_ID_LEN)) {
        return false;
    }
    for (char ch : value) {
        const unsigned char byte = static_cast<unsigned char>(ch);
        if (!isalnum(byte) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

i64 Entity::profit() const {
    return revenue - cost;
}

i64 Entity::bps() const {
    return marginBps(revenue, cost);
}

string Entity::grade() const {
    if (profit() < 0) {
        return "L";
    }
    if (bps() >= STRONG_BPS) {
        return "A";
    }
    if (bps() >= SOLID_BPS) {
        return "B";
    }
    if (bps() >= FAIR_BPS) {
        return "C";
    }
    return "D";
}

string Entity::alert() const {
    if (profit() < 0) {
        return "LOSS";
    }
    if (bps() < FAIR_BPS) {
        return "THIN";
    }
    if (bps() < SOLID_BPS) {
        return "FAIR";
    }
    if (bps() < STRONG_BPS) {
        return "SOLID";
    }
    return "STRONG";
}

Entity engine::buildEntity(const string &id, i64 revenue, i64 cost) {
    Entity entity;
    entity.id = id;
    entity.revenue = revenue;
    entity.cost = cost;
    return entity;
}
