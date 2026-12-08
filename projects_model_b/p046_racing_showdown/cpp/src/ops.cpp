#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::opsApplyStrategy(Car &car, DriveMode mode, i64 aggression) {
    if (car.status != CarStatus::Active) {
        return Status::StateError;
    }
    car.mode = mode;
    car.aggression = aggression;
    return Status::Ok;
}

static bool updateCar(RaceState &state, Car &car, size_t index, i64 tick, vector<string> &events) {
    i64 cost = domModeCost(car.mode);
    bool stall = false;
    if (car.energy < cost) {
        car.energy = 0;
        stall = true;
    } else {
        car.energy -= cost;
    }
    i64 delta = domTickDelta(car, state.config);
    if (stall) {
        delta /= 2;
        events.push_back("EVENT id=" + car.cid + " kind=STALL");
    }
    if (static_cast<i64>(index) + tick >= 0 && (tick + static_cast<i64>(index)) % 6 == 0) {
        i64 loss = domObstacleLoss(car);
        i64 applied = delta > loss ? loss : delta - 1;
        delta = delta > loss ? delta - loss : 1;
        events.push_back("EVENT id=" + car.cid + " kind=OBSTACLE loss=" + to_string(applied));
    }
    if (car.mode == DriveMode::Attack && car.aggression >= 50 && car.boost >= 20 && tick % 4 == 0) {
        i64 gain = 5 + car.boost / 10;
        delta += gain;
        events.push_back("EVENT id=" + car.cid + " kind=BOOST gain=" + to_string(gain));
    }
    car.dist += delta;
    car.score += delta / 2;
    i64 newLap = min(state.config.laps, car.dist / state.config.track);
    if (newLap > car.lap) {
        i64 lapGain = 100 * (newLap - car.lap);
        car.score += lapGain;
        car.energy = min(static_cast<i64>(100), car.energy + 15);
        events.push_back("EVENT id=" + car.cid + " kind=LAP lap=" + to_string(newLap) +
                         " gain=" + to_string(lapGain));
    }
    car.lap = newLap;
    return car.dist >= state.config.totalDistance();
}

void engine::opsRunSteps(RaceState &state, i64 count, ostream &out) {
    i64 total = state.config.totalDistance();
    for (i64 step = 0; step < count; ++step) {
        state.tick += 1;
        i64 tick = state.tick;
        vector<string> events;
        vector<Car *> updated;
        vector<Car *> finishers;
        for (size_t index = 0; index < state.cars.size(); ++index) {
            Car &car = state.cars[index];
            if (car.status != CarStatus::Active) {
                continue;
            }
            bool reached = updateCar(state, car, index, tick, events);
            updated.push_back(&car);
            if (reached) {
                finishers.push_back(&car);
            }
        }
        sort(finishers.begin(), finishers.end(), [](const Car *left, const Car *right) {
            if (left->dist != right->dist) {
                return left->dist > right->dist;
            }
            return left->cid < right->cid;
        });
        vector<string> finishEvents;
        for (Car *car : finishers) {
            car->status = CarStatus::Finished;
            state.finishOrder.push_back(car->cid);
            car->finishPos = static_cast<i64>(state.finishOrder.size());
            i64 bonus = domFinishBonus(car->finishPos);
            car->score += bonus;
            finishEvents.push_back("EVENT id=" + car->cid + " kind=FINISH pos=" +
                                   to_string(car->finishPos) + " bonus=" + to_string(bonus));
        }
        out << "TICK t=" << tick << "\n";
        for (const string &line : events) {
            out << line << "\n";
        }
        for (const string &line : finishEvents) {
            out << line << "\n";
        }
        for (Car *car : updated) {
            out << "CAR id=" << car->cid << " dist=" << car->dist << " lap=" << car->lap
                << " energy=" << car->energy << " score=" << car->score
                << " status=" << (car->status == CarStatus::Finished ? "FINISHED" : "ACTIVE");
            if (car->status == CarStatus::Finished) {
                out << " pos=" << car->finishPos;
            }
            out << "\n";
        }
        size_t active = 0;
        for (const auto &car : state.cars) {
            if (car.status == CarStatus::Active) {
                active += 1;
            }
        }
        out << "END t=" << tick << " active=" << active << " finished="
            << state.finishOrder.size() << " total=" << total << "\n";
    }
}
