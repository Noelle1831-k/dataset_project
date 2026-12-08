#include "common.hpp"
#include <array>
#include <unordered_map>

using namespace std;
using namespace engine;

namespace {
const unordered_map<string, int>& sector_weights() {
    static const unordered_map<string, int> values = {
        {"civil", 0}, {"defense", 3}, {"research", 2}, {"infra", 1}
    };
    return values;
}

const unordered_map<string, int>& sector_mults() {
    static const unordered_map<string, int> values = {
        {"civil", 9500}, {"defense", 11000}, {"research", 10500}, {"infra", 9000}
    };
    return values;
}
}

namespace engine {
namespace domain {

bool valid_token(const string& text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_sector(const string& sector) {
    return sector_weights().find(sector) != sector_weights().end();
}

string plan_status(const Plan& plan) {
    if (plan.progress >= plan.cost) {
        return "complete";
    }
    if (plan.progress > 0) {
        return "active";
    }
    return "pending";
}

i64 ratio_bp(const Plan& plan) {
    return (plan.progress * 10000) / plan.cost;
}

i64 score_plan(const Plan& plan) {
    i64 multiplier = 12 + plan.priority * 3 + sector_weights().at(plan.sector);
    return (ratio_bp(plan) * multiplier) / 100;
}

string grade_for(i64 score) {
    if (score >= 2200) return "A";
    if (score >= 1600) return "B";
    if (score >= 1000) return "C";
    if (score >= 500) return "D";
    return "F";
}

i64 effective_gain(i64 amount, const string& sector) {
    i64 gain = (amount * sector_mults().at(sector)) / 10000;
    return gain < 1 ? 1 : gain;
}

}
}
