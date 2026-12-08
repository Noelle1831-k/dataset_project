#include "common.hpp"

namespace engine {
using namespace std;

bool domValidId(const string &id) {
    if (id.empty() || id.size() > 24) return false;
    if (id[0] < 'a' || id[0] > 'z') return false;
    for (char ch : id) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') return false;
    }
    return true;
}

i64 domRequireInt(const string &name, const string &raw) {
    i64 value = lexInteger(raw);
    i64 low = 0;
    i64 high = 0;
    if (name == "tier") { low = 1; high = 5; }
    else if (name == "enemy") { low = 0; high = 1000; }
    else if (name == "skills") { low = 0; high = 20; }
    else if (name == "time") { low = 0; high = 600; }
    else throw DomainError("BAD_ARG", "unknown stat");
    if (value < low || value > high) throw DomainError("RANGE", name + " outside bounds");
    return value;
}

i64 Quest::score() const {
    i64 raw = 1000 + (tier - 1) * 600 + enemy * 4 + skills * 260 + time * 5;
    return min<i64>(raw, 10000);
}

string Quest::band() const {
    i64 value = score();
    if (value < 3500) return "easy";
    if (value < 5500) return "moderate";
    if (value < 7500) return "hard";
    return "brutal";
}

string Quest::alert() const {
    return score() >= 8000 ? "yes" : "no";
}

string Quest::line() const {
    ostringstream out;
    out << "QUEST id=" << id << " tier=" << tier << " enemy=" << enemy
        << " skills=" << skills << " time=" << time << " score=" << score()
        << " band=" << band() << " alert=" << alert();
    return out.str();
}

Quest domBuild(const Fields &raw) {
    auto found = raw.find("id");
    if (found == raw.end() || !domValidId(found->second)) throw DomainError("BAD_ARG", "invalid quest id");
    Quest quest;
    quest.id = found->second;
    quest.tier = domRequireInt("tier", raw.count("tier") ? raw.at("tier") : "");
    quest.enemy = domRequireInt("enemy", raw.count("enemy") ? raw.at("enemy") : "");
    quest.skills = domRequireInt("skills", raw.count("skills") ? raw.at("skills") : "");
    quest.time = domRequireInt("time", raw.count("time") ? raw.at("time") : "");
    return quest;
}

Quest domChanged(const Quest &base, const Fields &changes) {
    Quest quest = base;
    if (changes.count("tier")) quest.tier = domRequireInt("tier", changes.at("tier"));
    if (changes.count("enemy")) quest.enemy = domRequireInt("enemy", changes.at("enemy"));
    if (changes.count("skills")) quest.skills = domRequireInt("skills", changes.at("skills"));
    if (changes.count("time")) quest.time = domRequireInt("time", changes.at("time"));
    return quest;
}
} // namespace engine
