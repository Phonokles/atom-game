#include "game_logic.hpp"
#include "sound_system.hpp"
#include <iostream>
#include <random>
#include <cmath>

namespace atoms {

// ──────────────────────────────────────────────────────────────
//  Rendering Helper Implementations (Stubs)
// ──────────────────────────────────────────────────────────────

void zeichneRundeRect(sf::RenderWindow& win, sf::Vector2f pos, 
                      sf::Vector2f sz, sf::Color fill, sf::Color outl, 
                      float thick, const sf::Font& fnt, 
                      const std::string& txt_str) {
    sf::RectangleShape rect(sz);
    rect.setPosition(pos);
    rect.setFillColor(fill);
    rect.setOutlineColor(outl);
    rect.setOutlineThickness(thick);
    win.draw(rect);
    
    if (!txt_str.empty()) {
        sf::Text txt{fnt, txt_str, 16};
        txt.setFillColor(sf::Color::White);
        txt.setPosition({pos.x + 8.f, pos.y + 8.f});
        win.draw(txt);
    }
}

void zeichneSpezialKarte(sf::RenderWindow& win, const TischKarte& tk, 
                         sf::Vector2f pos, const sf::Font& fnt) {
    sf::RectangleShape card({80.f, 100.f});
    card.setPosition(pos);
    card.setFillColor(sf::Color{100, 50, 150});
    card.setOutlineColor(sf::Color::Magenta);
    card.setOutlineThickness(2.f);
    win.draw(card);
    
    sf::Text label{fnt, "SPZ", 14};
    label.setFillColor(sf::Color::White);
    label.setPosition({pos.x + 30.f, pos.y + 40.f});
    win.draw(label);
}

void zeichneKarteRund(sf::RenderWindow& win, const HandKarte& hk, 
                      sf::Vector2f kreisPos, float radius, 
                      const sf::Font& fnt, bool emphasize) {
    sf::CircleShape circle(radius);
    circle.setOrigin({radius, radius});
    circle.setPosition(kreisPos);
    
    if (hk.isSpezial()) {
        circle.setFillColor(sf::Color{200, 100, 50});
        circle.setOutlineColor(sf::Color::Yellow);
    } else {
        circle.setFillColor(elemente[hk.elemIdx].farbe);
        circle.setOutlineColor(sf::Color::White);
    }
    circle.setOutlineThickness(emphasize ? 3.f : 1.f);
    win.draw(circle);
    
    if (!hk.isSpezial()) {
        sf::Text sym{fnt, elemente[hk.elemIdx].sym, 12};
        sym.setFillColor(sf::Color::Black);
        sym.setPosition({kreisPos.x - 10.f, kreisPos.y - 10.f});
        win.draw(sym);
    }
}

// ──────────────────────────────────────────────────────────────
//  KartenHandScene Implementation (Full)
// ──────────────────────────────────────────────────────────────

KartenHandScene::KartenHandScene() {
    if (!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
        std::cerr << "Font fehler in KartenHandScene\n";
}

KartenHandScene::~KartenHandScene() = default;

void KartenHandScene::handleQuit() {
    gewonnen = true;
}

void KartenHandScene::handleLeftClick(float x, float y) {
    if (gehovIdx >= 0 && (int)hand.size() > gehovIdx) {
        // TODO: Place card logic
    }
}

void KartenHandScene::handleRightClick(float x, float y) {
    // TODO: Right-click logic (remove card, etc.)
}

void KartenHandScene::handleMouseMove(float x, float y) {
    gehovIdx = -1;
    for (int i = 0; i < (int)hand.size(); ++i) {
        float cardY = 680.f;
        float cardX = 100.f + i * 80.f;
        sf::FloatRect cardRect{{cardX - 30.f, cardY - 50.f}, {60.f, 100.f}};
        if (cardRect.contains({x, y})) {
            gehovIdx = i;
            break;
        }
    }
}

void KartenHandScene::handleKeyPress(int keyCode) {
    // TODO: Keyboard controls
}

void KartenHandScene::update(float dt) {
    sabotageTimer -= dt;
    reaktionTimer -= dt;
    gesamtGewoelbeZeit += dt;
    
    if (botZug && botZugTimer > 0.f) {
        botZugTimer -= dt;
    }
}

void KartenHandScene::draw(sf::RenderWindow& win) {
    // Background
    sf::RectangleShape bg({1400.f, 800.f});
    bg.setFillColor(sf::Color{20, 20, 40});
    win.draw(bg);
    
    drawBotSide(win);
    drawTisch(win);
    drawHand(win);
    drawUI(win);
}

bool KartenHandScene::istGameOver() const {
    return gewonnen || verloren;
}

bool KartenHandScene::istGewonnen() const {
    return gewonnen;
}

int KartenHandScene::getLevelNummer() const {
    return levelNummer;
}

void KartenHandScene::initMitLevel(int lvlNr) {
    levelNummer = lvlNr;
    runde = 1;
    rundenGeld = 0.f;
    spielerHP = 100.f;
    botHP = 50.f * (1.f + lvlNr * 0.5f);
    hand.clear();
    tisch.clear();
    botTisch.clear();
    botHand.clear();
    gewonnen = false;
    verloren = false;
}

void KartenHandScene::resetSzene() {
    initMitLevel(levelNummer);
}

void KartenHandScene::verarbeiteElektronen() {
    // TODO: Implement electron processing logic
}

float KartenHandScene::berechneSpPunkte() {
    float punkte = 0.f;
    for (const auto& tk : tisch) {
        if (!tk.isSpezial()) {
            punkte += getWert(tk.elemIdx);
        }
    }
    return punkte;
}

float KartenHandScene::berechneBotPunkte() {
    float punkte = 0.f;
    for (int e : botTisch) {
        if (e >= 0) punkte += getWert(e);
    }
    return punkte;
}

SchadenErgebnis KartenHandScene::berechneSchadenNachSchild(
    float diff, ReaktionsTyp spielerTyp, ReaktionsTyp botTyp2,
    float sMult, float bMult, 
    std::string& sMsg, std::string& bMsg) {
    SchadenErgebnis er;
    er.schaden = std::abs(diff) * (diff > 0.f ? sMult : bMult);
    return er;
}

void KartenHandScene::wendeReaktionsEffekte(
    float& schaden, ReaktionsTyp typ, bool amSpieler,
    std::string& sMsg, std::string& bMsg) {
    // TODO: Implement reaction effects
}

void KartenHandScene::wendeDoT(std::string& sMsg, std::string& bMsg) {
    // TODO: Implement DoT application
}

void KartenHandScene::erstelleVerbFlashes(ReaktionsTyp typ) {
    verbindungsFlashes.clear();
}

void KartenHandScene::erstelleBoostFlashes(ReaktionsTyp typ) {
    boostFlashes.clear();
}

std::pair<ReaktionsTyp, ReaktionsTyp> KartenHandScene::bestimmeReaktionsTypen(bool sOk, bool bOk) {
    return {ReaktionsTyp::KEINER, ReaktionsTyp::KEINER};
}

void KartenHandScene::loeseRundeAuf() {
    // TODO: Implement round resolution
}

void KartenHandScene::drawHand(sf::RenderWindow& win) {
    sf::Text handLabel{fnt, "Your Hand:", 18};
    handLabel.setFillColor(sf::Color::White);
    handLabel.setPosition({30.f, 700.f});
    win.draw(handLabel);
    
    for (size_t i = 0; i < hand.size(); ++i) {
        float x = 100.f + i * 80.f;
        float y = 680.f;
        zeichneKarteRund(win, hand[i], {x, y}, 30.f, fnt, (int)i == gehovIdx);
    }
}

void KartenHandScene::drawTisch(sf::RenderWindow& win) {
    sf::Text spielerLabel{fnt, "Your Play Area:", 18};
    spielerLabel.setFillColor(sf::Color{100, 200, 100});
    spielerLabel.setPosition({100.f, 350.f});
    win.draw(spielerLabel);
    
    for (size_t i = 0; i < tisch.size(); ++i) {
        float x = 200.f + i * 100.f;
        float y = 400.f;
        if (tisch[i].isSpezial()) {
            zeichneSpezialKarte(win, tisch[i], {x, y}, fnt);
        } else {
            sf::RectangleShape card({80.f, 100.f});
            card.setPosition({x, y});
            card.setFillColor(elemente[tisch[i].elemIdx].farbe);
            card.setOutlineColor(sf::Color::White);
            card.setOutlineThickness(1.f);
            win.draw(card);
            
            sf::Text sym{fnt, elemente[tisch[i].elemIdx].sym, 14};
            sym.setFillColor(sf::Color::White);
            sym.setPosition({x + 20.f, y + 35.f});
            win.draw(sym);
        }
    }
}

void KartenHandScene::drawBotSide(sf::RenderWindow& win) {
    sf::Text botLabel{fnt, "Bot Play Area:", 18};
    botLabel.setFillColor(sf::Color{200, 100, 100});
    botLabel.setPosition({100.f, 150.f});
    win.draw(botLabel);
    
    sf::Text botHPText{fnt, "Bot HP: " + std::to_string((int)botHP), 16};
    botHPText.setFillColor(sf::Color::Red);
    botHPText.setPosition({100.f, 180.f});
    win.draw(botHPText);
}

void KartenHandScene::drawUI(sf::RenderWindow& win) {
    sf::Text roundText{fnt, "Round: " + std::to_string(runde), 20};
    roundText.setFillColor(sf::Color::Yellow);
    roundText.setPosition({30.f, 30.f});
    win.draw(roundText);
    
    sf::Text hpText{fnt, "Your HP: " + std::to_string((int)spielerHP), 20};
    hpText.setFillColor(spielerHP > 50.f ? sf::Color::Green : sf::Color::Red);
    hpText.setPosition({30.f, 60.f});
    win.draw(hpText);
    
    sf::Text moneyText{fnt, "$: " + std::to_string((int)rundenGeld), 16};
    moneyText.setFillColor(sf::Color::Yellow);
    moneyText.setPosition({1300.f, 30.f});
    win.draw(moneyText);
    
    if (!sabotageMsg.empty() && sabotageTimer > 0.f) {
        sf::Text sabText{fnt, sabotageMsg, 14};
        sabText.setFillColor(sf::Color::Magenta);
        sabText.setPosition({700.f - 150.f, 250.f});
        win.draw(sabText);
    }
    
    if (!reaktionMsg.empty() && reaktionTimer > 0.f) {
        sf::Text reaktText{fnt, reaktionMsg, 24};
        reaktText.setFillColor(sf::Color::Cyan);
        reaktText.setPosition({700.f - 80.f, 300.f});
        win.draw(reaktText);
    }
}

void KartenHandScene::drawDebug(sf::RenderWindow& win) {
    // DEBUG rendering helpers
}

} // namespace atoms
