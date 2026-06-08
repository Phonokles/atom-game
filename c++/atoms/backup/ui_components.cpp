#include "ui_components.hpp"
#include <cmath>
#include <iostream>

namespace atoms {

// ──────────────────────────────────────────────────────────────
//  Periodensystem Scene Implementation
// ──────────────────────────────────────────────────────────────

PeriodensystemScene::PeriodensystemScene() {
    if (!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
        std::cerr << "font fehler\n";
}

sf::Vector2f PeriodensystemScene::zp(int per, int grp) const {
    float z = (float)(per - 1);
    if (per == 9) z = 8.3f;
    if (per == 10) z = 9.3f;
    return {SX + (grp - 1) * ZB, SY + z * ZH};
}

void PeriodensystemScene::mausMove(float x, float y) {
    gehovIdx = -1;
    for (int i = 0; i < (int)elemente.size(); ++i) {
        sf::Vector2f p = zp(elemente[i].periode, elemente[i].grupe);
        if (sf::FloatRect{p, {ZB - 2.f, ZH - 2.f}}.contains({x, y})) {
            gehovIdx = i;
            break;
        }
    }
}

void PeriodensystemScene::mausKlick(float x, float y) {
    for (int i = 0; i < (int)elemente.size(); ++i) {
        sf::Vector2f p = zp(elemente[i].periode, elemente[i].grupe);
        if (sf::FloatRect{p, {ZB - 2.f, ZH - 2.f}}.contains({x, y})) {
            if (gewahlIdx == i) {
                gewahlIdx = -1;
                eleks.clear();
            } else {
                gewahlIdx = i;
                zeit = 0.f;
                eleks.clear();
                int anz = elemente[i].valenz;
                if (anz > 0) {
                    const float PI = 3.14159265f;
                    float s = (anz > 1) ? (2.f * PI / anz) : 0.f;
                    for (int j = 0; j < anz; ++j) {
                        Elektron e;
                        e.winkel = j * s;
                        e.geschw = 1.8f;
                        e.bahnR = 80.f;
                        eleks.push_back(e);
                    }
                }
            }
            return;
        }
    }
    gewahlIdx = -1;
    eleks.clear();
}

void PeriodensystemScene::update(float dt) {
    zeit += dt;
    for (auto& e : eleks) e.winkel += e.geschw * dt;
}

void PeriodensystemScene::draw(sf::RenderWindow& win) {
    sf::Text kopf{fnt, "Periodensystem  -  Klick auf ein Element", 18};
    kopf.setFillColor(sf::Color::White);
    kopf.setPosition({SX, 8.f});
    win.draw(kopf);
    drawLegende(win);
    for (int i = 0; i < (int)elemente.size(); ++i) drawZelle(win, i);
    sf::Text ln{fnt, "Ln", 11};
    ln.setFillColor(lanthan);
    ln.setPosition({SX + 2 * ZB + 4.f, SY + 5 * ZH + 4.f});
    win.draw(ln);
    sf::Text ac{fnt, "Ac", 11};
    ac.setFillColor(actinide);
    ac.setPosition({SX + 2 * ZB + 4.f, SY + 6 * ZH + 4.f});
    win.draw(ac);
    if (gewahlIdx >= 0) drawPanel(win);
    else if (gehovIdx >= 0) drawTip(win);
}

void PeriodensystemScene::drawZelle(sf::RenderWindow& win, int idx) const {
    const auto& el = elemente[idx];
    sf::Vector2f p = zp(el.periode, el.grupe);
    bool hv = (idx == gehovIdx), sl = (idx == gewahlIdx);
    sf::RectangleShape b({ZB - 2.f, ZH - 2.f});
    b.setPosition(p);
    sf::Color hg = el.farbe;
    if (sl) hg = sf::Color::White;
    else if (hv) hg = sf::Color{
        (uint8_t)std::min(255, (int)el.farbe.r + 60),
        (uint8_t)std::min(255, (int)el.farbe.g + 60),
        (uint8_t)std::min(255, (int)el.farbe.b + 60)};
    b.setFillColor(hg);
    b.setOutlineColor(sf::Color{20,20,20});
    b.setOutlineThickness(1.f);
    win.draw(b);
    sf::Text nt{fnt, std::to_string(el.ordnungszal), 8};
    nt.setFillColor(sl ? sf::Color::Black : sf::Color{220,220,220});
    nt.setPosition({p.x + 2.f, p.y + 1.f});
    win.draw(nt);
    unsigned gs=(el.sym.size()<=2)?14u:11u;
    sf::Text st{fnt,el.sym,gs};st.setFillColor(sl?sf::Color::Black:sf::Color::White);
    sf::FloatRect tb=st.getLocalBounds();
    st.setPosition({p.x+(ZB-2.f-tb.size.x)/2.f,p.y+(ZH-2.f)*0.35f});win.draw(st);
}

void PeriodensystemScene::drawPanel(sf::RenderWindow& win) const {
    const auto& el=elemente[gewahlIdx];
    float pw=320.f,ph=400.f,px=1400.f-pw-10.f,py=10.f;
    sf::RectangleShape bg({pw,ph});bg.setPosition({px,py});
    bg.setFillColor(sf::Color{15,15,35,230});bg.setOutlineColor(el.farbe);bg.setOutlineThickness(2.f);win.draw(bg);
    sf::Vector2f m{px+pw/2.f,py+185.f};
    if(!eleks.empty()){
        float r=eleks[0].bahnR;
        sf::CircleShape bn(r);bn.setOrigin({r,r});bn.setPosition(m);
        bn.setFillColor(sf::Color::Transparent);bn.setOutlineColor(sf::Color{70,70,110});bn.setOutlineThickness(1.f);win.draw(bn);
    }
    for(const auto& e:eleks){
        float er=7.f,ex=m.x+e.bahnR*std::cos(e.winkel),ey=m.y+e.bahnR*std::sin(e.winkel);
        sf::CircleShape p(er);p.setOrigin({er,er});p.setPosition({ex,ey});
        p.setFillColor(sf::Color::Cyan);p.setOutlineColor(sf::Color{0,180,200});p.setOutlineThickness(1.f);win.draw(p);
    }
    float kr=28.f;sf::CircleShape kn(kr);kn.setOrigin({kr,kr});kn.setPosition(m);
    kn.setFillColor(sf::Color::Red);kn.setOutlineColor(sf::Color::White);kn.setOutlineThickness(2.f);win.draw(kn);
    sf::Text sl{fnt,el.sym,26};sl.setFillColor(sf::Color::White);
    sf::FloatRect sb=sl.getLocalBounds();
    sl.setPosition({m.x-sb.size.x/2.f,m.y-sb.size.y/2.f-4.f});win.draw(sl);
    float ty=py+8.f;
    auto ln=[&](const std::string& s,unsigned sz,sf::Color c){
        sf::Text t{fnt,s,sz};t.setFillColor(c);t.setPosition({px+10.f,ty});win.draw(t);ty+=sz+4.f;
    };
    ln(el.name,20,sf::Color::White);
    ln("Symbol: "+el.sym,14,sf::Color{200,200,200});
    ln("Z = "+std::to_string(el.ordnungszal),14,sf::Color{200,200,200});
    int pp=el.periode<=7?el.periode:(el.periode==9?6:7);
    ln("Periode: "+std::to_string(pp),14,sf::Color{200,200,200});
    std::string vt=el.valenz==0?"Edelgas (vollst.)":std::to_string(el.valenz);
    ln("Valenz: "+vt,14,el.valenz==0?edelgas:sf::Color::Cyan);
    ty=py+340.f;
    if(el.valenz==0){ln("Keine Valenzelektronen",12,sf::Color{180,180,180});}
    else{ln("Cyan = Elektronen",12,sf::Color{100,220,220});ln("Rot = Kern",12,sf::Color{255,120,120});}
}

void PeriodensystemScene::drawTip(sf::RenderWindow& win) const {
    const auto& el=elemente[gehovIdx];
    sf::Vector2f p=zp(el.periode,el.grupe);
    float tw=180.f,th=55.f,tx=p.x+ZB,ty=p.y;
    if(tx+tw>1190.f)tx=p.x-tw;if(ty+th>780.f)ty=p.y-th;
    sf::RectangleShape bg({tw,th});bg.setPosition({tx,ty});
    bg.setFillColor(sf::Color{20,20,50,220});bg.setOutlineColor(el.farbe);bg.setOutlineThickness(1.5f);win.draw(bg);
    sf::Text t1{fnt,el.name,14};t1.setFillColor(sf::Color::White);t1.setPosition({tx+6.f,ty+5.f});win.draw(t1);
    std::string vs=el.valenz==0?"Edelgas":std::to_string(el.valenz)+" Valenzelektron(en)";
    sf::Text t2{fnt,vs,12};t2.setFillColor(el.valenz==0?edelgas:sf::Color::Cyan);t2.setPosition({tx+6.f,ty+26.f});win.draw(t2);
    sf::Text t3{fnt,"Z = "+std::to_string(el.ordnungszal),11};t3.setFillColor(sf::Color{160,160,160});t3.setPosition({tx+6.f,ty+41.f});win.draw(t3);
}

void PeriodensystemScene::drawLegende(sf::RenderWindow& win) const {
    struct E{sf::Color c;std::string t;};
    std::vector<E> leg={{alkali,"Alkalimetalle"},{erdalkali,"Erdalkalimetalle"},{uebergang,"Uebergangsmetalle"},
        {postmetall,"Post-Uebergang"},{metalloid,"Metalloide"},{nichtmet,"Nichtmetalle"},
        {halogen,"Halogene"},{edelgas,"Edelgase"},{lanthan,"Lanthanide"},{actinide,"Actinide"}};
    float lx=1400.f-205.f,ly=38.f;
    for(auto& e:leg){
        sf::RectangleShape b({10.f,10.f});b.setPosition({lx,ly});b.setFillColor(e.c);win.draw(b);
        sf::Text t{fnt,e.t,10};t.setFillColor(sf::Color{200,200,200});t.setPosition({lx+13.f,ly-1.f});win.draw(t);
        ly+=14.f;
    }
}

// ──────────────────────────────────────────────────────────────
//  Startbildschirm Implementation
// ──────────────────────────────────────────────────────────────

StartBildschirm::StartBildschirm(int w, int h) {
    if (!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
        std::cerr << "font fehler\n";
    titel.emplace(fnt, "Atoms Game", 80);
    titel->setFillColor(sf::Color::White);
    titel->setPosition({w / 2.f - 220.f, 200.f});
    std::vector<std::string> lb = {"Main Game", "1", "2", "3"};
    float bw = 200.f, bh = 60.f, sx = w / 2.f - (bw * 2.f + 30.f) / 2.f;
    for (size_t i = 0; i < lb.size(); ++i)
        knoepfe.emplace_back(fnt, lb[i], sf::Vector2f{sx + (i % 2) * 230.f, 320.f + (i / 2) * 100.f}, sf::Vector2f{bw, bh});
}

void StartBildschirm::mausMove(float x, float y) {
    for (auto& k : knoepfe) {
        k.gehover = k.form.getGlobalBounds().contains({x, y});
        k.form.setFillColor(k.gehover ? sf::Color::Cyan : sf::Color{40, 40, 80});
    }
}

void StartBildschirm::mausKlick(float x, float y) {
    for (size_t i = 0; i < knoepfe.size(); ++i)
        if (knoepfe[i].form.getGlobalBounds().contains({x, y})) {
            gewahlOpt = (int)i;
            return;
        }
}

void StartBildschirm::draw(sf::RenderWindow& w) {
    if (titel) w.draw(*titel);
    for (auto& k : knoepfe) {
        w.draw(k.form);
        w.draw(k.txt);
    }
}

// ──────────────────────────────────────────────────────────────
//  Level Auswahl Implementation
// ──────────────────────────────────────────────────────────────

LevelAuswahl::LevelAuswahl(int w, int h) {
    if (!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
        std::cerr << "font fehler\n";
    titel.emplace(fnt, "Level Selection", 60);
    titel->setFillColor(sf::Color::White);
    titel->setPosition({w / 2.f - 150.f, 100.f});
    std::vector<sf::Color> fc = {sf::Color::Blue, sf::Color::Green, sf::Color::Red, sf::Color::Yellow};
    float sq = 150.f, spx = 280.f, sx = w / 2.f - (spx * 2.f - 50.f) / 2.f;
    for (int i = 0; i < 4; ++i)
        knoepfe.emplace_back(fnt, i + 1, fc[i], sf::Vector2f{sx + (i % 2) * spx, 220.f + (i / 2) * 200.f}, sf::Vector2f{sq, sq});
}

void LevelAuswahl::mausMove(float x, float y) {
    for (auto& k : knoepfe) {
        k.gehover = k.form.getGlobalBounds().contains({x, y});
        k.form.setOutlineThickness(k.gehover ? 5.f : 2.f);
    }
}

void LevelAuswahl::mausKlick(float x, float y) {
    for (auto& k : knoepfe)
        if (k.form.getGlobalBounds().contains({x, y})) {
            gewahlLvl = k.lvlNr;
            return;
        }
}

void LevelAuswahl::draw(sf::RenderWindow& w) {
    if (titel) w.draw(*titel);
    for (auto& k : knoepfe) {
        w.draw(k.form);
        w.draw(k.txt);
    }
}

} // namespace atoms
