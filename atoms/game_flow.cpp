#include "game_flow.hpp"
#include <iostream>

namespace atoms {

// ──────────────────────────────────────────────────────────────
//  SpielShop Implementation Stubs
// ──────────────────────────────────────────────────────────────

SpielShop::SpielShop(float szeneGeld) : geld(szeneGeld) {
    if (!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
        std::cerr << "shop font fehler\n";
}

void SpielShop::update(float dt) {
    // TODO: Implement shop timer and animations
}

void SpielShop::draw(sf::RenderWindow& win) {
    sf::Text title{fnt, "Upgrade Shop", 40};
    title.setFillColor(sf::Color::White);
    title.setPosition({700.f - 100.f, 100.f});
    win.draw(title);
    
    sf::Text geldText{fnt, "Gold: " + std::to_string((int)geld) + "$", 20};
    geldText.setFillColor(sf::Color::Yellow);
    geldText.setPosition({50.f, 50.f});
    win.draw(geldText);
    
    sf::Text continueText{fnt, "Click to continue...", 16};
    continueText.setFillColor(sf::Color{180, 180, 180});
    continueText.setPosition({700.f - 80.f, 700.f - 50.f});
    win.draw(continueText);
}

void SpielShop::mausMove(float x, float y) {}
void SpielShop::mausKlick(float x, float y) { fertig = true; }

// ──────────────────────────────────────────────────────────────
//  SpielManager Implementation Stubs
// ──────────────────────────────────────────────────────────────

SpielManager::SpielManager() {
    if (!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
        std::cerr << "manager font fehler\n";
    
    startScreen = std::make_unique<StartBildschirm>(1400, 800);
    levelSelect = std::make_unique<LevelAuswahl>(1400, 800);
}

SpielManager::~SpielManager() = default;

void SpielManager::update(float dt) {
    switch (aktueleSzene) {
        case Szene::START:
            if (startScreen && startScreen->gewahlOpt >= 0) {
                szeneWechselZu(Szene::LEVEL_AUSWAHL);
            }
            break;
            
        case Szene::LEVEL_AUSWAHL:
            if (levelSelect && levelSelect->gewahlLvl > 0) {
                ausgewaehltesLevel = levelSelect->gewahlLvl;
                gameScene = std::make_unique<KartenHandScene>();
                gameScene->initMitLevel(ausgewaehltesLevel);
                szeneWechselZu(Szene::PLAYING);
            }
            break;
            
        case Szene::PLAYING:
            if (gameScene) {
                gameScene->update(dt);
                if (gameScene->istGameOver()) {
                    rundenGeld = 0.f;  // TODO: Get actual money from game scene
                    szeneWechselZu(Szene::SHOP);
                }
            }
            break;
            
        case Szene::SHOP:
            if (shop && shop->istFertig()) {
                szeneWechselZu(Szene::LEVEL_AUSWAHL);
                shop.reset();
                gameScene.reset();
            }
            break;
            
        default:
            break;
    }
    
    szenenUebergangTime -= dt;
}

void SpielManager::draw(sf::RenderWindow& win) {
    switch (aktueleSzene) {
        case Szene::START:
            if (startScreen) startScreen->draw(win);
            break;
            
        case Szene::LEVEL_AUSWAHL:
            if (levelSelect) levelSelect->draw(win);
            break;
            
        case Szene::PLAYING:
            if (gameScene) gameScene->draw(win);
            break;
            
        case Szene::SHOP:
            if (shop) shop->draw(win);
            break;
            
        default:
            break;
    }
    
    if (szenenUebergangTime > 0.f) {
        drawLoadingScreen(win);
    }
}

void SpielManager::handleMouseMove(float x, float y) {
    switch (aktueleSzene) {
        case Szene::START:
            if (startScreen) startScreen->mausMove(x, y);
            break;
        case Szene::LEVEL_AUSWAHL:
            if (levelSelect) levelSelect->mausMove(x, y);
            break;
        case Szene::PLAYING:
            if (gameScene) gameScene->handleMouseMove(x, y);
            break;
        default:
            break;
    }
}

void SpielManager::handleLeftClick(float x, float y) {
    switch (aktueleSzene) {
        case Szene::START:
            if (startScreen) startScreen->mausKlick(x, y);
            break;
        case Szene::LEVEL_AUSWAHL:
            if (levelSelect) levelSelect->mausKlick(x, y);
            break;
        case Szene::PLAYING:
            if (gameScene) gameScene->handleLeftClick(x, y);
            break;
        case Szene::SHOP:
            if (shop) shop->mausKlick(x, y);
            break;
        default:
            break;
    }
}

void SpielManager::handleRightClick(float x, float y) {
    switch (aktueleSzene) {
        case Szene::PLAYING:
            if (gameScene) gameScene->handleRightClick(x, y);
            break;
        default:
            break;
    }
}

void SpielManager::handleKeyPress(int keyCode) {
    switch (aktueleSzene) {
        case Szene::PLAYING:
            if (gameScene) gameScene->handleKeyPress(keyCode);
            break;
        default:
            break;
    }
}

void SpielManager::handleQuit() {
    switch (aktueleSzene) {
        case Szene::PLAYING:
            if (gameScene) gameScene->handleQuit();
            break;
        default:
            break;
    }
    sollSchliessen_ = true;
}

bool SpielManager::istGameOver() const {
    return gameScene && gameScene->istGameOver();
}

void SpielManager::szeneWechselZu(Szene neueSzene) {
    aktueleSzene = neueSzene;
    szenenUebergangTime = 0.3f;
    
    if (neueSzene == Szene::SHOP && !shop) {
        shop = std::make_unique<SpielShop>(rundenGeld);
    }
}

void SpielManager::drawLoadingScreen(sf::RenderWindow& win) {
    sf::RectangleShape overlay({1400.f, 800.f});
    overlay.setFillColor(sf::Color{10, 10, 20, 100});
    win.draw(overlay);
    
    sf::Text loadingText{fnt, "Loading...", 24};
    loadingText.setFillColor(sf::Color{200, 200, 200});
    loadingText.setPosition({700.f - 60.f, 400.f - 20.f});
    win.draw(loadingText);
}

} // namespace atoms
