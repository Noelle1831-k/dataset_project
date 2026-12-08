#include "common.hpp"

using namespace std;
using namespace engine;

static void ensure_ready(const Registry &reg) {
    if (!reg.initialized) {
        throw Status::State;
    }
}

void engine::ops_init(Registry &reg, Journal &journal, const ParsedLine &line) {
    lex_reject(line, {"budget", "capacity", "weather", "competition"});
    lex_require(line, {"budget", "capacity", "weather", "competition"});
    i64 budget = lex_int(line, "budget", 0, 1000000000LL);
    i64 capacity = lex_int(line, "capacity", 1, 1000000LL);
    i64 weather = lex_int(line, "weather", 0, 100);
    i64 competition = lex_int(line, "competition", 0, 100);
    reg_reset(reg, budget, capacity, weather, competition);
    jrn_reset(journal);
    jrn_record(journal, "INIT", "capacity=" + to_string(capacity));
    cout << "OK INIT budget=" << budget << " capacity=" << capacity
         << " weather=" << weather << " competition=" << competition << "\n";
}

void engine::ops_book(Registry &reg, Journal &journal, const ParsedLine &line) {
    ensure_ready(reg);
    lex_reject(line, {"id", "name", "genre", "fee", "draw"});
    lex_require(line, {"id", "name", "genre", "fee", "draw"});
    i64 fee = lex_int(line, "fee", 0, 1000000000LL);
    i64 draw = lex_int(line, "draw", 0, 10000000LL);
    Artist artist = dom_make_artist(line.get("id"), line.get("name"), line.get("genre"), fee, draw);
    if (reg_find(reg, artist.id) != nullptr) {
        throw Status::Duplicate;
    }
    jrn_capture(journal, reg);
    reg_add(reg, artist);
    jrn_record(journal, "BOOK", "id=" + artist.id);
    cout << "OK BOOK id=" << artist.id << " lineup=" << reg.artists.size() << "\n";
}

void engine::ops_update(Registry &reg, Journal &journal, const ParsedLine &line) {
    ensure_ready(reg);
    lex_reject(line, {"id", "fee", "draw", "status"});
    lex_require(line, {"id"});
    Artist *artist = reg_find_mut(reg, line.get("id"));
    if (artist == nullptr) {
        throw Status::NotFound;
    }
    bool changed = false;
    i64 fee = artist->fee;
    i64 draw = artist->draw;
    bool active = artist->active;
    if (line.has("fee")) {
        fee = lex_int(line, "fee", 0, 1000000000LL);
        changed = true;
    }
    if (line.has("draw")) {
        draw = lex_int(line, "draw", 0, 10000000LL);
        changed = true;
    }
    if (line.has("status")) {
        if (!dom_parse_status(line.get("status"), active)) {
            throw Status::BadArg;
        }
        changed = true;
    }
    if (!changed) {
        throw Status::BadArg;
    }
    jrn_capture(journal, reg);
    artist->fee = fee;
    artist->draw = draw;
    artist->active = active;
    jrn_record(journal, "UPDATE", "id=" + artist->id);
    cout << "OK UPDATE id=" << artist->id << " fee=" << artist->fee
         << " draw=" << artist->draw << " status="
         << (artist->active ? "active" : "inactive") << "\n";
}

void engine::ops_remove(Registry &reg, Journal &journal, const ParsedLine &line) {
    ensure_ready(reg);
    lex_reject(line, {"id"});
    lex_require(line, {"id"});
    if (reg_find(reg, line.get("id")) == nullptr) {
        throw Status::NotFound;
    }
    jrn_capture(journal, reg);
    reg_remove(reg, line.get("id"));
    jrn_record(journal, "REMOVE", "id=" + line.get("id"));
    cout << "OK REMOVE id=" << line.get("id") << " lineup=" << reg.artists.size() << "\n";
}

void engine::ops_run(Registry &reg, Journal &journal, const ParsedLine &line) {
    ensure_ready(reg);
    lex_reject(line, {"tickets", "price", "promo"});
    lex_require(line, {"tickets", "price", "promo"});
    i64 tickets = lex_int(line, "tickets", 0, 1000000LL);
    i64 price = lex_int(line, "price", 0, 1000);
    i64 promo = lex_int(line, "promo", 0, 1000000LL);
    if (reg_active_indices(reg).empty()) {
        throw Status::Empty;
    }
    jrn_capture(journal, reg);
    i64 factor = 100 + reg.weather - reg.competition;
    i64 demand = (reg_sum_active(reg, false) * factor) / 100 + promo * 5;
    i64 attendance = min(reg.capacity, min(tickets, demand));
    i64 revenue = attendance * price;
    i64 cost = reg_sum_active(reg, true) + promo * 3 + attendance * 2;
    i64 profit = revenue - cost;
    reg.budget += profit;
    reg.total_revenue += revenue;
    reg.total_cost += cost;
    reg.day += 1;
    reg.last_attendance = attendance;
    i64 ratio = (attendance * 100) / reg.capacity;
    i64 satisfaction = 40 + reg.weather / 2 - reg.competition / 3
        + min<i64>(30, reg_genre_count(reg) * 6) + min<i64>(20, ratio / 5);
    satisfaction = dom_clamp(satisfaction, 0, 100);
    reg.last_satisfaction = satisfaction;
    string alert = "none";
    if (reg.budget < 0) {
        alert = "bankrupt";
    } else if (satisfaction < 40) {
        alert = "risk";
    } else if (attendance == reg.capacity) {
        alert = "soldout";
    } else if (reg.competition >= 70) {
        alert = "competition";
    }
    jrn_record(journal, "RUN", "day=" + to_string(reg.day));
    cout << "OK RUN day=" << reg.day << " attendance=" << attendance
         << " revenue=" << revenue << " cost=" << cost << " profit=" << profit
         << " budget=" << reg.budget << " satisfaction=" << satisfaction
         << " alert=" << alert << "\n";
}

void engine::ops_rollback(Registry &reg, Journal &journal, const ParsedLine &line) {
    ensure_ready(reg);
    lex_reject(line, {"steps"});
    lex_require(line, {"steps"});
    i64 steps = lex_int(line, "steps", 1, 1024);
    jrn_rollback(journal, reg, steps);
    jrn_record(journal, "ROLLBACK", "steps=" + to_string(steps));
    cout << "OK ROLLBACK steps=" << steps << " day=" << reg.day
         << " lineup=" << reg.artists.size() << " budget=" << reg.budget << "\n";
}
