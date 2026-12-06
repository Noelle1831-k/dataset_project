#include "app.hpp"

#include <algorithm>

using namespace std;

namespace analytics {

void run(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        parser::error("SYNTAX");
        return;
    }
    int count = store.count();
    if (count == 0) {
        cout << "OK STATS 0 0 0 0 0 0 0 0\n";
        return;
    }
    int total_power = 0;
    int total_loyalty = 0;
    int total_score = 0;
    vector<int> values;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        Territory *item = &store.items[index];
        total_power += item->power;
        total_loyalty += item->loyalty;
        total_score += parser::territory_score(item->power, item->loyalty, item->terrain);
        values.push_back(item->power);
    }
    sort(values.begin(), values.end());
    int middle = count / 2;
    int median = 0;
    if (count % 2 == 1) {
        median = values[middle];
    } else {
        median = (values[middle - 1] + values[middle]) / 2;
    }
    int highest = values[count - 1];
    int lowest = values[0];
    int average_power = total_power / count;
    int average_loyalty = total_loyalty / count;
    cout << "OK STATS " << count << " " << total_power << " " << average_power
         << " " << median << " " << highest << " " << lowest << " "
         << average_loyalty << " " << total_score << "\n";
}

}
