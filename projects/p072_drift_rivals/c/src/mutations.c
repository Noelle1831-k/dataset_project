#include "app.h"

/* Run simulation and upgrade transitions with clamped invariants. */

RunResult simulate_run(World *w, Car *car, int speed, int entry, int drift) {
    RunResult result;
    long long score = 0;
    int damage = car->damage;
    int grip = car->grip;
    int power = car->power;
    int links = 0;
    int i;
    for (i = 0; i < w->segments; i += 1) {
        int curve = (w->base * 31 + i * 17) % 100;
        int flow = curve;
        long long control;
        int linked;
        long long mult;
        long long seg;
        int extra;
        if (curve >= entry) {
            flow = -curve;
        }
        control = (long long)grip * 3 + power + entry / 4 - drift / 3
            - damage / 2;
        linked = drift >= 40 && curve >= 20;
        mult = 10000;
        if (linked) {
            mult = 10000 + 250LL * i;
            if (mult > 30000) {
                mult = 30000;
            }
            links += 1;
        }
        seg = tdiv((long long)speed * control * mult, 10000);
        if (flow < 0) {
            long long cut = tdiv(seg * (-flow), 200);
            seg = seg - cut;
        }
        score += seg;
        extra = drift / 10 + (curve - entry > 0 ? curve - entry : 0) / 8;
        damage += extra;
        if (damage > 100) {
            damage = 100;
        }
        if (damage < 0) {
            damage = 0;
        }
    }
    car->damage = damage;
    car->runs += 1;
    w->runs += 1;
    if (score > car->best) {
        car->best = score;
    }
    result.score = score;
    result.best = car->best;
    result.damage = damage;
    result.combo = 10000 + 250LL * links;
    if (result.combo > 30000) {
        result.combo = 30000;
    }
    result.links = links;
    return result;
}

void apply_upgrade(Car *car, int grip_delta, int power_delta) {
    int grip = car->grip + grip_delta;
    int power = car->power + power_delta;
    if (grip < 1) {
        grip = 1;
    }
    if (grip > 100) {
        grip = 100;
    }
    if (power < 1) {
        power = 1;
    }
    if (power > 100) {
        power = 100;
    }
    car->grip = grip;
    car->power = power;
}
