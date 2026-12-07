#include "common.hpp"
using namespace std;
using namespace engine;

string engine::kind_name(Kind kind) {
    if (kind == Kind::Scout) return "SCOUT";
    if (kind == Kind::Drone) return "DRONE";
    return "TANK";
}

Kind engine::kind_from_name(const string& name) {
    if (name == "SCOUT") return Kind::Scout;
    if (name == "DRONE") return Kind::Drone;
    if (name == "TANK") return Kind::Tank;
    throw ProtocolError("ARG");
}

int engine::kind_speed(Kind kind) {
    if (kind == Kind::Scout) return 1;
    if (kind == Kind::Drone) return 2;
    return 3;
}

int engine::kind_points(Kind kind) {
    if (kind == Kind::Scout) return 10;
    if (kind == Kind::Drone) return 20;
    return 30;
}

bool Alien::damage(int amount) {
    if (amount <= 0) return false;
    hp = max(0, hp - amount);
    if (hp == 0) {
        alive = false;
        return true;
    }
    return false;
}

Alien engine::build_alien(int aid, Kind kind, int x, int hp) {
    if (aid < 1 || hp < 1 || hp > 5) throw ProtocolError("DOMAIN");
    Alien alien;
    alien.aid = aid;
    alien.kind = kind;
    alien.x = x;
    alien.hp = hp;
    alien.max_hp = hp;
    alien.points = kind_points(kind) * hp;
    alien.alive = true;
    return alien;
}

string engine::state_header(const GameState& state, int alive, int total) {
    const string game = state.game_over ? "OVER" : "ACTIVE";
    ostringstream out;
    out << "STATE width=" << state.width << " wave=" << state.wave
        << " tick=" << state.tick << " score=" << state.score
        << " ship=" << state.ship_x << " shields=" << state.shields
        << " alive=" << alive << " total=" << total << " game=" << game;
    return out.str();
}

string engine::alien_line(const Alien& alien) {
    ostringstream out;
    out << "ALIEN id=" << alien.aid << " kind=" << kind_name(alien.kind)
        << " x=" << alien.x << " hp=" << alien.hp << "/" << alien.max_hp
        << " status=" << (alien.alive ? "ALIVE" : "DEAD")
        << " points=" << alien.points;
    return out.str();
}
