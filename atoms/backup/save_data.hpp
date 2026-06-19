#pragma once

#include <string>
#include <vector>

namespace atoms {

struct SaveData {
    float persistentMoney = 0.f;
    int winStreak = 0;
    int matchCount = 0;
    std::vector<std::string> gekaufteUpgrades;
};

bool saveGame(const SaveData& d, const std::string& pfad="atoms_save.txt");
bool loadGame(SaveData& d, const std::string& pfad="atoms_save.txt");

} // namespace atoms
