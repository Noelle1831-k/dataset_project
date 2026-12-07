#include "common.hpp"
using namespace std;
using namespace engine;

string engine::normalise_role(string text) {
    for (char& ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (text == "GUARD" || text == "WING" || text == "POST") return text;
    return "";
}

i64 engine::age_factor(i64 age) {
    if (age <= 20) return 100;
    if (age <= 24) return 80;
    if (age <= 28) return 60;
    if (age <= 32) return 40;
    return 20;
}

i64 engine::overall_score(const Player& player) {
    return (player.skill * 6 + player.potential * 3 + age_factor(player.age)) / 10;
}

Player engine::create_player(const string& id, const string& name, const string& role,
                             i64 age, i64 skill, i64 potential, i64 fee) {
    Player player;
    player.id = id;
    player.name = name;
    player.role = role;
    player.age = age;
    player.skill = skill;
    player.potential = potential;
    player.fee = fee;
    player.score = overall_score(player);
    return player;
}

bool engine::role_ok(const string& role) {
    return role == "GUARD" || role == "WING" || role == "POST";
}

bool engine::rating_ok(i64 value) {
    return value >= MIN_RATING && value <= MAX_RATING;
}
