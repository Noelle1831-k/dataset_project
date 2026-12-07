#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
vector<const Exercise *> Registry::usable(const Client &client) const {
    vector<const Exercise *> pool;
    for (const auto &entry : exercises) {
        if (compatible(client, entry.second)) pool.push_back(&entry.second);
    }
    return pool;
}

int Registry::exercise_count() const {
    return static_cast<int>(exercises.size());
}

int Registry::client_count() const {
    return static_cast<int>(clients.size());
}

i64 Registry::total_volume() const {
    i64 total = 0;
    for (const auto &entry : clients) total += entry.second.total;
    return total;
}
}
