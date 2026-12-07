#include "common.hpp"
using namespace std;
namespace engine {
bool terrainFromName(const string &name, Terrain &out) {
    if (name == "plain") out = Terrain::Plain;
    else if (name == "forest") out = Terrain::Forest;
    else if (name == "hill") out = Terrain::Hill;
    else if (name == "fort") out = Terrain::Fort;
    else return false;
    return true;
}
string terrainName(Terrain terrain) {
    const char *names[] = {"plain", "forest", "hill", "fort"};
    return names[static_cast<int>(terrain)];
}
i64 scoreOf(const Territory &item) {
    const i64 bonus[] = {0, 40, 90, 160};
    return item.troops * 5 + item.supply * 3 + item.intel * 2 + bonus[static_cast<int>(item.terrain)];
}
Status statusOf(const Territory &item) {
    if (item.troops == 0) return Status::Routed;
    if (item.supply < 200) return Status::Strained;
    return Status::Ready;
}
string statusName(Status status) {
    switch (status) {
    case Status::Routed: return "routed";
    case Status::Strained: return "strained";
    default: return "ready";
    }
}
} // namespace engine
