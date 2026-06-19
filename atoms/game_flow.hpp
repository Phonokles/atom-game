#ifndef GAME_FLOW_HPP
#define GAME_FLOW_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "game_entities.hpp"
#include "game_logic.hpp"
#include "ui_components.hpp"
#include "atoms_data.hpp"

namespace atoms {

// ──────────────────────────────────────────────────────────────
//  Shop & Progression Management
// ──────────────────────────────────────────────────────────────

class SpielShop {
public:
    SpielShop(float szeneGeld);
    
    void update(float dt);
    void draw(sf::RenderWindow& win);
    
    void mausMove(float x, float y);
    void mausKlick(float x, float y);
    
    bool istFertig() const { return fertig; }
    const std::vector<Upgrade>& getWaehllbareUpgrades() const { return waehlbareUpgrades; }
    
private:
    sf::Font fnt;
    float geld;
    std::vector<Upgrade> waehlbareUpgrades;
    int hoverIdx = -1;
    bool fertig = false;
};

// ──────────────────────────────────────────────────────────────
//  Main Game Flow & State Machine
// ──────────────────────────────────────────────────────────────

class SpielManager {
public:
    SpielManager();
    ~SpielManager();
    
    void update(float dt);
    void draw(sf::RenderWindow& win);
    
    void handleMouseMove(float x, float y);
    void handleLeftClick(float x, float y);
    void handleRightClick(float x, float y);
    void handleKeyPress(int keyCode);
    void handleQuit();
    
    bool sollSchliessen() const { return sollSchliessen_; }
    bool istGameOver() const;
    
private:
    enum class Szene {
        START,          // Start screen
        LEVEL_AUSWAHL,  // Level selection
        PLAYING,        // Active game
        SHOP,           // Upgrade shop
        GAME_OVER,      // End screen
        QUIT
    };
    
    Szene aktueleSzene = Szene::START;
    
    std::unique_ptr<StartBildschirm> startScreen;
    std::unique_ptr<LevelAuswahl> levelSelect;
    std::unique_ptr<KartenHandScene> gameScene;
    std::unique_ptr<SpielShop> shop;
    
    sf::Font fnt;
    int ausgewaehltesLevel = -1;
    float rundenGeld = 0.f;
    
    bool sollSchliessen_ = false;
    float szenenUebergangTime = 0.f;
    
    void szeneWechselZu(Szene neueSzene);
    void drawLoadingScreen(sf::RenderWindow& win);
};

} // namespace atoms

#endif
