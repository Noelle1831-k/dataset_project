#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

vector<string> queryCrops(const Farm &farm, const string &mode) {
    vector<CropView> items;
    for (size_t i = 0; i < farm.crops.size(); i += 1) {
        const Crop &crop = farm.crops[i];
        string status = growthLabel(crop);
        if (!mode.empty() && mode != status) {
            continue;
        }
        CropView view;
        view.id = crop.id;
        view.kind = crop.kind;
        view.qty = crop.qty;
        view.age = crop.age;
        view.grow = CROP_GROW[crop.kind];
        view.value = cropValue(farm, crop);
        view.status = status;
        items.push_back(view);
    }
    if (items.empty()) {
        return {"CROPS EMPTY"};
    }
    vector<string> lines;
    vector<CropView> ordered = sortCrops(items);
    for (size_t i = 0; i < ordered.size(); i += 1) {
        const CropView &item = ordered[i];
        ostringstream out;
        out << "CROP id=" << item.id << " kind=" << CROP_NAMES[item.kind]
            << " qty=" << item.qty << " age=" << item.age << " grow=" << item.grow
            << " value=" << item.value << " status=" << item.status;
        lines.push_back(out.str());
    }
    return lines;
}

vector<string> queryAnimals(const Farm &farm, const string &mode) {
    vector<Animal> items;
    for (size_t i = 0; i < farm.animals.size(); i += 1) {
        const Animal &animal = farm.animals[i];
        string status = animal.age >= ANIMAL_MATURE[animal.kind] ? "PRODUCING" : "YOUNG";
        if (!mode.empty() && mode != status) {
            continue;
        }
        items.push_back(animal);
    }
    if (items.empty()) {
        return {"ANIMALS EMPTY"};
    }
    sort(items.begin(), items.end(), [](const Animal &left, const Animal &right) {
        return left.id < right.id;
    });
    vector<string> lines;
    for (size_t i = 0; i < items.size(); i += 1) {
        const Animal &item = items[i];
        int kind = item.kind;
        string status = item.age >= ANIMAL_MATURE[kind] ? "PRODUCING" : "YOUNG";
        ostringstream out;
        out << "ANIMAL id=" << item.id << " kind=" << ANIMAL_NAMES[kind]
            << " qty=" << item.qty << " age=" << item.age
            << " mature=" << ANIMAL_MATURE[kind] << " interval=" << ANIMAL_INTERVAL[kind]
            << " product=" << GOOD_NAMES[ANIMAL_PRODUCT[kind]] << " status=" << status;
        lines.push_back(out.str());
    }
    return lines;
}

vector<string> queryInventory(const Farm &farm) {
    vector<GoodView> items;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        long long qty = farm.stock[good];
        if (qty <= 0) {
            continue;
        }
        GoodView view;
        view.name = GOOD_NAMES[good];
        view.qty = qty;
        view.price = marketPrice(farm, good);
        view.value = qty * view.price;
        items.push_back(view);
    }
    if (items.empty()) {
        return {"INVENTORY EMPTY"};
    }
    vector<string> lines;
    vector<GoodView> ordered = sortGoods(items);
    for (size_t i = 0; i < ordered.size(); i += 1) {
        const GoodView &item = ordered[i];
        ostringstream out;
        out << "GOOD name=" << item.name << " qty=" << item.qty
            << " price=" << item.price << " value=" << item.value;
        lines.push_back(out.str());
    }
    return lines;
}

vector<string> queryMarket(const Farm &farm) {
    vector<string> lines;
    for (int good = 0; good < NUM_GOODS; good += 1) {
        ostringstream out;
        out << "MARKET " << GOOD_NAMES[good] << " price=" << marketPrice(farm, good)
            << " demand=" << demandBasis(farm, good);
        lines.push_back(out.str());
    }
    return lines;
}
