#include "common.hpp"

using namespace std;
using namespace engine;

Team engine::make_team(const string& id, const string& name, i64 budget) {
    Team record;
    record.id = id;
    record.name = name;
    record.budget = budget;
    return record;
}

Athlete engine::make_athlete(const string& id, const string& team,
                             const string& role, i64 skill, i64 stamina,
                             i64 salary) {
    Athlete record;
    record.id = id;
    record.team = team;
    record.role = role;
    record.skill = skill;
    record.stamina = stamina;
    record.salary = salary;
    return record;
}

i64 engine::athlete_score(const Athlete& athlete) {
    return athlete.skill * 3 + athlete.stamina;
}

i64 engine::team_power(const Team& team, const vector<Athlete>& roster) {
    (void)team;
    vector<Athlete> ordered = roster;
    sort(ordered.begin(), ordered.end(), [](const Athlete& left, const Athlete& right) {
        i64 a = athlete_score(left);
        i64 b = athlete_score(right);
        if (a != b) {
            return a > b;
        }
        return left.id < right.id;
    });
    i64 total = static_cast<i64>(roster.size()) * 5;
    for (size_t index = 0; index < ordered.size() && index < 3; ++index) {
        total += athlete_score(ordered[index]);
    }
    return total;
}

i64 engine::total_stamina(const vector<Athlete>& roster) {
    i64 total = 0;
    for (const Athlete& athlete : roster) {
        total += athlete.stamina;
    }
    return total;
}

i64 engine::total_skill(const vector<Athlete>& roster) {
    i64 total = 0;
    for (const Athlete& athlete : roster) {
        total += athlete.skill;
    }
    return total;
}

i64 engine::team_rating(const vector<Athlete>& roster) {
    i64 total = 0;
    for (const Athlete& athlete : roster) {
        total += athlete.skill * 2 + athlete.stamina;
    }
    return total;
}

void engine::apply_drill(const Athlete& athlete, const string& drill,
                         i64& skill, i64& stamina) {
    skill = athlete.skill;
    stamina = athlete.stamina;
    if (drill == "offense") {
        skill += 3;
        stamina -= 1;
    } else if (drill == "defense") {
        skill += 1;
        stamina += 2;
    } else {
        skill -= 1;
        stamina += 4;
    }
    skill = min<i64>(100, max<i64>(0, skill));
    stamina = min<i64>(100, max<i64>(0, stamina));
}

i64 engine::median(const vector<i64>& values) {
    size_t size = values.size();
    if (size == 0) {
        return 0;
    }
    if (size % 2 == 1) {
        return values[size / 2];
    }
    return (values[size / 2 - 1] + values[size / 2]) / 2;
}
