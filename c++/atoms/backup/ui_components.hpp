#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "atoms_data.hpp"

namespace atoms {

// ──────────────────────────────────────────────────────────────
//  UI-Button
// ──────────────────────────────────────────────────────────────

struct Knopf {
    sf::RectangleShape form;
    sf::Text txt;
    bool gehover = false;
    
    Knopf(const sf::Font& f, const std::string& label, sf::Vector2f pos, sf::Vector2f size)
        : txt(f, label, 18)
    {
        form.setPosition(pos);
        form.setSize(size);
        form.setFillColor(sf::Color{20,20,40});
        form.setOutlineColor(sf::Color::White);
        form.setOutlineThickness(2.f);
        txt.setFillColor(sf::Color::White);
        sf::FloatRect lb = txt.getLocalBounds();
        txt.setPosition({pos.x + (size.x - lb.size.x) / 2.f, pos.y + (size.y - lb.size.y) / 2.f});
    }
};

struct LevelKnopf {
    sf::RectangleShape form;
    sf::Text txt;
    bool gehover = false;
    int lvlNr = 0;
    
    LevelKnopf(const sf::Font& f, int lvl, sf::Color color, sf::Vector2f pos, sf::Vector2f size)
        : txt(f, std::to_string(lvl), 18), lvlNr(lvl)
    {
        form.setPosition(pos);
        form.setSize(size);
        form.setFillColor(color);
        form.setOutlineColor(sf::Color::White);
        form.setOutlineThickness(2.f);
        txt.setFillColor(sf::Color::White);
        sf::FloatRect lb = txt.getLocalBounds();
        txt.setPosition({pos.x + (size.x - lb.size.x) / 2.f, pos.y + (size.y - lb.size.y) / 2.f});
    }
};

// ──────────────────────────────────────────────────────────────
//  Periodensystem UI
// ──────────────────────────────────────────────────────────────

class PeriodensystemScene {
public:
    sf::Font fnt;
    static constexpr float ZB = 56.f, ZH = 50.f, SX = 8.f, SY = 38.f;
    int gehovIdx = -1, gewahlIdx = -1;
    std::vector<Elektron> eleks;
    float zeit = 0.f;

    PeriodensystemScene();
    sf::Vector2f zp(int per, int grp) const;
    void mausMove(float x, float y);
    void mausKlick(float x, float y);
    void update(float dt);
    void draw(sf::RenderWindow& win);

private:
    void drawZelle(sf::RenderWindow& win, int idx) const;
    void drawPanel(sf::RenderWindow& win) const;
    void drawTip(sf::RenderWindow& win) const;
    void drawLegende(sf::RenderWindow& win) const;
};

// ──────────────────────────────────────────────────────────────
//  Startbildschirm
// ──────────────────────────────────────────────────────────────

class StartBildschirm {
public:
    std::vector<Knopf> knoepfe;
    int gewahlOpt = -1;
    sf::Font fnt;
    std::optional<sf::Text> titel;

    StartBildschirm(int w, int h);
    void mausMove(float x, float y);
    void mausKlick(float x, float y);
    void draw(sf::RenderWindow& w);
    int getOpt() const { return gewahlOpt; }
    void reset() { gewahlOpt = -1; }
};

// ──────────────────────────────────────────────────────────────
//  Level Auswahl
// ──────────────────────────────────────────────────────────────

class LevelAuswahl {
public:
    std::vector<LevelKnopf> knoepfe;
    int gewahlLvl = -1;
    sf::Font fnt;
    std::optional<sf::Text> titel;

    LevelAuswahl(int w, int h);
    void mausMove(float x, float y);
    void mausKlick(float x, float y);
    void draw(sf::RenderWindow& w);
    int getLvl() const { return gewahlLvl; }
    void reset() { gewahlLvl = -1; }
};

} // namespace atoms
