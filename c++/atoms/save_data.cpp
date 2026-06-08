#include "save_data.hpp"
#include <fstream>
#include <sstream>

namespace atoms {

bool saveGame(const SaveData& d, const std::string& pfad) {
    std::ofstream f(pfad);
    if (!f.is_open()) return false;
    f << "money=" << d.persistentMoney << "\n";
    f << "streak=" << d.winStreak << "\n";
    f << "matches=" << d.matchCount << "\n";
    for (auto& u : d.gekaufteUpgrades) f << "upgrade=" << u << "\n";
    return true;
}

bool loadGame(SaveData& d, const std::string& pfad) {
    std::ifstream f(pfad);
    if (!f.is_open()) return false;
    d = SaveData{};
    std::string line;
    while (std::getline(f, line)) {
        if (line.empty()) continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        if (key == "money")   { try { d.persistentMoney = (float)std::stod(val); } catch (...) {} }
        if (key == "streak")  { try { d.winStreak = std::stoi(val); } catch (...) {} }
        if (key == "matches") { try { d.matchCount = std::stoi(val); } catch (...) {} }
        if (key == "upgrade") { d.gekaufteUpgrades.push_back(val); }
    }
    return true;
}

} // namespace atoms
