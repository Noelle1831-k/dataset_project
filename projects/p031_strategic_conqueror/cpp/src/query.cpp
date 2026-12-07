#include "app.hpp"

string do_state(World &world, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    Territory *rec = world.get(args[0]);
    if (rec == NULL) {
        return "ERR NO_ID";
    }
    string out = "STATE " + args[0] + " " + rec->owner + " " + rec->terrain;
    out += " " + to_string(rec->troops);
    out += " " + to_string(rec->gold);
    out += " " + to_string(rec->power);
    return out;
}

string do_query(World &world, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int count = 0;
    int troops = 0;
    int gold = 0;
    vector<string> ids = world.ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Territory *rec = world.get(ids[i]);
        if (rec->owner == args[0]) {
            count += 1;
            troops += rec->troops;
            gold += rec->gold;
        }
    }
    if (count == 0) {
        return "ERR NO_ID";
    }
    return "QUERY " + args[0] + " " + to_string(count) + " " + to_string(troops) + " " + to_string(gold);
}

bool owned_by(const Territory &rec, const string &owner) {
    return rec.owner == owner;
}

int territory_total_power(const Territory &rec) {
    return (rec.troops * terrain_mul(rec.terrain)) / 100;
}
