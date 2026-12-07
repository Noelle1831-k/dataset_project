#include "app.h"

void print_stats(Race *race) {
    int count = race->count;
    int finished = 0;
    long long total_progress = 0;
    long long total_damage = 0;
    long long total_fuel = 0;
    for (int index = 0; index < count; index += 1) {
        Vehicle *vehicle = &race->vehicles[index];
        if (vehicle->finished) {
            finished += 1;
        }
        total_progress += vehicle->progress;
        total_damage += vehicle->damage;
        total_fuel += vehicle->fuel;
    }
    Vehicle *leader = race_leader(race);
    const char *leader_name = leader == NULL ? "-" : leader->id;
    long long avg_progress = count > 0 ? total_progress / count : 0;
    long long avg_damage = count > 0 ? total_damage / count : 0;
    long long avg_fuel = count > 0 ? total_fuel / count : 0;
    printf("STATS %d %d %s %lld %lld %lld %d\n", count, finished,
           leader_name, avg_progress, avg_damage, avg_fuel, race->clock);
}
