#pragma once

#include <vector>
#include <string>
#include <atomic>
#include <thread>
#include "atoms_data.hpp"

namespace atoms {

// ──────────────────────────────────────────────────────────────
//  Kartendatenstrukturen
// ──────────────────────────────────────────────────────────────

struct HandKarte {
    int elemIdx = -1;
    std::vector<Elektron> eleks;
    bool gehover = false;
    bool bereitsGeschadet = false;
    
    bool isElektron()    const { return elemIdx == -1; }
    bool isSaeure()      const { return elemIdx == -2; }
    bool isKatalysator() const { return elemIdx == -3; }
    bool isSchild()      const { return elemIdx == -4; }
    bool isSpezial()     const { return elemIdx < 0; }
};

struct TischKarte {
    int  elemIdx = -1;
    std::vector<Elektron> eleks;
    bool gehover = false;
    bool trennung = false;
    float verdient = 0.f;
    bool bereitsGeschadet = false;
    
    bool isElektron()    const { return elemIdx == -1; }
    bool isSaeure()      const { return elemIdx == -2; }
    bool isKatalysator() const { return elemIdx == -3; }
    bool isSchild()      const { return elemIdx == -4; }
    bool isSpezial()     const { return elemIdx < 0; }
};

// ──────────────────────────────────────────────────────────────
//  Spiellogik-Datenstrukturen
// ──────────────────────────────────────────────────────────────

struct BotZug {
    std::vector<int> dieseRundeSlots;
    std::string formel;
    std::atomic<bool> laeuft{false};
    std::atomic<bool> fertig{false};
    std::atomic<bool> ergebnis{false};
    std::thread t;
    
    BotZug() = default;
    BotZug(const BotZug&) = delete;
    BotZug& operator=(const BotZug&) = delete;
    ~BotZug(){ if(t.joinable()) t.join(); }
};

struct RundenZug {
    std::vector<int> slots;
    int punkte = 0;
    std::string notiz;
};

// Status-Effekt für Battle System
struct ReaktionStatus {
    ReaktionsTyp typ = ReaktionsTyp::KEINER;
    float rest = 0.f;
    float staerke = 0.f;
};

// Für die Reaktionsgeschichte anzeigen
struct ReaktionsHistorie {
    ReaktionsTyp typ = ReaktionsTyp::KEINER;
    int runde = 0;
};

// ──────────────────────────────────────────────────────────────
//  Upgrade & Achievement System
// ──────────────────────────────────────────────────────────────

struct Upgrade {
    std::string id;
    std::string name;
    std::string desc;
    int kosten = 0;
    bool gekauft = false;
};

struct Achievement {
    std::string id;
    std::string name;
    std::string desc;
    bool erreicht = false;
};

} // namespace atoms
