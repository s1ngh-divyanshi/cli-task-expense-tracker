#pragma once
#include "Item.hpp"
#include <vector>
#include <string>
#include <map>
using namespace std;

class Tracker {
private:
    vector<Item> items;
    string filename;
    int nextId;

    void load();
    void save();

public:
    explicit Tracker(const std::string& storageFile);

    void addItem(ItemType type, const std::string& title, const std::string& category, double amount, const std::string& date);
    void listItems(bool filterByType = false, ItemType type = ItemType::TASK) const;
    bool markComplete(int id);
    bool deleteItem(int id);
    void displayExpenseSummary() const;
    const vector<Item>& getAllItems() const;
    map<string, double> getCategoryTotals() const;
};