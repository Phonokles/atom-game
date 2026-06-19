#ifndef GAME_LOGIC_HPP
#define GAME_LOGIC_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <set>
#include "game_entities.hpp"
#include "atoms_data.hpp"

namespace atoms {

// ──────────────────────────────────────────────────────────────
//  Schaden-Berechnung Helper
// ──────────────────────────────────────────────────────────────

struct SchadenErgebnis {
    float schaden = 0.f;
    bool amSpieler = false;
    std::string schildMsg;
};

// ──────────────────────────────────────────────────────────────
//  Rendering Helper Functions
// ──────────────────────────────────────────────────────────────

void zeichneRundeRect(sf::RenderWindow& win, sf::Vector2f pos, 
                      sf::Vector2f sz, sf::Color fill, sf::Color outl, 
                      float thick, const sf::Font& fnt, 
                      const std::string& txt_str);

void zeichneSpezialKarte(sf::RenderWindow& win, const TischKarte& tk, 
                         sf::Vector2f pos, const sf::Font& fnt);

void zeichneKarteRund(sf::RenderWindow& win, const HandKarte& hk, 
                      sf::Vector2f kreisPos, float radius, 
                      const sf::Font& fnt, bool emphasize = false);

// ──────────────────────────────────────────────────────────────
//  KartenHandScene - Hauptspiel-Szene
// ──────────────────────────────────────────────────────────────

class KartenHandScene {
public:
    KartenHandScene();
    ~KartenHandScene();
    
    void handleQuit();
    void handleLeftClick(float x, float y);
    void handleRightClick(float x, float y);
    void handleMouseMove(float x, float y);
    void handleKeyPress(int keyCode);
    void update(float dt);
    void draw(sf::RenderWindow& win);
    
    // Spiel-Status Getter
    bool istGameOver() const;
    bool istGewonnen() const;
    int getLevelNummer() const;
    
    // Spiel-Initialisierung
    void initMitLevel(int lvlNr);
    void resetSzene();

private:
    // ── Haupt-Spiel-Variablen ──
    std::vector<HandKarte> hand;
    std::vector<TischKarte> tisch;
    std::vector<TischKarte> tischVorher;
    std::vector<int> dieseRunde;
    
    std::vector<int> botHand;
    std::vector<int> botTisch;
    std::vector<bool> botTrennungen;
    std::vector<int> botDieseRunde;
    
    sf::Font fnt;
    int runde = 1;
    float rundenGeld = 0.f;
    
    // ── Battle-System ──
    float spielerHP, botHP;
    float spielerMultiplier, letzterMult;
    float katalysatorMult;
    
    bool spielerSchild, botSchild;
    float spielerSchildStaerke, botSchildStaerke;
    
    ReaktionStatus spielerStatus, botStatus;
    float botKatalysator;
    
    std::set<std::string> spielerLetzteElems, botLetzteElems;
    std::vector<ReaktionsHistorie> reaktionsHistory;
    
    // ── Zustand der aktuellen Runde ──
    bool pruefLaeuft, pruefFertig, pruefErgebnis;
    std::vector<int> pruefFalscheIndizes;
    bool botTischSichtbar;
    bool aufloesungLaeuft;
    
    std::unique_ptr<BotZug> botZug;
    float botZugTimer;
    
    float spielerGewahlPos_X, spielerGewahlPos_Y;
    int spielerGewahlIdx;
    
    int gehovIdx = -1;
    
    // ── Animationen ~~
    struct VerbindungsFlash { int idx; sf::Color farbe; float alpha, maxAlpha; };
    struct BoostFlash { int idx; std::string txt; sf::Color col; float scale; };
    
    std::vector<VerbindungsFlash> verbindungsFlashes;
    std::vector<BoostFlash> boostFlashes;
    
    // ── Nachrichten & UI ──
    std::string sabotageMsg, reaktionMsg;
    float sabotageTimer, reaktionTimer;
    
    float gesamtGewoelbeZeit = 0.f;
    int botGesamtPunkte = 0;
    bool botZugFertig = false;
    
    // ── Upgrade System ~~
    std::vector<Upgrade> upgrades;
    bool upgradeExplosivBoost = false;
    bool upgradeGiftDot = false;
    bool upgradeMagnet2 = false;
    bool upgradeKatalysatorX3 = false;
    bool upgradeKettenbonus = false;
    bool upgradeDauerSchild = false;
    
    // ── Achievements ──
    std::vector<Achievement> achievements;
    
    // ── Level-Management ~~
    int levelNummer = 0;
    bool gewonnen = false;
    bool verloren = false;
    
    // ── Hilfsmethoden ──
    void verarbeiteElektronen();
    float berechneSpPunkte();
    float berechneBotPunkte();
    
    SchadenErgebnis berechneSchadenNachSchild(
        float diff, ReaktionsTyp spielerTyp, ReaktionsTyp botTyp2,
        float sMult, float bMult, 
        std::string& sMsg, std::string& bMsg);
    
    void wendeReaktionsEffekte(
        float& schaden, ReaktionsTyp typ, bool amSpieler,
        std::string& sMsg, std::string& bMsg);
    
    void wendeDoT(std::string& sMsg, std::string& bMsg);
    void erstelleVerbFlashes(ReaktionsTyp typ);
    void erstelleBoostFlashes(ReaktionsTyp typ);
    std::pair<ReaktionsTyp, ReaktionsTyp> bestimmeReaktionsTypen(bool sOk, bool bOk);
    void loeseRundeAuf();
    
    void drawHand(sf::RenderWindow& win);
    void drawTisch(sf::RenderWindow& win);
    void drawBotSide(sf::RenderWindow& win);
    void drawUI(sf::RenderWindow& win);
    void drawDebug(sf::RenderWindow& win);
};

} // namespace atoms

#endif
