#include "atoms_data.hpp"

#include <cmath>
#include <map>
#include <algorithm>

namespace atoms {

const sf::Color alkali     {255,100,100};
const sf::Color erdalkali  {255,180, 80};
const sf::Color uebergang  {160,160,255};
const sf::Color postmetall {100,220,180};
const sf::Color metalloid  {180,255,130};
const sf::Color nichtmet   {100,210,255};
const sf::Color halogen    {255,130,200};
const sf::Color edelgas    {200,150,255};
const sf::Color lanthan    {255,220,120};
const sf::Color actinide   {255,180,130};

const std::vector<ElemDaten> elemente = {
    {"H",  "Wasserstoff",   1, 1, 1,  1, nichtmet},
    {"He", "Helium",        2, 1,18,  0, edelgas},
    {"Li", "Lithium",       3, 2, 1,  1, alkali},
    {"Be", "Beryllium",     4, 2, 2,  2, erdalkali},
    {"B",  "Bor",           5, 2,13,  3, metalloid},
    {"C",  "Kohlenstoff",   6, 2,14,  4, nichtmet},
    {"N",  "Stickstoff",    7, 2,15,  5, nichtmet},
    {"O",  "Sauerstoff",    8, 2,16,  6, nichtmet},
    {"F",  "Fluor",         9, 2,17,  7, halogen},
    {"Ne", "Neon",         10, 2,18,  0, edelgas},
    {"Na", "Natrium",      11, 3, 1,  1, alkali},
    {"Mg", "Magnesium",    12, 3, 2,  2, erdalkali},
    {"Al", "Aluminium",    13, 3,13,  3, postmetall},
    {"Si", "Silizium",     14, 3,14,  4, metalloid},
    {"P",  "Phosphor",     15, 3,15,  5, nichtmet},
    {"S",  "Schwefel",     16, 3,16,  6, nichtmet},
    {"Cl", "Chlor",        17, 3,17,  7, halogen},
    {"Ar", "Argon",        18, 3,18,  0, edelgas},
    {"K",  "Kalium",       19, 4, 1,  1, alkali},
    {"Ca", "Calcium",      20, 4, 2,  2, erdalkali},
    {"Sc", "Scandium",     21, 4, 3,  2, uebergang},
    {"Ti", "Titan",        22, 4, 4,  2, uebergang},
    {"V",  "Vanadium",     23, 4, 5,  2, uebergang},
    {"Cr", "Chrom",        24, 4, 6,  1, uebergang},
    {"Mn", "Mangan",       25, 4, 7,  2, uebergang},
    {"Fe", "Eisen",        26, 4, 8,  2, uebergang},
    {"Co", "Kobalt",       27, 4, 9,  2, uebergang},
    {"Ni", "Nickel",       28, 4,10,  2, uebergang},
    {"Cu", "Kupfer",       29, 4,11,  1, uebergang},
    {"Zn", "Zink",         30, 4,12,  2, uebergang},
    {"Ga", "Gallium",      31, 4,13,  3, postmetall},
    {"Ge", "Germanium",    32, 4,14,  4, metalloid},
    {"As", "Arsen",        33, 4,15,  5, metalloid},
    {"Se", "Selen",        34, 4,16,  6, nichtmet},
    {"Br", "Brom",         35, 4,17,  7, halogen},
    {"Kr", "Krypton",      36, 4,18,  0, edelgas},
    {"Rb", "Rubidium",     37, 5, 1,  1, alkali},
    {"Sr", "Strontium",    38, 5, 2,  2, erdalkali},
    {"Y",  "Yttrium",      39, 5, 3,  2, uebergang},
    {"Zr", "Zirconium",    40, 5, 4,  2, uebergang},
    {"Nb", "Niob",         41, 5, 5,  1, uebergang},
    {"Mo", "Molybdaen",    42, 5, 6,  1, uebergang},
    {"Tc", "Technetium",   43, 5, 7,  2, uebergang},
    {"Ru", "Ruthenium",    44, 5, 8,  1, uebergang},
    {"Rh", "Rhodium",      45, 5, 9,  1, uebergang},
    {"Pd", "Palladium",    46, 5,10,  0, uebergang},
    {"Ag", "Silber",       47, 5,11,  1, uebergang},
    {"Cd", "Cadmium",      48, 5,12,  2, uebergang},
    {"In", "Indium",       49, 5,13,  3, postmetall},
    {"Sn", "Zinn",         50, 5,14,  4, postmetall},
    {"Sb", "Antimon",      51, 5,15,  5, metalloid},
    {"Te", "Tellur",       52, 5,16,  6, metalloid},
    {"I",  "Iod",          53, 5,17,  7, halogen},
    {"Xe", "Xenon",        54, 5,18,  0, edelgas},
    {"Cs", "Caesium",      55, 6, 1,  1, alkali},
    {"Ba", "Barium",       56, 6, 2,  2, erdalkali},
    {"La", "Lanthan",      57, 6, 3,  2, lanthan},
    {"Ce", "Cer",          58, 9, 4,  2, lanthan},
    {"Pr", "Praseodym",    59, 9, 5,  3, lanthan},
    {"Nd", "Neodym",       60, 9, 6,  4, lanthan},
    {"Pm", "Promethium",   61, 9, 7,  5, lanthan},
    {"Sm", "Samarium",     62, 9, 8,  6, lanthan},
    {"Eu", "Europium",     63, 9, 9,  2, lanthan},
    {"Gd", "Gadolinium",   64, 9,10,  2, lanthan},
    {"Tb", "Terbium",      65, 9,11,  3, lanthan},
    {"Dy", "Dysprosium",   66, 9,12,  4, lanthan},
    {"Ho", "Holmium",      67, 9,13,  3, lanthan},
    {"Er", "Erbium",       68, 9,14,  3, lanthan},
    {"Tm", "Thulium",      69, 9,15,  3, lanthan},
    {"Yb", "Ytterbium",    70, 9,16,  2, lanthan},
    {"Lu", "Lutetium",     71, 9,17,  3, lanthan},
    {"Hf", "Hafnium",      72, 6, 4,  2, uebergang},
    {"Ta", "Tantal",       73, 6, 5,  2, uebergang},
    {"W",  "Wolfram",      74, 6, 6,  2, uebergang},
    {"Re", "Rhenium",      75, 6, 7,  2, uebergang},
    {"Os", "Osmium",       76, 6, 8,  2, uebergang},
    {"Ir", "Iridium",      77, 6, 9,  2, uebergang},
    {"Pt", "Platin",       78, 6,10,  1, uebergang},
    {"Au", "Gold",         79, 6,11,  1, uebergang},
    {"Hg", "Quecksilber",  80, 6,12,  2, uebergang},
    {"Tl", "Thallium",     81, 6,13,  3, postmetall},
    {"Pb", "Blei",         82, 6,14,  4, postmetall},
    {"Bi", "Bismut",       83, 6,15,  5, postmetall},
    {"Po", "Polonium",     84, 6,16,  6, metalloid},
    {"At", "Astat",        85, 6,17,  7, halogen},
    {"Rn", "Radon",        86, 6,18,  0, edelgas},
    {"Fr", "Francium",     87, 7, 1,  1, alkali},
    {"Ra", "Radium",       88, 7, 2,  2, erdalkali},
    {"Ac", "Actinium",     89, 7, 3,  2, actinide},
    {"Th", "Thorium",      90,10, 4,  2, actinide},
    {"Pa", "Protactinium", 91,10, 5,  2, actinide},
    {"U",  "Uran",         92,10, 6,  2, actinide},
    {"Np", "Neptunium",    93,10, 7,  2, actinide},
    {"Pu", "Plutonium",    94,10, 8,  2, actinide},
    {"Am", "Americium",    95,10, 9,  2, actinide},
    {"Cm", "Curium",       96,10,10,  2, actinide},
    {"Bk", "Berkelium",    97,10,11,  2, actinide},
    {"Cf", "Californium",  98,10,12,  2, actinide},
    {"Es", "Einsteinium",  99,10,13,  2, actinide},
    {"Fm", "Fermium",     100,10,14,  2, actinide},
    {"Md", "Mendelevium", 101,10,15,  2, actinide},
    {"No", "Nobelium",    102,10,16,  2, actinide},
    {"Lr", "Lawrencium",  103,10,17,  3, actinide},
    {"Rf", "Rutherfordium",104, 7, 4, 2, uebergang},
    {"Db", "Dubnium",     105, 7, 5,  2, uebergang},
    {"Sg", "Seaborgium",  106, 7, 6,  2, uebergang},
    {"Bh", "Bohrium",     107, 7, 7,  2, uebergang},
    {"Hs", "Hassium",     108, 7, 8,  2, uebergang},
    {"Mt", "Meitnerium",  109, 7, 9,  2, uebergang},
    {"Ds", "Darmstadtium",110, 7,10,  2, uebergang},
    {"Rg", "Roentgenium", 111, 7,11,  2, uebergang},
    {"Cn", "Copernicium", 112, 7,12,  2, uebergang},
    {"Nh", "Nihonium",    113, 7,13,  3, postmetall},
    {"Fl", "Flerovium",   114, 7,14,  4, postmetall},
    {"Mc", "Moscovium",   115, 7,15,  5, postmetall},
    {"Lv", "Livermorium", 116, 7,16,  6, postmetall},
    {"Ts", "Tenness",     117, 7,17,  7, halogen},
    {"Og", "Oganesson",   118, 7,18,  0, edelgas},
};

const std::vector<float> elemWert = {
    5.21f, 10.44f, 11.62f, 13.78f, 8.68f, 3.8f, 5.62f, 5.71f, 8.18f, 10.73f,
    4.18f, 3.8f, 5.69f, 5.81f, 5.48f, 5.21f, 4.45f, 7.4f, 5.21f, 3.8f,
    10.0f, 9.71f, 13.03f, 9.56f, 8.02f, 4.91f, 10.71f, 9.93f, 9.14f, 8.06f,
    12.52f, 13.93f, 7.72f, 10.33f, 8.16f, 12.77f, 9.79f, 9.27f, 10.68f, 10.84f,
    10.96f, 10.91f, 18.23f, 16.39f, 18.59f, 17.58f, 13.32f, 8.24f, 12.25f, 10.2f,
    9.11f, 11.34f, 10.79f, 14.53f, 11.34f, 6.2f, 8.95f, 10.68f, 11.8f, 11.25f,
    19.66f, 9.93f, 10.68f, 10.58f, 13.53f, 12.82f, 11.25f, 10.53f, 14.95f, 10.12f,
    13.51f, 13.83f, 12.16f, 10.8f, 15.26f, 16.25f, 17.63f, 17.1f, 17.73f, 6.78f,
    10.03f, 8.11f, 9.19f, 11.1f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    10.65f, 12.73f, 11.78f, 20.0f, 15.68f, 1.0f, 12.21f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

std::vector<Elektron> machEleks(int elemIdx, float bahnR) {
    std::vector<Elektron> res;
    int anz = elemente[elemIdx].valenz;
    if (anz == 0) return res;
    const float PI = 3.14159265f;
    float step = (anz > 1) ? (2.f * PI / anz) : 0.f;
    for (int j = 0; j < anz; ++j) {
        Elektron e;
        e.winkel = j * step;
        e.geschw = 1.6f;
        e.bahnR = bahnR;
        res.push_back(e);
    }
    return res;
}

std::string formelAusSlots(const std::vector<int>& idxs) {
    std::map<std::string,int> zae;
    for (int idx : idxs) if(idx >= 0) zae[elemente[idx].sym]++;
    std::string f;
    for (auto& p : zae) f += p.first + (p.second > 1 ? std::to_string(p.second) : "");
    return f;
}

std::string formelAusGruppe(const std::vector<int>& idxs) {
    std::map<std::string,int> z;
    for (int i : idxs) if (i >= 0) z[elemente[i].sym]++;
    std::string f;
    for (auto& p : z) f += p.first + (p.second > 1 ? std::to_string(p.second) : "");
    return f;
}

std::vector<std::vector<int>> extrahiereGruppen(const std::vector<int>& tischElems, const std::vector<bool>* trennungen) {
    std::vector<std::vector<int>> gruppen;
    std::vector<int> aktuell;
    int n = (int)tischElems.size();
    for (int i = 0; i < n; ++i) {
        aktuell.push_back(tischElems[i]);
        bool split = (trennungen && i < (int)trennungen->size() && (*trennungen)[i]) || i == n - 1;
        if (split) {
            if (!aktuell.empty()) gruppen.push_back(aktuell);
            aktuell.clear();
        }
    }
    return gruppen;
}

float getWert(int elemIdx) {
    if (elemIdx < 0 || elemIdx >= (int)elemWert.size()) return 0.f;
    return elemWert[elemIdx];
}

float gruppeWert(const std::vector<int>& idxs) {
    float v = 0.f;
    int anzMitWert = 0;
    for (int i : idxs) {
        float w = getWert(i);
        if (w > 0.f) { v += w; anzMitWert++; }
    }
    if (anzMitWert == 0) return 0.f;
    float bonus = std::sqrt((float)anzMitWert);
    return v * bonus;
}

ReaktionsTyp klassifiziereReaktion(const std::vector<int>& gruppe) {
    if (gruppe.empty()) return ReaktionsTyp::KEINER;
    auto hatElem = [&](const std::string& sym) -> bool {
        for (int i : gruppe) if (i >= 0 && elemente[i].sym == sym) return true;
        return false;
    };
    for (int i : gruppe) if (i >= 0 && elemente[i].farbe == actinide) return ReaktionsTyp::STRAHLEND;
    if (hatElem("Po") || hatElem("Ra") || hatElem("Rn") || hatElem("At")) return ReaktionsTyp::STRAHLEND;
    {
        bool alleEdel = true;
        for (int i : gruppe) if (i >= 0 && elemente[i].farbe != edelgas &&
            elemente[i].sym != "Au" && elemente[i].sym != "Pt" && elemente[i].sym != "Ag")
        { alleEdel = false; break; }
        if (alleEdel) return ReaktionsTyp::EDEL;
    }
    for (int i : gruppe) if (i >= 0) {
        const std::string& s = elemente[i].sym;
        if (s == "As" || s == "Hg" || s == "Pb" || s == "Cd" || s == "Tl" || s == "Sb" || s == "Bi" ||
            s == "Tc" || s == "Be" || s == "Os") return ReaktionsTyp::TOXISCH;
    }
    {
        bool hatLeiter = false, hatHalogen = false;
        for (int i : gruppe) if (i >= 0) {
            const std::string& s = elemente[i].sym;
            if (s == "Cu" || s == "Ag" || s == "Fe" || s == "Al" || s == "Zn" || s == "Ni" || s == "Co")
                hatLeiter = true;
            if (elemente[i].farbe == halogen) hatHalogen = true;
        }
        if (hatLeiter && hatHalogen) return ReaktionsTyp::ELEKTRISCH;
        if (hatLeiter && gruppe.size() >= 2) return ReaktionsTyp::ELEKTRISCH;
    }
    {
        bool hatH = hatElem("H"), hatNa = hatElem("Na") || hatElem("K") || hatElem("Li");
        bool hatHalogen = false, hatO = hatElem("O") || hatElem("S");
        for (int i : gruppe) if (i >= 0 && elemente[i].farbe == halogen) hatHalogen = true;
        if (hatH && hatHalogen) return ReaktionsTyp::AETZEND;
        if (hatNa && hatO) return ReaktionsTyp::AETZEND;
    }
    {
        bool hatAlkali = false, hatOxidant = false;
        for (int i : gruppe) if (i >= 0) {
            if (elemente[i].farbe == alkali) hatAlkali = true;
            if (elemente[i].sym == "O" || elemente[i].sym == "F" ||
                elemente[i].sym == "N" || elemente[i].farbe == halogen) hatOxidant = true;
        }
        if (hatAlkali && hatOxidant) return ReaktionsTyp::EXPLOSIV;
        if (hatElem("N") && hatElem("O")) return ReaktionsTyp::EXPLOSIV;
        if (hatElem("H") && hatElem("O") && gruppe.size() >= 2) return ReaktionsTyp::EXPLOSIV;
    }
    {
        bool hatFe = hatElem("Fe") || hatElem("Ni") || hatElem("Co");
        bool hatMn = hatElem("Mn") || hatElem("Cr");
        if (hatFe || hatMn) return ReaktionsTyp::MAGNETISCH;
    }
    for (int i : gruppe) if (i >= 0) {
        const std::string& s = elemente[i].sym;
        if (s == "Pt" || s == "Pd" || s == "Rh" || s == "Mn" || s == "V") return ReaktionsTyp::KATALYTISCH;
    }
    return ReaktionsTyp::KEINER;
}

std::string reaktionsName(ReaktionsTyp t) {
    switch (t) {
        case ReaktionsTyp::EXPLOSIV:    return "EXPLOSIV";
        case ReaktionsTyp::ELEKTRISCH:  return "ELEKTRISCH";
        case ReaktionsTyp::TOXISCH:     return "TOXISCH";
        case ReaktionsTyp::AETZEND:     return "AETZEND";
        case ReaktionsTyp::EDEL:        return "EDEL";
        case ReaktionsTyp::STRAHLEND:   return "STRAHLEND";
        case ReaktionsTyp::MAGNETISCH:  return "MAGNETISCH";
        case ReaktionsTyp::KATALYTISCH: return "KATALYTISCH";
        default:                        return "";
    }
}

sf::Color reaktionsFarbe(ReaktionsTyp t) {
    switch (t) {
        case ReaktionsTyp::EXPLOSIV:    return sf::Color{255,120,20};
        case ReaktionsTyp::ELEKTRISCH:  return sf::Color{80,180,255};
        case ReaktionsTyp::TOXISCH:     return sf::Color{100,220,60};
        case ReaktionsTyp::AETZEND:     return sf::Color{220,200,0};
        case ReaktionsTyp::EDEL:        return sf::Color{255,215,0};
        case ReaktionsTyp::STRAHLEND:   return sf::Color{180,255,80};
        case ReaktionsTyp::MAGNETISCH:  return sf::Color{180,100,255};
        case ReaktionsTyp::KATALYTISCH: return sf::Color{255,160,80};
        default:                        return sf::Color{180,180,180};
    }
}

Rarity kartenRarity(int elemIdx) {
    if (elemIdx < 0) return Rarity::SELTEN;
    float w = (elemIdx < (int)elemWert.size()) ? elemWert[elemIdx] : 1.f;
    if (w >= 16.f) return Rarity::EPISCH;
    if (w >= 10.f) return Rarity::SELTEN;
    return Rarity::NORMAL;
}

sf::Color rarityFarbe(Rarity r) {
    switch (r) {
        case Rarity::EPISCH:  return sf::Color{180,80,255};
        case Rarity::SELTEN:  return sf::Color{0,180,255};
        default:              return sf::Color{160,160,160};
    }
}

std::string rarityName(Rarity r) {
    switch (r) {
        case Rarity::EPISCH: return "EPISCH";
        case Rarity::SELTEN: return "SELTEN";
        default:             return "NORMAL";
    }
}

std::string elemReaktionHint(int elemIdx) {
    if (elemIdx < 0) return "";
    const auto& el = elemente[elemIdx];
    std::string h;
    if (el.farbe == alkali || el.farbe == halogen) h = "gut fuer: EXPLOSIV, AETZEND";
    else if (el.sym == "Cu" || el.sym == "Fe" || el.sym == "Ni" || el.sym == "Co" || el.sym == "Ag")
        h = "gut fuer: ELEKTRISCH, MAGNETISCH";
    else if (el.sym == "As" || el.sym == "Hg" || el.sym == "Pb" || el.sym == "Cd")
        h = "gut fuer: TOXISCH";
    else if (el.farbe == edelgas || el.sym == "Au" || el.sym == "Pt")
        h = "gut fuer: EDEL";
    else if (el.sym == "Pt" || el.sym == "Pd" || el.sym == "Rh" || el.sym == "Mn" || el.sym == "V")
        h = "gut fuer: KATALYTISCH";
    else if (el.farbe == actinide || el.sym == "Po" || el.sym == "Ra")
        h = "gut fuer: STRAHLEND";
    else if (el.valenz == 0)
        h = "Edelgas -> Schild";
    else
        h = "Valenz " + std::to_string(el.valenz) + " -> vielseitig";
    return h;
}

} // namespace atoms
