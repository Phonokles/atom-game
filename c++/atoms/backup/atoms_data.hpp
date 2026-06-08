#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <map>

namespace atoms {

struct ElemDaten {
    std::string sym;
    std::string name;
    int ordnungszal;
    int periode;
    int grupe;
    int valenz;
    sf::Color farbe;
};

struct Elektron {
    float winkel;
    float geschw;
    float bahnR;
};

enum class ReaktionsTyp {
    KEINER,
    EXPLOSIV,
    ELEKTRISCH,
    TOXISCH,
    AETZEND,
    EDEL,
    STRAHLEND,
    MAGNETISCH,
    KATALYTISCH,
};

struct StatusEffekt {
    ReaktionsTyp typ = ReaktionsTyp::KEINER;
    float rest = 0.f;
    float staerke = 0.f;
};

enum class Rarity { NORMAL, SELTEN, EPISCH };

extern const sf::Color alkali;
extern const sf::Color erdalkali;
extern const sf::Color uebergang;
extern const sf::Color postmetall;
extern const sf::Color metalloid;
extern const sf::Color nichtmet;
extern const sf::Color halogen;
extern const sf::Color edelgas;
extern const sf::Color lanthan;
extern const sf::Color actinide;

extern const std::vector<ElemDaten> elemente;
extern const std::vector<float> elemWert;

std::vector<Elektron> machEleks(int elemIdx, float bahnR);
std::string formelAusSlots(const std::vector<int>& idxs);
std::string formelAusGruppe(const std::vector<int>& idxs);
std::vector<std::vector<int>> extrahiereGruppen(const std::vector<int>& tischElems, const std::vector<bool>* trennungen = nullptr);
float getWert(int elemIdx);
float gruppeWert(const std::vector<int>& idxs);
ReaktionsTyp klassifiziereReaktion(const std::vector<int>& gruppe);
std::string reaktionsName(ReaktionsTyp t);
sf::Color reaktionsFarbe(ReaktionsTyp t);
Rarity kartenRarity(int elemIdx);
sf::Color rarityFarbe(Rarity r);
std::string rarityName(Rarity r);
std::string elemReaktionHint(int elemIdx);

} // namespace atoms
