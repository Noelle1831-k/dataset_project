#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

vector<CropView> sortCrops(vector<CropView> items) {
    sort(items.begin(), items.end(), [](const CropView &left, const CropView &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.id < right.id;
    });
    return items;
}

vector<GoodView> sortGoods(vector<GoodView> items) {
    sort(items.begin(), items.end(), [](const GoodView &left, const GoodView &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.name < right.name;
    });
    return items;
}

const Crop *bestCrop(const Farm &farm, long long &value) {
    if (farm.crops.empty()) {
        return nullptr;
    }
    const Crop *choice = nullptr;
    long long choiceValue = -1;
    for (size_t i = 0; i < farm.crops.size(); i += 1) {
        const Crop &crop = farm.crops[i];
        long long current = cropValue(farm, crop);
        if (current > choiceValue) {
            choice = &crop;
            choiceValue = current;
        } else if (current == choiceValue && choice != nullptr && crop.id < choice->id) {
            choice = &crop;
        }
    }
    value = choiceValue;
    return choice;
}

int topGood(const Farm &farm, long long &qty, long long &value) {
    int choice = -1;
    long long choiceValue = -1;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        long long current = farm.stock[good] * marketPrice(farm, good);
        if (current > choiceValue) {
            choice = good;
            choiceValue = current;
        } else if (current == choiceValue && choice >= 0) {
            string left = GOOD_NAMES[good];
            string right = GOOD_NAMES[choice];
            if (left < right) {
                choice = good;
            }
        }
    }
    if (choice < 0 || farm.stock[choice] <= 0) {
        return -1;
    }
    qty = farm.stock[choice];
    value = choiceValue;
    return choice;
}

vector<string> rankLines(const Farm &farm) {
    vector<string> lines;
    long long value = 0;
    const Crop *crop = bestCrop(farm, value);
    if (crop == nullptr) {
        lines.push_back("BEST CROP NONE");
    } else {
        ostringstream out;
        out << "BEST CROP kind=" << CROP_NAMES[crop->kind] << " id=" << crop->id
            << " value=" << value;
        lines.push_back(out.str());
    }
    long long qty = 0;
    int good = topGood(farm, qty, value);
    if (good < 0) {
        lines.push_back("BEST GOOD NONE");
    } else {
        ostringstream out;
        out << "BEST GOOD name=" << GOOD_NAMES[good] << " qty=" << qty
            << " value=" << value;
        lines.push_back(out.str());
    }
    return lines;
}
