#include "Tracker.hpp"
#include "httplib.h"

#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
using namespace std;

// Escape special characters for valid JSON output
string escapeJson(const string& input) {
    ostringstream ss;
    for (char c : input) {
        switch (c) {
            case '"':  ss << "\\\""; break;
            case '\\': ss << "\\\\"; break;
            case '\n': ss << "\\n";  break;
            case '\r': ss << "\\r";  break;
            case '\t': ss << "\\t";  break;
            default:   ss << c;      break;
        }
    }
    return ss.str();
}

string itemToJson(const Item& item) {
    ostringstream ss;
    ss << "{"
       << "\"id\":" << item.id << ","
       << "\"type\":\"" << itemTypeToString(item.type) << "\","
       << "\"title\":\"" << escapeJson(item.title) << "\","
       << "\"category\":\"" << escapeJson(item.category) << "\","
       << "\"amount\":" << fixed << setprecision(2) << item.amount << ","
       << "\"isCompleted\":" << (item.isCompleted ? "true" : "false") << ","
       << "\"date\":\"" << escapeJson(item.date) << "\""
       << "}";
    return ss.str();
}

int main() {
    Tracker tracker("tracker_data.csv");
    mutex trackerMutex;
    httplib::Server svr;

    // Serve static frontend files from ./web
    svr.set_mount_point("/", "./web");

    // GET all items
    svr.Get("/api/items", [&](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(trackerMutex);
        const auto& items = tracker.getAllItems();
        ostringstream ss;
        ss << "[";
        for (size_t i = 0; i < items.size(); ++i) {
            ss << itemToJson(items[i]);
            if (i + 1 < items.size()) ss << ",";
        }
        ss << "]";
        res.set_content(ss.str(), "application/json");
    });

    // POST new item (form-urlencoded params: type, title, category, amount, date)
    svr.Post("/api/items", [&](const httplib::Request& req, httplib::Response& res) {
        if (!req.has_param("title") || !req.has_param("type")) {
            res.status = 400;
            res.set_content("{\"error\":\"Missing required fields\"}", "application/json");
            return;
        }

        string typeStr = req.get_param_value("type");
        string title = req.get_param_value("title");
        string category = req.has_param("category") ? req.get_param_value("category") : "General";
        string date = req.has_param("date") ? req.get_param_value("date") : "";
        double amount = 0.0;

        if (req.has_param("amount") && !req.get_param_value("amount").empty()) {
            try {
                amount = stod(req.get_param_value("amount"));
            } catch (...) {
                res.status = 400;
                res.set_content("{\"error\":\"Invalid amount\"}", "application/json");
                return;
            }
        }

        ItemType type = (typeStr == "EXPENSE") ? ItemType::EXPENSE : ItemType::TASK;
        {
            lock_guard<mutex> lock(trackerMutex);
            tracker.addItem(type, title, category, amount, date);
        }
        res.status = 201;
        res.set_content("{\"status\":\"created\"}", "application/json");
    });

    // PUT mark item complete
    svr.Put(R"(/api/items/(\d+)/complete)", [&](const httplib::Request& req, httplib::Response& res) {
        int id = stoi(req.matches[1]);
        bool ok = false;
        {
            lock_guard<mutex> lock(trackerMutex);
            ok = tracker.markComplete(id);
        }
        if (ok) {
            res.set_content("{\"status\":\"completed\"}", "application/json");
        } else {
            res.status = 404;
            res.set_content("{\"error\":\"Item not found\"}", "application/json");
        }
    });

    // DELETE item
    svr.Delete(R"(/api/items/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int id = stoi(req.matches[1]);
        bool ok = false;
        {
            lock_guard<mutex> lock(trackerMutex);
            ok = tracker.deleteItem(id);
        }
        if (ok) {
            res.set_content("{\"status\":\"deleted\"}", "application/json");
        } else {
            res.status = 404;
            res.set_content("{\"error\":\"Item not found\"}", "application/json");
        }
    });

    // GET expense summary by category
    svr.Get("/api/summary", [&](const httplib::Request&, httplib::Response& res) {
        lock_guard<mutex> lock(trackerMutex);
        auto totals = tracker.getCategoryTotals();
        double grandTotal = 0.0;
        ostringstream catStream;
        catStream << "{";
        size_t i = 0;
        for (const auto& [cat, sum] : totals) {
            grandTotal += sum;
            catStream << "\"" << escapeJson(cat) << "\":" << fixed << setprecision(2) << sum;
            if (++i < totals.size()) catStream << ",";
        }
        catStream << "}";

        ostringstream out;
        out << "{\"total\":" << fixed << setprecision(2) << grandTotal
            << ",\"categories\":" << catStream.str() << "}";
        res.set_content(out.str(), "application/json");
    });

    cout << "UI Server running at http://localhost:8080\n";
    svr.listen("127.0.0.1", 8080);
    return 0;
}