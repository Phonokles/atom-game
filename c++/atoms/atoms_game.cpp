#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <iostream>
#include <optional>
#include <cmath>
#include <string>
#include <random>
#include <algorithm>
#include <map>
#include <set>
#include <thread>
#include <atomic>
#include "atoms_data.hpp"
#include "sound_system.hpp"
#include "save_data.hpp"
#include "network.hpp"

using namespace atoms;

struct Controls {
    // Confirm-Tasten (Enter oder Space)
    static bool isConfirm(const sf::Event::KeyPressed& k) {
        return k.code == sf::Keyboard::Key::Enter || 
               k.code == sf::Keyboard::Key::Space;
    }
    
    // Back/Cancel-Tasten (Escape)
    static bool isBack(const sf::Event::KeyPressed& k) {
        return k.code == sf::Keyboard::Key::Escape;
    }
    
    // Navigation Up
    static bool isUp(const sf::Event::KeyPressed& k) {
        return k.code == sf::Keyboard::Key::Up || k.code == sf::Keyboard::Key::W;
    }
    
    // Navigation Down
    static bool isDown(const sf::Event::KeyPressed& k) {
        return k.code == sf::Keyboard::Key::Down || k.code == sf::Keyboard::Key::S;
    }
    
    // Navigation Left
    static bool isLeft(const sf::Event::KeyPressed& k) {
        return k.code == sf::Keyboard::Key::Left || k.code == sf::Keyboard::Key::A;
    }
    
    // Navigation Right
    static bool isRight(const sf::Event::KeyPressed& k) {
        return k.code == sf::Keyboard::Key::Right || k.code == sf::Keyboard::Key::D;
    }
};

class PeriodensystemScene {
public:
    sf::Font fnt;
    static constexpr float ZB = 56.f, ZH = 50.f, SX = 8.f, SY = 38.f;
    int gehovIdx = -1, gewahlIdx = -1;
    std::vector<Elektron> eleks;
    float zeit = 0.f;

    PeriodensystemScene() {
        if (!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
            std::cerr << "font fehler\n";
    }

    sf::Vector2f zp(int per, int grp) const {
        float z = (float)(per - 1);
        if (per == 9) z = 8.3f;
        if (per == 10) z = 9.3f;
        return {SX + (grp - 1) * ZB, SY + z * ZH};
    }

    void mausMove(float x, float y) {
        gehovIdx = -1;
        for (int i = 0; i < (int)elemente.size(); ++i) {
            sf::Vector2f p = zp(elemente[i].periode, elemente[i].grupe);
            if (sf::FloatRect{p, {ZB - 2.f, ZH - 2.f}}.contains({x, y})) {
                gehovIdx = i;
                break;
            }
        }
    }

    void mausKlick(float x, float y) {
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

    void update(float dt) { zeit += dt; for (auto& e : eleks) e.winkel += e.geschw * dt; }

    void draw(sf::RenderWindow& win) {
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

private:
    void drawZelle(sf::RenderWindow& win, int idx) const {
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

    void drawPanel(sf::RenderWindow& win) const {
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

    void drawTip(sf::RenderWindow& win) const {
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

    void drawLegende(sf::RenderWindow& win) const {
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
};

static void zeichneRundeRect(sf::RenderWindow& win, sf::Vector2f pos, sf::Vector2f sz,
                              sf::Color fill, sf::Color outline, float ot, float radius=8.f)
{
    int segs=6; float PI=3.14159265f;
    sf::ConvexShape shape;
    std::vector<sf::Vector2f> pts;
    float corners[4][2]={{pos.x+radius,pos.y+radius},{pos.x+sz.x-radius,pos.y+radius},
                         {pos.x+sz.x-radius,pos.y+sz.y-radius},{pos.x+radius,pos.y+sz.y-radius}};
    float angles[4]={PI,1.5f*PI,0.f,0.5f*PI};
    for(int c=0;c<4;++c)
        for(int s=0;s<=segs;++s){
            float a=angles[c]+s*(0.5f*PI/segs);
            pts.push_back({corners[c][0]+radius*std::cos(a),corners[c][1]+radius*std::sin(a)});
        }
    shape.setPointCount(pts.size());
    for(int i=0;i<(int)pts.size();++i) shape.setPoint(i,pts[i]);
    shape.setFillColor(fill); shape.setOutlineColor(outline); shape.setOutlineThickness(ot);
    win.draw(shape);
}

static void zeichneSpezialKarte(sf::RenderWindow& win, const sf::Font& fnt,
    int elemIdx, sf::Vector2f pos, float bw, float bh, bool hov)
{
    sf::Color col; std::string sym, sub;
    if(elemIdx==-1){ col={0,180,255};  sym="e-"; sub="Elektron"; }
    else if(elemIdx==-2){ col={220,90,20};  sym="ATZ"; sub="Saeure"; }
    else if(elemIdx==-3){ col={220,160,0};  sym="KAT"; sub="Katalysator"; }
    else if(elemIdx==-4){ col={60,130,255}; sym="SCH"; sub="Schild"; }
    else return;

    // Schatten
    sf::RectangleShape shadow({bw,bh}); shadow.setPosition({pos.x+3.f,pos.y+4.f});
    shadow.setFillColor(sf::Color{0,0,0,80}); win.draw(shadow);

    sf::Color bg=hov?sf::Color{22,12,45}:sf::Color{10,6,25};
    zeichneRundeRect(win,pos,{bw,bh},bg,col,hov?3.f:2.f,9.f);

    // Innerer Glow-Rand
    sf::Color glowCol{col.r,col.g,col.b,50};
    zeichneRundeRect(win,{pos.x+4.f,pos.y+4.f},{bw-8.f,bh-8.f},sf::Color::Transparent,glowCol,4.f,6.f);

    // Glanz-Streifen
    sf::RectangleShape gl({bw-12.f,3.f}); gl.setPosition({pos.x+6.f,pos.y+5.f});
    gl.setFillColor(sf::Color{255,255,255,40}); win.draw(gl);

    // Symbol
    sf::Text st{fnt,sym,(unsigned)(bw>70?22:16)}; st.setFillColor(col);
    sf::FloatRect sb=st.getLocalBounds();
    st.setPosition({pos.x+bw/2.f-sb.size.x/2.f,pos.y+bh/2.f-sb.size.y/2.f-8.f}); win.draw(st);

    // Typ-Name
    sf::Text su{fnt,sub,7}; su.setFillColor(sf::Color{col.r,col.g,col.b,200});
    sf::FloatRect ub=su.getLocalBounds();
    su.setPosition({pos.x+bw/2.f-ub.size.x/2.f,pos.y+bh*0.78f}); win.draw(su);
}

static void zeichneKarteRund(sf::RenderWindow& win, const sf::Font& fnt,
                              const ElemDaten& el, sf::Vector2f pos, float bw, float bh,
                              bool hov, bool sel, const std::vector<Elektron>& elks)
{
    // ── Schatten ──
    sf::RectangleShape shadow({bw,bh}); shadow.setPosition({pos.x+3.f,pos.y+4.f});
    shadow.setFillColor(sf::Color{0,0,0,80}); win.draw(shadow);

    // ── Karten-Körper ──
    sf::Color hg = sel ? sf::Color{30,30,75} : (hov ? sf::Color{24,24,58} : sf::Color{16,16,40});
    sf::Color outline = sel ? sf::Color::White : el.farbe;
    float ot = sel ? 3.f : (hov ? 2.5f : 2.f);
    zeichneRundeRect(win,pos,{bw,bh},hg,outline,ot,9.f);

    // ── Header mit Farbverlauf-Simulation (zwei übereinander) ──
    float hh=bh*0.18f;
    sf::Color hdrDark={
        (uint8_t)std::max(0,(int)el.farbe.r-60),
        (uint8_t)std::max(0,(int)el.farbe.g-60),
        (uint8_t)std::max(0,(int)el.farbe.b-60)};
    zeichneRundeRect(win,{pos.x+2.f,pos.y+2.f},{bw-4.f,hh+9.f},el.farbe,el.farbe,0.f,7.f);
    // Dunkler Streifen unten im Header für Tiefe
    sf::RectangleShape hdrBot({bw-4.f,9.f}); hdrBot.setPosition({pos.x+2.f,pos.y+2.f+hh});
    hdrBot.setFillColor(hdrDark); win.draw(hdrBot);
    // Heller Glanz-Streifen oben
    sf::RectangleShape glanz({bw-12.f,3.f}); glanz.setPosition({pos.x+6.f,pos.y+4.f});
    glanz.setFillColor(sf::Color{255,255,255,55}); win.draw(glanz);

    // ── Ordnungszahl ──
    sf::Text zn{fnt,std::to_string(el.ordnungszal),9}; zn.setFillColor(sf::Color{255,255,255,200});
    zn.setPosition({pos.x+4.f,pos.y+2.f}); win.draw(zn);

    sf::Vector2f mitte{pos.x+bw/2.f,pos.y+hh+bh*0.34f};
    float bahnR=bw*0.26f, kernR=bw*0.15f;

    // ── Elektronen-Bahn ──
    if(!elks.empty()){
        // Äußerer Glow der Bahn
        sf::CircleShape bahnGlow(bahnR+2.f); bahnGlow.setOrigin({bahnR+2.f,bahnR+2.f}); bahnGlow.setPosition(mitte);
        bahnGlow.setFillColor(sf::Color::Transparent);
        bahnGlow.setOutlineColor(sf::Color{0,200,255,30}); bahnGlow.setOutlineThickness(4.f); win.draw(bahnGlow);
        // Bahn
        sf::CircleShape bahn(bahnR); bahn.setOrigin({bahnR,bahnR}); bahn.setPosition(mitte);
        bahn.setFillColor(sf::Color::Transparent);
        bahn.setOutlineColor(sf::Color{60,60,110}); bahn.setOutlineThickness(1.f); win.draw(bahn);
        // Elektronen mit Glow
        for(const auto& e:elks){
            float er=3.5f;
            sf::Vector2f ep{mitte.x+e.bahnR*std::cos(e.winkel), mitte.y+e.bahnR*std::sin(e.winkel)};
            // Glow
            sf::CircleShape glow(er+3.f); glow.setOrigin({er+3.f,er+3.f}); glow.setPosition(ep);
            glow.setFillColor(sf::Color{0,220,255,40}); win.draw(glow);
            // Elektron
            sf::CircleShape pkt(er); pkt.setOrigin({er,er}); pkt.setPosition(ep);
            pkt.setFillColor(sf::Color{80,230,255}); win.draw(pkt);
        }
    }

    // ── Kern mit Glow ──
    // Äußerer Kern-Glow
    sf::CircleShape kernGlow(kernR+4.f); kernGlow.setOrigin({kernR+4.f,kernR+4.f}); kernGlow.setPosition(mitte);
    sf::Color kgc{el.farbe.r, el.farbe.g, el.farbe.b, 60};
    kernGlow.setFillColor(kgc); win.draw(kernGlow);
    // Kern
    sf::CircleShape kern(kernR); kern.setOrigin({kernR,kernR}); kern.setPosition(mitte);
    // Kern-Farbe leicht in Richtung Element-Farbe getönt
    sf::Color kernCol{
        (uint8_t)std::min(255,(int)(200+el.farbe.r/5)),
        (uint8_t)(40),
        (uint8_t)(40)};
    kern.setFillColor(kernCol);
    kern.setOutlineColor(sf::Color{255,200,200}); kern.setOutlineThickness(1.f); win.draw(kern);
    // Kern-Glanz
    sf::CircleShape kernGlanz(kernR*0.45f); kernGlanz.setOrigin({kernR*0.45f,kernR*0.45f});
    kernGlanz.setPosition({mitte.x-kernR*0.22f, mitte.y-kernR*0.3f});
    kernGlanz.setFillColor(sf::Color{255,255,255,70}); win.draw(kernGlanz);

    // ── Element-Symbol ──
    unsigned symSz=(el.sym.size()<=2)?15u:11u;
    sf::Text sym{fnt,el.sym,symSz}; sym.setFillColor(sf::Color::White);
    sf::FloatRect sb=sym.getLocalBounds();
    sym.setPosition({mitte.x-sb.size.x/2.f,mitte.y-sb.size.y/2.f-2.f}); win.draw(sym);

    // ── Name & Valenz (nur wenn Karte groß genug) ──
    if(bh>70.f){
        float ny=pos.y+hh+bh*0.71f;
        sf::Text nm{fnt,el.name,7}; nm.setFillColor(sf::Color{200,200,200});
        sf::FloatRect nb2=nm.getLocalBounds();
        if(nb2.size.x>bw-4.f) nm.setCharacterSize(6);
        nb2=nm.getLocalBounds();
        nm.setPosition({pos.x+(bw-nb2.size.x)/2.f,ny}); win.draw(nm);
        // Valenz als kleiner farbiger Punkt statt Text
        sf::Color vc=el.valenz==0?edelgas:sf::Color::Cyan;
        std::string vs=el.valenz==0?"(0)":std::to_string(el.valenz)+"e";
        sf::Text vt{fnt,vs,7}; vt.setFillColor(vc);
        sf::FloatRect vb=vt.getLocalBounds();
        vt.setPosition({pos.x+(bw-vb.size.x)/2.f,ny+10.f}); win.draw(vt);
    }
}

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
    bool spielerBereit = false;
    bool botBereit     = false;
    std::vector<int> spielerDieseSlots;
    std::vector<int> botDieseSlots;
};

static std::vector<std::vector<int>> extrahiereGruppen(const std::vector<TischKarte>& tisch){
    std::vector<std::vector<int>> gruppen;
    std::vector<int> aktuell;
    for(int i=0;i<(int)tisch.size();++i){
        if(!tisch[i].isSpezial()) aktuell.push_back(tisch[i].elemIdx);
        if(tisch[i].trennung||i==(int)tisch.size()-1){
            if(!aktuell.empty()) gruppen.push_back(aktuell);
            aktuell.clear();
        }
    }
    return gruppen;
}


// ──────────────────────────────────────────────────────────────
//  Rarity-System für Karten-Shop
// ──────────────────────────────────────────────────────────────

// ──────────────────────────────────────────────────────────────
//  Speichersystem  (NEU)
// ──────────────────────────────────────────────────────────────

// ──────────────────────────────────────────────────────────────
//  KartenHandScene  (refaktoriert)
// ──────────────────────────────────────────────────────────────
class KartenHandScene {
public:
    sf::Font fnt;
    static constexpr float KW  = 82.f;
    static constexpr float KH  = 115.f;
    static constexpr float HW  = 75.f;
    static constexpr float HH  = 105.f;
    static constexpr int   MAX_RUNDEN    = 10;
    static constexpr int   DECK_PRO_ELEM = 2;

    int winStreak = 0;
    int botTyp = 0;

    bool upgradeExplosivBoost   = false;
    bool upgradeStartElektronen = false;
    bool upgradeGiftDot         = false;
    bool upgradeSchildStart     = false;
    bool upgradeKettenbonus     = false;
    bool upgradeKatalysatorX3   = false;
    bool upgradeMagnet2         = false;
    bool upgradeHpBoost         = false;

    static constexpr float MAX_HP      = 100.f;
    static constexpr int   HAND_LIMIT  = 100;
    float spielerHP            = MAX_HP;
    float botHP                = MAX_HP;

    bool  spielerSchild        = false;
    float spielerSchildStaerke = 0.f;
    bool  botSchild            = false;
    float botSchildStaerke     = 0.f;

    std::set<std::string> spielerLetzteElems;
    std::set<std::string> botLetzteElems;
    std::set<int> verbrauchteElems;

    std::vector<int> elektronAufBotTisch;
    std::string sabotageMsg;
    float sabotageTimer = 0.f;
    float endscreenDelay = 0.f;

    bool botTischSichtbar = false;
    CurlGlobal curlGlobal;

    StatusEffekt spielerStatus;
    StatusEffekt botStatus;
    float katalysatorMult = 1.f;
    bool  botKatalysator  = false;

    struct Partikel {
        sf::Vector2f pos;
        sf::Color    farbe;
        float        timer;
        float        maxTimer;
        float        radius;
    };
    std::vector<Partikel> partikel;
    float partikelSpawnTimer = 0.f;

    std::set<int> synergieHandIdxs;

    bool deckAnsichtOffen = false;
    bool deckAnsichtHov   = false;

    struct HistoryEintrag {
        ReaktionsTyp typ;
        int runde;
    };
    std::vector<HistoryEintrag> reaktionsHistory;

    struct BoostFlash {
        int   handIdx = -1;
        std::string label;
        sf::Color farbe;
        float timer = 0.f;
    };
    std::vector<BoostFlash> boostFlashes;

    struct VerbindungsFlash {
        int   tischIdx = -1;
        sf::Color farbe;
        float timer = 0.f;
        float maxTimer = 0.f;
    };
    std::vector<VerbindungsFlash> verbindungsFlashes;

    std::string reaktionMsg;
    float       reaktionTimer    = 0.f;
    std::string schadensMsg;
    float       schadensTimer    = 0.f;
    bool        schadensAmSpieler= false;

    float persistentMoney = 0.f;

    std::vector<int> deck;
    std::vector<int> botDeck;

    std::vector<HandKarte>  hand;
    std::vector<TischKarte> tisch;
    std::vector<int>        dieseRunde;
    std::vector<int>        ablageStapel;
    std::vector<int>        botAblageStapel;

    std::vector<int>        botHand;
    std::vector<int>        botTisch;
    std::vector<int>        botDieseRunde;
    std::vector<bool>       botTrennungen;

    float dauerGeld           = 0.f;
    float rundenGeld          = 0.f;
    float botGesamtPunkte     = 0.f;
    float spielerMultiplier   = 1.f;
    float letzterMult         = 1.f;
    float botMultiplier       = 1.f;

    RundenZug rZug;
    bool aufloesungLaeuft = false;

    std::atomic<bool> pruefLaeuft{false};
    std::atomic<bool> pruefFertig{false};
    std::atomic<bool> pruefErgebnis{false};
    std::vector<int>  pruefFalscheIndizes;
    std::string       pruefFormel;
    std::thread       pruefThread;

    std::unique_ptr<BotZug> botZug;
    float  botDenkTimer = 0.f;
    bool   botDenkt     = false;

    bool  ziehen       = false;
    bool  handGesperrt = false;
    int   ziehtElemIdx = -1;
    bool  ziehtVomTisch= false;
    int   ziehtTischIdx= -1;
    int   ziehtHandIdx = -1;
    sf::Vector2f ziehtPos;

    int   handHoverIdx  = -1;
    int   tischHoverIdx = -1;

    int   runde         = 1;
    float fbTimer       = 0.f;
    bool  fbOk          = false;
    std::string fbMsg;
    bool  confirmHov    = false;
    bool  spielVorbei   = false;
    bool  spielerGewann = false;

    bool  endContinueHov = false;
    bool  endLeaveHov    = false;
    bool  willWeiter    = false;
    bool  willLeave     = false;

    struct RundenErgebnis {
        float spielerPkt=0.f, botPkt=0.f;
    };
    std::vector<RundenErgebnis> verlauf;
    bool zeigeEndscreen = false;

    bool comebackGenutzt = false; // Comeback-Karte pro Match nur 1x

    std::mt19937 rng{std::random_device{}()};

    static constexpr float WIN_W = 1400.f;
    static constexpr float WIN_H = 900.f;
    static constexpr float TISCH_Y   = 130.f;
    static constexpr float TISCH_H   = 160.f;
    static constexpr float HAND_Y    = WIN_H - HH - 8.f;
    static constexpr float HAND_X0   = 5.f;
    static constexpr float HAND_MAXW = 690.f;
    static constexpr float TX  = 5.f;
    static constexpr float TW  = 680.f;
    static constexpr float BTX = 715.f;
    static constexpr float BTW = 680.f;

    KartenHandScene(){
        if(!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
            std::cerr<<"font fehler\n";
    }
    ~KartenHandScene(){
        if(pruefThread.joinable()) pruefThread.join();
    }

    void baueDeck(std::vector<int>& d){
        d.clear();
        for(int i=0;i<(int)elemente.size();++i)
            for(int k=0;k<DECK_PRO_ELEM;++k) d.push_back(i);
        for(int k=0;k<10;++k) d.push_back(-1);
        for(int k=0;k<3;++k)  d.push_back(-2);
        for(int k=0;k<3;++k)  d.push_back(-3);
        for(int k=0;k<3;++k)  d.push_back(-4);
        std::shuffle(d.begin(),d.end(),rng);
    }
    void zieheAusDeck(std::vector<HandKarte>& h, int anz){
        for(int k=0;k<anz&&!deck.empty();++k){
            int idx=deck.back(); deck.pop_back();
            HandKarte hk; hk.elemIdx=idx;
            if(idx>=0) hk.eleks=machEleks(idx,HW*0.25f);
            h.push_back(hk);
        }
    }
    void zieheAusDeckBot(int anz){
        for(int k=0;k<anz&&!botDeck.empty();++k){
            botHand.push_back(botDeck.back()); botDeck.pop_back();
        }
    }

    void starteSpiel(){
        hand.clear(); botHand.clear();
        tisch.clear(); botTisch.clear(); botTrennungen.clear();
        dieseRunde.clear(); botDieseRunde.clear();
        dauerGeld  = persistentMoney;
        rundenGeld = 0.f;
        botGesamtPunkte = 0;
        spielerMultiplier=1.f; letzterMult=1.f; botMultiplier=1.f;
        spielerHP = MAX_HP; botHP = MAX_HP;
        spielerSchild=false; spielerSchildStaerke=0.f;
        botSchild=false;     botSchildStaerke=0.f;
        spielerLetzteElems.clear(); botLetzteElems.clear();
        verbrauchteElems.clear();
        reaktionTimer=0.f; schadensTimer=0.f;
        runde=1; spielVorbei=false; zeigeEndscreen=false;
        verlauf.clear();
        rZug={};
        aufloesungLaeuft=false;
        willWeiter=false; willLeave=false;
        endContinueHov=false; endLeaveHov=false;
        elektronAufBotTisch.clear();
        sabotageTimer=0.f;
        endscreenDelay=0.f;
        botTischSichtbar=false;
        spielerStatus=StatusEffekt{}; botStatus=StatusEffekt{};
        katalysatorMult=1.f; botKatalysator=false;
        partikel.clear(); partikelSpawnTimer=0.f;
        boostFlashes.clear();
        verbindungsFlashes.clear();
        synergieHandIdxs.clear();
        reaktionsHistory.clear();
        deckAnsichtOffen=false; deckAnsichtHov=false;
        comebackGenutzt=false;
        baueDeck(deck); baueDeck(botDeck);
        zieheAusDeck(hand,7);
        int startE = upgradeStartElektronen ? 4 : 2;
        for(int k=0;k<startE;++k){ HandKarte e; e.elemIdx=-1; hand.push_back(e); }
        if(upgradeSchildStart){ spielerSchild=true; spielerSchildStaerke=20.f; }
        if(upgradeHpBoost){ spielerHP=MAX_HP+25.f; }
        if(botTyp==1){ botHP=150.f; }
        zieheAusDeckBot(7);
        botStartRunde();
    }

    void botStartRunde(){
        botDenkt=true;
        botDenkTimer=1.5f+std::uniform_real_distribution<float>(0.f,2.f)(rng);
    }

    void starteNaechsteRunde(){
        runde++;
        dieseRunde.clear(); botDieseRunde.clear();
        rZug={};
        aufloesungLaeuft=false;
        handGesperrt=false;
        elektronAufBotTisch.clear();
        sabotageTimer=0.f;
        botTischSichtbar=false;
        spielerSchild=false; spielerSchildStaerke=0.f;
        botSchild=false;     botSchildStaerke=0.f;
        int zieheAnz = std::min(2, HAND_LIMIT - (int)hand.size());
        if(!deck.empty() && zieheAnz>0) zieheAusDeck(hand, zieheAnz);
        zieheAusDeckBot(2);
        botStartRunde();
    }

    static constexpr float TRENN_GAP = KW*0.25f;

    std::vector<float> tischXPositionen() const {
        int n=(int)tisch.size();
        if(n==0) return {};
        int trennAnz=0;
        for(int i=0;i<n-1;++i) if(tisch[i].trennung) trennAnz++;
        float avail=TW-20.f;
        float totalOhneGap=n*KW;
        float totalGap=trennAnz*TRENN_GAP;
        float normAvail=avail-totalGap;
        float ov=std::max(0.f,(totalOhneGap-normAvail)/(std::max(1,n-1)));
        float step=KW-ov;
        float totalW=(n-1)*step+KW+totalGap;
        float sx=TX+10.f+(avail-totalW)/2.f;
        std::vector<float> xs;
        float cx=sx;
        for(int i=0;i<n;++i){
            xs.push_back(cx);
            float nextStep=step;
            if(i<n-1&&tisch[i].trennung) nextStep+=TRENN_GAP;
            cx+=nextStep;
        }
        return xs;
    }

    sf::Vector2f tischPos(int i, int n) const {
        if(n==0) return {TX+10.f, TISCH_Y+TISCH_H/2.f-KH/2.f};
        auto xs=tischXPositionen();
        if(i>=(int)xs.size()) return {TX+10.f, TISCH_Y+TISCH_H/2.f-KH/2.f};
        return {xs[i], TISCH_Y+TISCH_H/2.f-KH/2.f};
    }
    std::vector<float> botTischXPositionen() const {
        int n=(int)botTisch.size();
        if(n==0) return {};
        float bw=70.f;
        int trennAnz=0;
        for(int i=0;i<n-1;++i) if(i<(int)botTrennungen.size()&&botTrennungen[i]) trennAnz++;
        float avail=BTW-20.f;
        float normAvail=avail-trennAnz*TRENN_GAP;
        float ov=std::max(0.f,(n*bw-normAvail)/(std::max(1,n-1)));
        float step=bw-ov;
        float totalW=(n-1)*step+bw+trennAnz*TRENN_GAP;
        float sx=BTX+10.f+(avail-totalW)/2.f;
        std::vector<float> xs;
        float cx=sx;
        for(int i=0;i<n;++i){
            xs.push_back(cx);
            float ns=step;
            if(i<n-1&&i<(int)botTrennungen.size()&&botTrennungen[i]) ns+=TRENN_GAP;
            cx+=ns;
        }
        return xs;
    }
    sf::Vector2f botTischPos(int i, int n) const {
        if(n==0) return {BTX+10.f, TISCH_Y+TISCH_H/2.f-KH/2.f};
        auto xs=botTischXPositionen();
        if(i>=(int)xs.size()) return {BTX+10.f, TISCH_Y+TISCH_H/2.f-KH/2.f};
        return {xs[i], TISCH_Y+TISCH_H/2.f-KH/2.f};
    }

    sf::Vector2f handPos(int i) const {
        int n=(int)hand.size();
        if(n==0) return {HAND_X0,HAND_Y};
        float avail=HAND_MAXW;
        float ov=std::max(0.f,(n*HW-avail)/(std::max(1,n-1)));
        float step=HW-ov;
        float total=(n-1)*step+HW;
        float sx=HAND_X0+(avail-total)/2.f;
        return {sx+i*step, HAND_Y};
    }
    sf::Vector2f handPosHov(int i) const {
        sf::Vector2f p=handPos(i);
        if(handHoverIdx==i) p.y-=10.f;
        else if(handHoverIdx>=0){
            float dist=(float)std::abs(i-handHoverIdx);
            float push=std::max(0.f,16.f-dist*7.f);
            p.x+=(i<handHoverIdx?-1.f:1.f)*push;
        }
        return p;
    }
    int handBeiMaus(float x,float y) const {
        for(int i=(int)hand.size()-1;i>=0;--i)
            if(sf::FloatRect{handPosHov(i),{HW,HH}}.contains({x,y})) return i;
        return -1;
    }
    int tischBeiMaus(float x,float y) const {
        int n=(int)tisch.size();
        for(int i=n-1;i>=0;--i)
            if(sf::FloatRect{tischPos(i,n),{KW,KH}}.contains({x,y})) return i;
        return -1;
    }
    void rechtsklickTisch(float x, float y){
        if(rZug.spielerBereit||spielVorbei) return;
        int n=(int)tisch.size();
        if(n==0) return;
        int hi=tischBeiMaus(x,y);
        if(hi>=0&&hi<n-1){
            tisch[hi].trennung=!tisch[hi].trennung;
            return;
        }
        for(int i=0;i<n-1;++i){
            sf::Vector2f p=tischPos(i,n);
            sf::Vector2f pn=tischPos(i+1,n);
            float mitte=p.x+KW;
            float nextL=pn.x;
            if(x>mitte&&x<nextL+8.f&&y>TISCH_Y&&y<TISCH_Y+TISCH_H){
                tisch[i].trennung=!tisch[i].trennung;
                return;
            }
        }
    }

    sf::FloatRect confirmBox()    const { return {{5.f,5.f},{100.f,38.f}}; }
    sf::FloatRect neuesSpielBox() const { return {{5.f,48.f},{100.f,32.f}}; }
    sf::FloatRect tischRect()     const { return {{TX,TISCH_Y},{TW,TISCH_H}}; }
    sf::FloatRect deckAnsichtBox() const { return {{5.f,84.f},{100.f,26.f}}; }
    sf::FloatRect endContinueBox() const { return {{WIN_W/2.f-230.f, 560.f},{210.f,55.f}}; }
    sf::FloatRect endLeaveBox()    const { return {{WIN_W/2.f+20.f,  560.f},{210.f,55.f}}; }

    void mausMove(float x,float y){
        if(zeigeEndscreen){
            endContinueHov = endContinueBox().contains({x,y});
            endLeaveHov    = endLeaveBox().contains({x,y});
            return;
        }
        if(ziehen){ziehtPos={x,y};return;}
        handHoverIdx=-1; tischHoverIdx=-1;
        int hi=handBeiMaus(x,y);
        if(hi>=0) handHoverIdx=hi;
        for(int i=0;i<(int)hand.size();++i) hand[i].gehover=(i==hi);
        if(hi<0&&!rZug.spielerBereit){
            int ti=tischBeiMaus(x,y);
            if(ti>=0){
                bool dr=std::find(dieseRunde.begin(),dieseRunde.end(),ti)!=dieseRunde.end();
                if(dr) tischHoverIdx=ti;
            }
        }
        confirmHov=confirmBox().contains({x,y});
        deckAnsichtHov=deckAnsichtBox().contains({x,y});
    }

    void mausPress(float x,float y){
        if(zeigeEndscreen){
            if(endContinueBox().contains({x,y})) { willWeiter=true; return; }
            if(endLeaveBox().contains({x,y}))    { willLeave=true;  return; }
            return;
        }
        if(spielVorbei) return;
        if(neuesSpielBox().contains({x,y})){ starteSpiel(); return; }
        if(deckAnsichtBox().contains({x,y})){ deckAnsichtOffen=!deckAnsichtOffen; return; }
        if(deckAnsichtOffen && !deckAnsichtBox().contains({x,y})) deckAnsichtOffen=false;
        if(confirmBox().contains({x,y})){ onConfirm(); return; }
        if(rZug.spielerBereit) return;
        int ti=tischBeiMaus(x,y);
        if(handGesperrt&&ti<0) return;
        if(ti>=0){
            if(!rZug.spielerBereit){
                float abzug=tisch[ti].verdient;
                if(abzug>0.f && !tisch[ti].isSpezial()) rundenGeld=std::max(0.f,rundenGeld-abzug);
                ziehtElemIdx=tisch[ti].elemIdx;
                ziehtVomTisch=true; ziehtTischIdx=ti;
                ziehen=true; ziehtPos={x,y}; return;
            }
        }
        int hi=handBeiMaus(x,y);
        if(hi>=0){
            ziehtElemIdx=hand[hi].elemIdx;
            ziehtVomTisch=false; ziehtTischIdx=-1; ziehtHandIdx=hi;
            ziehen=true; ziehtPos={x,y};
        }
    }

    void rechtsPress(float x,float y){ rechtsklickTisch(x,y); }

    int einfuegeIndex(float x) const {
        int n = (int)tisch.size();
        if (n == 0) return 0;
        auto xs = tischXPositionen();
        for (int i = 0; i < n; ++i) {
            float mitte = xs[i] + KW * 0.5f;
            if (x < mitte) return i;
        }
        return n;
    }

    int einfuegeIndexHand(float x) const {
        int n = (int)hand.size();
        if(n == 0) return 0;
        for(int i = 0; i < n; ++i){
            float mitte = handPos(i).x + HW * 0.5f;
            if(x < mitte) return i;
        }
        return n;
    }

    void mausRelease(float x, float y){
        if(!ziehen) return;

        sf::FloatRect botTischRect({BTX,TISCH_Y},{BTW,TISCH_H});
        if(ziehtElemIdx==-1 && botTischRect.contains({x,y}) && !rZug.spielerBereit){
            int btn=(int)botTisch.size();
            int ziel=-1;
            auto bxs=botTischXPositionen();
            float bkw=70.f;
            for(int i=0;i<btn;++i){
                if(i<(int)bxs.size() && x>=bxs[i] && x<=bxs[i]+bkw){
                    if(botTisch[i] >= 0) { ziel=i; break; }
                }
            }
            if(ziel>=0){
                if(ziehtVomTisch && ziehtTischIdx>=0){
                    if(ziehtTischIdx>0) tisch[ziehtTischIdx-1].trennung=false;
                    std::vector<int> neu;
                    for(int idx:dieseRunde){ if(idx!=ziehtTischIdx) neu.push_back(idx>ziehtTischIdx?idx-1:idx); }
                    dieseRunde=neu;
                    tisch.erase(tisch.begin()+ziehtTischIdx);
                } else if(!ziehtVomTisch && ziehtHandIdx>=0){
                    hand.erase(hand.begin()+ziehtHandIdx);
                }
                elektronAufBotTisch.push_back(ziel);
                ziehen=false; ziehtElemIdx=-1; ziehtVomTisch=false; ziehtTischIdx=-1; ziehtHandIdx=-1;
                return;
            }
        }

        if(tischRect().contains({x,y})){
            int insertAt = einfuegeIndex(x);
            bool altBereitsGeschadet = false;
            if(!ziehtVomTisch && ziehtHandIdx >= 0 && ziehtHandIdx < (int)hand.size()){
                altBereitsGeschadet = hand[ziehtHandIdx].bereitsGeschadet;
            }
            if(ziehtVomTisch && ziehtTischIdx >= 0){
                int from = ziehtTischIdx;
                altBereitsGeschadet = tisch[from].bereitsGeschadet;
                if(from > 0) tisch[from-1].trennung = false;
                tisch.erase(tisch.begin() + from);
                std::vector<int> neu;
                for(int idx : dieseRunde){
                    if(idx == from) continue;
                    neu.push_back(idx > from ? idx - 1 : idx);
                }
                dieseRunde = neu;
                if(insertAt > from) insertAt--;
                if(insertAt < 0) insertAt = 0;
                if(insertAt > (int)tisch.size()) insertAt = (int)tisch.size();
            }

            TischKarte tk;
            tk.elemIdx = ziehtElemIdx;
            tk.eleks   = (ziehtElemIdx>=0) ? machEleks(ziehtElemIdx, KW*0.25f) : std::vector<Elektron>{};
            tk.bereitsGeschadet = altBereitsGeschadet;
            tisch.insert(tisch.begin() + insertAt, tk);

            for(auto& idx : dieseRunde) if(idx >= insertAt) idx++;
            dieseRunde.push_back(insertAt);

            auto inDieseRunde = [&](int idx) -> bool {
                return std::find(dieseRunde.begin(), dieseRunde.end(), idx) != dieseRunde.end();
            };
            if(insertAt > 0){
                tisch[insertAt-1].trennung = !inDieseRunde(insertAt-1);
            }
            if(insertAt < (int)tisch.size()-1){
                tisch[insertAt].trennung = !inDieseRunde(insertAt+1);
            }

            if(!ziehtVomTisch && ziehtHandIdx >= 0){
                int from = ziehtHandIdx;
                if(from < (int)hand.size()) hand.erase(hand.begin() + from);
            }
            ziehen=false; ziehtElemIdx=-1; ziehtVomTisch=false; ziehtTischIdx=-1; ziehtHandIdx=-1;
            sfx().play("karte_legen");

            // Spezial-Karten sofort aktivieren
            if(tk.isSaeure()){
                spielerStatus.typ=ReaktionsTyp::AETZEND; spielerStatus.rest=1.f; spielerStatus.staerke=30.f;
                sabotageMsg="SAEURE aktiviert! Naechste Reaktion aetzend!";
                sabotageTimer=2.f;
                sfx().play("elektrisch");
                tisch.erase(tisch.begin()+insertAt);
                std::vector<int> neu;
                for(int idx:dieseRunde){ if(idx!=insertAt) neu.push_back(idx>insertAt?idx-1:idx); }
                dieseRunde=neu;
            } else if(tk.isKatalysator()){
                katalysatorMult = upgradeKatalysatorX3 ? 3.f : 2.f;
                sabotageMsg="KATALYSATOR! Naechste Reaktion x"+std::to_string((int)katalysatorMult)+" Schaden!";
                sabotageTimer=2.f;
                sfx().play("edel");
                tisch.erase(tisch.begin()+insertAt);
                std::vector<int> neu;
                for(int idx:dieseRunde){ if(idx!=insertAt) neu.push_back(idx>insertAt?idx-1:idx); }
                dieseRunde=neu;
            } else if(tk.isSchild()){
                spielerSchild=true; spielerSchildStaerke+=25.f;
                sabotageMsg="SCHILD +25 aktiviert!";
                sabotageTimer=2.f;
                sfx().play("schild");
                tisch.erase(tisch.begin()+insertAt);
                std::vector<int> neu;
                for(int idx:dieseRunde){ if(idx!=insertAt) neu.push_back(idx>insertAt?idx-1:idx); }
                dieseRunde=neu;
            } else if(!tk.isSpezial() && elemente[tk.elemIdx].valenz==0){
                handGesperrt=true;
            }
            return;
        } else {
            int handInsert = einfuegeIndexHand(x);
            bool handBereitsGeschadet = false;
            if(ziehtVomTisch && ziehtTischIdx >= 0){
                int from = ziehtTischIdx;
                handBereitsGeschadet = tisch[from].bereitsGeschadet;
                if(from > 0) tisch[from-1].trennung = false;
                tisch.erase(tisch.begin() + from);
                std::vector<int> neu;
                for(int idx : dieseRunde){
                    if(idx == from) continue;
                    neu.push_back(idx > from ? idx - 1 : idx);
                }
                dieseRunde = neu;
            } else if(!ziehtVomTisch && ziehtHandIdx >= 0){
                int from = ziehtHandIdx;
                hand.erase(hand.begin() + from);
                if(handInsert > from) handInsert--;
                if(handInsert < 0) handInsert = 0;
                if(handInsert > (int)hand.size()) handInsert = (int)hand.size();
            }
            HandKarte zr; zr.elemIdx=ziehtElemIdx;
            zr.eleks=(ziehtElemIdx>=0)?machEleks(ziehtElemIdx,HW*0.25f):std::vector<Elektron>{};
            zr.bereitsGeschadet = handBereitsGeschadet;
            hand.insert(hand.begin() + handInsert, zr);
            sfx().play("karte_zurueck");
        }
        ziehen=false; ziehtElemIdx=-1; ziehtVomTisch=false; ziehtTischIdx=-1; ziehtHandIdx=-1;
    }

    void onConfirm(){
        if(pruefLaeuft||spielVorbei||rZug.spielerBereit||dieseRunde.empty()) return;
        sfx().play("confirm");
        handGesperrt=false;
        auto gruppen=extrahiereGruppen(tisch);
        std::vector<int> alleElems;
        for(auto& tk:tisch) if(!tk.isSpezial()) alleElems.push_back(tk.elemIdx);
        pruefFormel=formelAusSlots(alleElems);
        rZug.spielerBereit=true;
        rZug.spielerDieseSlots=dieseRunde;
        pruefLaeuft=true; pruefFertig=false;
        pruefFalscheIndizes.clear();
        // ── FIX: Typo "pruefe.." → "pruefe..."
        fbMsg="pruefe..."; fbTimer=99.f; fbOk=false;
        if(pruefThread.joinable()) pruefThread.join();
        std::vector<std::pair<std::vector<int>,std::vector<int>>> grpMitIdx;
        {
            std::vector<int> curElem, curIdx;
            for(int i=0;i<(int)tisch.size();++i){
                if(!tisch[i].isSpezial()){
                    curElem.push_back(tisch[i].elemIdx);
                    curIdx.push_back(i);
                }
                bool split=tisch[i].trennung||(i==(int)tisch.size()-1);
                if(split){
                    if(!curElem.empty()) grpMitIdx.push_back({curElem,curIdx});
                    curElem.clear(); curIdx.clear();
                }
            }
        }
        pruefThread=std::thread([this,grpMitIdx](){
            bool anyOk=false;
            std::vector<int> falsch;
            for(auto& [g,tidxs]:grpMitIdx){
                bool ok=false;
                if(g.size()==1){
                    ok=(elemente[g[0]].valenz==0);
                } else {
                    std::string f=formelAusGruppe(g);
                    ok=pubchemPruefen(f);
                }
                if(ok){ anyOk=true; }
                else { for(int ti:tidxs) falsch.push_back(ti); }
            }
            pruefFalscheIndizes=falsch;
            pruefErgebnis=(falsch.empty());
            pruefFertig=true;
        });
        pruefeAufloesung();
    }

    void botConfirm(){ rZug.botBereit=true; pruefeAufloesung(); }

    void pruefeAufloesung(){
        if(rZug.spielerBereit&&rZug.botBereit&&!aufloesungLaeuft)
            aufloesungLaeuft=true;
    }

    float berechneSpPunkte(){
        auto gruppen=extrahiereGruppen(tisch);
        float gesamt=0.f;
        int groessteAnz=0;
        for(auto& g:gruppen){
            int gesamtGruppeAnz = (int)g.size();
            groessteAnz=std::max(groessteAnz, gesamtGruppeAnz);
            std::vector<int> frisch;
            for(int tidx=0;tidx<(int)tisch.size();++tidx){
                if(tisch[tidx].isSpezial()) continue;
                for(int ei:g){
                    if(ei==tisch[tidx].elemIdx && !tisch[tidx].bereitsGeschadet){
                        frisch.push_back(ei); break;
                    }
                }
            }
            gesamt += frisch.empty() ? 0.f : gruppeWert(frisch);
        }
        spielerMultiplier = 1.f + groessteAnz*0.5f;
        return gesamt;
    }

    float berechneBotPunkte(){
        if(botTisch.empty()) return 0.f;
        std::vector<std::vector<int>> gruppen;
        std::vector<int> aktGruppe;
        for(int i=0;i<(int)botTisch.size();++i){
            if(botTisch[i]>=0) aktGruppe.push_back(botTisch[i]);
            bool trenn=(i<(int)botTrennungen.size()&&botTrennungen[i]);
            if(trenn||i==(int)botTisch.size()-1){
                if(!aktGruppe.empty()) gruppen.push_back(aktGruppe);
                aktGruppe.clear();
            }
        }
        float gesamt=0.f; int groessteAnz=0;
        for(auto& g:gruppen){
            if(g.size()==1&&elemente[g[0]].valenz==0){
                gesamt+=getWert(g[0]); continue;
            }
            if(g.size()<2) continue;
            gesamt+=gruppeWert(g);
            groessteAnz=std::max(groessteAnz,(int)g.size());
        }
        botMultiplier=1.f+groessteAnz*0.5f;
        return gesamt;
    }

    // ══════════════════════════════════════════════════════════
    //  NEU: Elektronen als Binde-Energie-Rework
    //  - Jede Verbindungsgruppe hat "Stärke" = Summe der Valenzen
    //  - Jedes Elektron reduziert die Stärkte um 1
    //  - Stärke <= 0 → gesamte Gruppe bricht auf
    //  - Elektronen sind wertvoll gegen starke Gruppen,
    //    nutzlos gegen Einzelkarten mit Valenz 0 (Edelgase)
    // ══════════════════════════════════════════════════════════
    void verarbeiteElektronen(){
        if(elektronAufBotTisch.empty()) return;

        // 1) Gruppiere den Bot-Tisch nach Trennungen
        std::vector<std::pair<int,int>> gruppen; // {startIdx, endIdx}
        int gs=0;
        for(int i=0;i<(int)botTisch.size();++i){
            bool trenn=(i<(int)botTrennungen.size()&&botTrennungen[i]);
            if(trenn||i==(int)botTisch.size()-1){
                // Nur Gruppen mit >= 1 Element-Karte (keine Spezial-Karten zählen)
                bool hatElement=false;
                for(int k=gs;k<=i;++k) if(botTisch[k]>=0){hatElement=true;break;}
                if(hatElement) gruppen.push_back({gs,i});
                gs=i+1;
            }
        }
        if(gruppen.empty()){
            elektronAufBotTisch.clear();
            return;
        }

        // 2) Zähle Elektronen pro Gruppen-Index (nicht pro Slot)
        //    Elektron auf Slot X → gehört zur Gruppe die Slot X enthält
        int gesamtElektronen = 0;
        std::map<int,int> eProGruppe; // gruppen-index → anzahl elektronen
        for(int idx : elektronAufBotTisch){
            if(idx<0 || idx>=(int)botTisch.size()) continue;
            if(botTisch[idx]<0) continue; // Spezial-Karte ignorieren
            gesamtElektronen++;
            // Finde welche Gruppe diesen Slot enthält
            for(int g=0;g<(int)gruppen.size();++g){
                if(idx>=gruppen[g].first && idx<=gruppen[g].second){
                    eProGruppe[g]++;
                    break;
                }
            }
        }
        if(gesamtElektronen==0){
            elektronAufBotTisch.clear();
            return;
        }

        // 3) Berechne Gruppen-Stärke (= Summe der Valenzen aller Element-Karten)
        struct GruppeInfo {
            int gruppeIdx=0;
            int startIdx=0, endIdx=0;
            int staerke=0;       // Summe Valenzen
            int kartenAnzahl=0;  // Anzahl Element-Karten
            std::vector<int> slots;
        };
        std::vector<GruppeInfo> infos;
        for(int g=0;g<(int)gruppen.size();++g){
            GruppeInfo info;
            info.gruppeIdx=g;
            info.startIdx=gruppen[g].first;
            info.endIdx=gruppen[g].second;
            for(int k=info.startIdx;k<=info.endIdx;++k){
                if(botTisch[k]>=0){
                    info.staerke+=elemente[botTisch[k]].valenz;
                    info.kartenAnzahl++;
                    info.slots.push_back(k);
                }
            }
            infos.push_back(info);
        }

        // 4) Elektronen auf Gruppen verteilen → Stärke reduzieren
        //    Pro Gruppe: neueStärke = staerke - elektronenAufGruppe
        //    Wenn neueStärke <= 0 UND kartenAnzahl >= 2 → Gruppe bricht!
        //    Einzelkarten (kartenAnzahl==1) mit valenz==0 (Edelgas) sind immun.
        //    Einzelkarten mit valenz > 0: Elektron reduziert, aber bei 0 bricht sie NICHT
        //    (denn eine einzelne Karte hat keine "Verbindung" die aufbrechen kann).
        std::set<int> aufgebrocheneSlots;
        std::string msg;
        int elektronVerbraucht = 0;

        for(auto& info : infos){
            int eAnzahl = eProGruppe.count(info.gruppeIdx) ? eProGruppe[info.gruppeIdx] : 0;
            if(eAnzahl==0) continue;

            int neueStaerke = info.staerke - eAnzahl;
            elektronVerbraucht += std::min(eAnzahl, info.staerke);

            // Gruppe bricht nur wenn:
            // - Mindestens 2 Karten (echte Verbindung)
            // - neueStärke <= 0
            if(info.kartenAnzahl >= 2 && neueStaerke <= 0){
                for(int slot : info.slots) aufgebrocheneSlots.insert(slot);
                int symboleGezeigt = std::min((int)info.slots.size(), 3);
                std::string syms;
                for(int i=0;i<symboleGezeigt;++i)
                    syms += elemente[botTisch[info.slots[i]]].sym + " ";
                msg += " ["+syms+"Bindekraft "+std::to_string(info.staerke)+" → "+std::to_string(neueStaerke)+": AUFGE BROCHEN!]";
            }else if(info.kartenAnzahl >= 2){
                // Gruppe geschwächt aber nicht zerstört
                std::string syms = elemente[botTisch[info.slots[0]]].sym;
                msg += " ["+syms+" Bindekraft "+std::to_string(info.staerke)+" → "+std::to_string(neueStaerke)+"]";
            } else {
                // Einzelkarte -> Elektronen prallen ab (nutzlos)
                std::string sym = elemente[botTisch[info.slots[0]]].sym;
                if(elemente[botTisch[info.slots[0]]].valenz == 0){
                    msg += " ["+sym+" Edelgas -> Elektronen wirkungslos!]";
                } else {
                    msg += " ["+sym+" einzeln -> Elektronen wirkungslos!]";
                }
            }
        }

        // 5) Aufgebrochene Gruppen entfernen (rückwärts sortiert)
        if(!aufgebrocheneSlots.empty()){
            std::vector<int> zuLoeschen(aufgebrocheneSlots.begin(), aufgebrocheneSlots.end());
            std::sort(zuLoeschen.rbegin(), zuLoeschen.rend());
            int anzahlZerstoert = (int)aufgebrocheneSlots.size();
            for(int idx : zuLoeschen){
                if(idx<(int)botTisch.size()){
                    botHand.push_back(botTisch[idx]);
                    botTisch.erase(botTisch.begin()+idx);
                    if(idx<(int)botTrennungen.size())
                        botTrennungen.erase(botTrennungen.begin()+idx);
                    std::vector<int> neu;
                    for(int k : botDieseRunde)
                        if(k!=idx) neu.push_back(k>idx?k-1:k);
                    botDieseRunde = neu;
                }
            }
            // Bonus skaliert mit Anzahl der zerstörten Karten + Gruppen-Stärke
            float bonus = (float)anzahlZerstoert * 15.f;
            rundenGeld += bonus;
            sabotageMsg = "ELEKTROLYSE!"+msg+"  +"+std::to_string((int)bonus)+"$";
            sabotageTimer = 3.f;
            sfx().play("elektrisch");
        } else if(gesamtElektronen > 0){
            // Elektronen hatten keinen Durchschlag
            sabotageMsg = "ELEKTROLYSE:"+msg;
            sabotageTimer = 2.f;
            sfx().play("elektrisch");
        }

        // 6) Unverbrauchte Elektronen zurück auf die Hand
        int nichtVerbraucht = gesamtElektronen - elektronVerbraucht;
        for(int k=0;k<nichtVerbraucht;++k){
            HandKarte he; he.elemIdx=-1; hand.push_back(he);
        }
        elektronAufBotTisch.clear();
    }

    // ══════════════════════════════════════════════════════════
    //  NEU: loeseRundeAuf() aufgeteilt in Hilfsmethoden
    // ══════════════════════════════════════════════════════════

    // Berechnet Basisschaden: diff * katalysator, wendet Schild ab
    // Gibt den netto Schaden zurück. Schild-Stärken werden in-place reduziert.
    struct SchadenErgebnis {
        float schaden = 0.f;
        bool  amSpieler = false;
        std::string schildMsg;
    };

    SchadenErgebnis berechneSchadenNachSchild(float diff,
        ReaktionsTyp spielerTyp, ReaktionsTyp botTyp2,
        float sMult, float bMult,
        std::string& sMsg, std::string& bMsg)
    {
        SchadenErgebnis er;
        if(diff > 0.f){
            er.amSpieler = false;
            er.schaden = diff * sMult;
            if(spielerTyp==ReaktionsTyp::AETZEND && botSchild){
                er.schaden+=botSchildStaerke;
                bMsg+=" [Schild zerfr!]";
                botSchildStaerke=0.f; botSchild=false;
            } else if(botSchild){
                float ab=std::min(er.schaden,botSchildStaerke);
                er.schaden-=ab;
                bMsg+=" [Schild -"+std::to_string((int)ab)+"]";
                botSchildStaerke=std::max(0.f,botSchildStaerke-ab);
                if(botSchildStaerke<=0.f) botSchild=false;
            }
        } else if(diff < 0.f){
            er.amSpieler = true;
            er.schaden = (-diff) * bMult;
            if(botTyp2==ReaktionsTyp::AETZEND && spielerSchild){
                er.schaden+=spielerSchildStaerke;
                sMsg+=" [Schild zerfr!]";
                spielerSchildStaerke=0.f; spielerSchild=false;
            } else if(spielerSchild){
                float ab=std::min(er.schaden,spielerSchildStaerke);
                er.schaden-=ab;
                sMsg+=" [Schild -"+std::to_string((int)ab)+"]";
                spielerSchildStaerke=std::max(0.f,spielerSchildStaerke-ab);
                if(spielerSchildStaerke<=0.f) spielerSchild=false;
            }
        }
        er.schaden = std::max(0.f, er.schaden);
        return er;
    }

    // Wendet Reaktionstyp-Effekte an und modifiziert schaden in-place
    void wendeReaktionsEffekte(float& schaden, ReaktionsTyp typ,
        bool amSpieler, std::string& sMsg, std::string& bMsg)
    {
        switch(typ){
            case ReaktionsTyp::EXPLOSIV:{
                float mult = upgradeExplosivBoost ? 2.1f : 1.8f;
                schaden *= mult;
                if(!amSpieler) sMsg+=" [BOOM x"+std::to_string(mult).substr(0,3)+"]";
                break;
            }
            case ReaktionsTyp::ELEKTRISCH:
                if(!amSpieler){
                    botStatus.typ=ReaktionsTyp::ELEKTRISCH; botStatus.rest=1.f; botStatus.staerke=schaden;
                    sMsg+=" [ELEKT.]";
                } else {
                    spielerStatus.typ=ReaktionsTyp::ELEKTRISCH; spielerStatus.rest=1.f; spielerStatus.staerke=schaden;
                }
                break;
            case ReaktionsTyp::TOXISCH:{
                int dotRunden = upgradeGiftDot ? 4 : 3;
                if(!amSpieler){
                    botStatus.typ=ReaktionsTyp::TOXISCH; botStatus.rest=(float)dotRunden; botStatus.staerke=schaden*0.4f;
                    sMsg+=" [TOXISCH]";
                } else {
                    spielerStatus.typ=ReaktionsTyp::TOXISCH; spielerStatus.rest=3.f; spielerStatus.staerke=schaden*0.4f;
                }
                schaden*=0.5f;
                break;
            }
            case ReaktionsTyp::MAGNETISCH:{
                int steal = upgradeMagnet2 ? 2 : 1;
                if(!amSpieler){
                    for(int s=0;s<steal&&!botHand.empty();++s){
                        std::uniform_int_distribution<int> ri(0,(int)botHand.size()-1);
                        int idx=ri(rng);
                        HandKarte hk; hk.elemIdx=botHand[idx];
                        if(hk.elemIdx>=0) hk.eleks=machEleks(hk.elemIdx,HW*0.25f);
                        hand.push_back(hk);
                        botHand.erase(botHand.begin()+idx);
                    }
                    sMsg+=" [MAGNET: "+std::to_string(steal)+" Karte(n) gestohlen!]";
                }
                break;
            }
            case ReaktionsTyp::KATALYTISCH:
                katalysatorMult = upgradeKatalysatorX3 ? 3.f : 2.f;
                schaden*=0.5f;
                if(!amSpieler) sMsg+=" [KATALYS: x"+std::to_string((int)katalysatorMult)+" naechste Runde]";
                break;
            case ReaktionsTyp::STRAHLEND:
                // beide nehmen Schaden
                if(!amSpieler){
                    spielerHP=std::max(0.f,spielerHP-schaden*0.3f);
                    sMsg+=" [STRAHLUNG]";
                } else {
                    botHP=std::max(0.f,botHP-schaden*0.3f);
                }
                spielerStatus.typ=ReaktionsTyp::STRAHLEND; spielerStatus.rest=3.f; spielerStatus.staerke=schaden*0.1f;
                botStatus.typ=ReaktionsTyp::STRAHLEND; botStatus.rest=3.f; botStatus.staerke=schaden*0.1f;
                break;
            case ReaktionsTyp::EDEL:
                rundenGeld+=schaden*0.5f;
                schaden=0.f;
                if(!amSpieler) sMsg+=" [EDEL: +Geld]";
                break;
            default: break;
        }
    }

    // DoT-Ticks für beide Seiten
    void wendeDoT(std::string& sMsg, std::string& bMsg){
        if(spielerStatus.typ==ReaktionsTyp::TOXISCH && spielerStatus.rest>0.f){
            spielerHP=std::max(0.f,spielerHP-spielerStatus.staerke);
            spielerStatus.rest-=1.f;
            sMsg+=" [DoT -"+std::to_string((int)spielerStatus.staerke)+"]";
        }
        if(botStatus.typ==ReaktionsTyp::TOXISCH && botStatus.rest>0.f){
            botHP=std::max(0.f,botHP-botStatus.staerke);
            botStatus.rest-=1.f;
            bMsg+=" [DoT -"+std::to_string((int)botStatus.staerke)+"]";
        }
        if(spielerStatus.typ==ReaktionsTyp::STRAHLEND && spielerStatus.rest>0.f){
            spielerHP=std::max(0.f,spielerHP-spielerStatus.staerke);
            spielerStatus.rest-=1.f;
        }
        if(botStatus.typ==ReaktionsTyp::STRAHLEND && botStatus.rest>0.f){
            botHP=std::max(0.f,botHP-botStatus.staerke);
            botStatus.rest-=1.f;
        }
    }

    // Erstellt Verbindungs-Flashes für frische Tisch-Karten
    void erstelleVerbFlashes(ReaktionsTyp typ){
        verbindungsFlashes.clear();
        sf::Color fc = (typ!=ReaktionsTyp::KEINER)
            ? reaktionsFarbe(typ) : sf::Color{80,255,120};
        for(int i:dieseRunde){
            if(i<(int)tisch.size()&&!tisch[i].isSpezial())
                verbindungsFlashes.push_back({i, fc, 0.9f, 0.9f});
        }
    }

    // Erstellt Boost-Flash-Labels über passenden Hand-Karten
    void erstelleBoostFlashes(ReaktionsTyp typ){
        boostFlashes.clear();
        if(typ==ReaktionsTyp::EXPLOSIV){
            for(int i=0;i<(int)hand.size();++i){
                if(hand[i].isSpezial()) continue;
                const std::string& s=elemente[hand[i].elemIdx].sym;
                if(s=="H"||s=="Na"||s=="K"||s=="Li"||s=="Rb"||s=="Cs"){
                    boostFlashes.push_back({i,"+BOOM",sf::Color{255,120,20},1.2f});
                }
            }
        } else if(typ==ReaktionsTyp::ELEKTRISCH){
            for(int i=0;i<(int)hand.size();++i){
                if(hand[i].isSpezial()) continue;
                const std::string& s=elemente[hand[i].elemIdx].sym;
                if(s=="Cu"||s=="Ag"||s=="Fe"||s=="Al"||s=="Zn"||s=="Ni"||s=="Co"){
                    boostFlashes.push_back({i,"+LEIT",sf::Color{80,180,255},1.2f});
                }
            }
        } else if(typ==ReaktionsTyp::KATALYTISCH){
            for(int i=0;i<(int)hand.size();++i){
                if(hand[i].isSpezial()) continue;
                const std::string& s=elemente[hand[i].elemIdx].sym;
                if(s=="Pt"||s=="Pd"||s=="Rh"||s=="Mn"||s=="V"){
                    boostFlashes.push_back({i,"+KAT",sf::Color{255,160,80},1.2f});
                }
            }
        }
    }

    // Bestimmt den stärksten Reaktionstyp für Spieler- und Bot-Tisch
    std::pair<ReaktionsTyp,ReaktionsTyp> bestimmeReaktionsTypen(bool sOk, bool bOk){
        ReaktionsTyp sTyp=ReaktionsTyp::KEINER, bTyp=ReaktionsTyp::KEINER;
        if(sOk){
            auto grp=extrahiereGruppen(tisch);
            for(auto& g:grp){
                auto t=klassifiziereReaktion(g);
                if(t!=ReaktionsTyp::KEINER) sTyp=t;
            }
        }
        if(bOk){
            std::vector<std::vector<int>> bGrp;
            std::vector<int> ak;
            for(int i=0;i<(int)botTisch.size();++i){
                if(botTisch[i]>=0) ak.push_back(botTisch[i]);
                bool tr=(i<(int)botTrennungen.size()&&botTrennungen[i]);
                if(tr||i==(int)botTisch.size()-1){ if(!ak.empty()) bGrp.push_back(ak); ak.clear(); }
            }
            for(auto& g:bGrp){
                auto t=klassifiziereReaktion(g);
                if(t!=ReaktionsTyp::KEINER) bTyp=t;
            }
        }
        return {sTyp, bTyp};
    }

    // ── Hauptmethode: orchestriert alle Teilschritte ──
    void loeseRundeAuf(){
        aufloesungLaeuft=false;
        botTischSichtbar=true;
        verarbeiteElektronen();

        bool sOk=pruefErgebnis;
        pruefLaeuft=false; pruefFertig=false;
        bool bOk=botZug?(bool)botZug->ergebnis:false;

        RundenErgebnis re;
        std::string sMsg, bMsg;
        float spielerPkt=0.f, botPkt=0.f;
        std::string reaktText;

        // ── Spieler Punkte ──
        if(sOk){
            float basisPkt = berechneSpPunkte();
            letzterMult = spielerMultiplier;

            int kette=0;
            for(auto& tk:tisch)
                if(!tk.isSpezial() && !tk.bereitsGeschadet && spielerLetzteElems.count(elemente[tk.elemIdx].sym)) kette++;
            float kettenGeld = kette * (upgradeKettenbonus ? 15.f : 5.f);
            if(kette>0) sMsg="[Kette x"+std::to_string(kette)+" +"+std::to_string((int)kettenGeld)+"$] ";

            spielerPkt = basisPkt * spielerMultiplier + kettenGeld;
            rundenGeld += basisPkt + kettenGeld;
            re.spielerPkt = spielerPkt;
            sMsg+="Du: +"+std::to_string((int)spielerPkt)+"$";

            for(auto& tk:tisch){
                if(tk.isSpezial()) continue;
                if(!tk.bereitsGeschadet && elemente[tk.elemIdx].valenz==0){
                    spielerSchild=true;
                    spielerSchildStaerke+=getWert(tk.elemIdx)*2.f;
                    sMsg+=" [Schild "+std::to_string((int)spielerSchildStaerke)+"]";
                }
            }

            spielerLetzteElems.clear();
            for(auto& tk:tisch) if(!tk.isSpezial()) spielerLetzteElems.insert(elemente[tk.elemIdx].sym);

            // ── Alle Karten auf Tisch in Ablage-Stapel ──
            for(auto& tk:tisch) ablageStapel.push_back(tk.elemIdx);
            tisch.clear();
            dieseRunde.clear();

            {
                auto grp=extrahiereGruppen(tisch);
                int tidx=0;
                for(auto& g:grp){
                    float gw=gruppeWert(g);
                    float pc=g.empty()?0.f:gw/(float)g.size();
                    for(int k=0;k<(int)g.size();++k){ if(tidx<(int)tisch.size()) tisch[tidx].verdient=pc; tidx++; }
                }
            }
        } else {
            std::vector<int> falsch=pruefFalscheIndizes;
            std::sort(falsch.rbegin(),falsch.rend());
            
            // ── Falsche Karten zurück in Hand, richtige zu Ablage ──
            for(int idx:falsch){
                if(idx<(int)tisch.size()){
                    if((int)hand.size()<HAND_LIMIT){
                        HandKarte zr; zr.elemIdx=tisch[idx].elemIdx;
                        if(!tisch[idx].isSpezial()) zr.eleks=machEleks(tisch[idx].elemIdx,HW*0.25f);
                        hand.push_back(zr);
                    }
                }
            }
            
            // ── Richtige Karten (nicht in falsch) zu Ablage ──
            std::set<int> falschSet(falsch.begin(),falsch.end());
            std::vector<int> neuDieseRunde;
            for(int idx:dieseRunde){
                if(falschSet.count(idx)) {
                    continue;
                } else {
                    // Richtige Karte zu Ablage
                    if(idx<(int)tisch.size()) ablageStapel.push_back(tisch[idx].elemIdx);
                }
                int shift=0; for(int f:falsch) if(f<idx) shift++;
                neuDieseRunde.push_back(idx-shift);
            }
            
            // ── Falsche Karten aus Tisch entfernen ──
            for(int idx:falsch){
                if(idx<(int)tisch.size()){
                    tisch.erase(tisch.begin()+idx);
                }
            }
            
            dieseRunde=neuDieseRunde;
            sMsg=falsch.empty()?"Du: ok":"Du: "+std::to_string(falsch.size())+" falsch";
        }

        // ── Bot Punkte ──
        if(bOk){
            botPkt=berechneBotPunkte();
            botGesamtPunkte+=botPkt;
            re.botPkt=botPkt;

            for(int e:botTisch){
                if(e>=0 && elemente[e].valenz==0){
                    botSchild=true;
                    botSchildStaerke+=getWert(e)*2.f;
                }
            }
            botLetzteElems.clear();
            for(int e:botTisch) if(e>=0) botLetzteElems.insert(elemente[e].sym);

            // ── Alle Bot-Karten auf Tisch in Ablage-Stapel ──
            for(int e:botTisch) if(e>=0) botAblageStapel.push_back(e);
            botTisch.clear();
            botDieseRunde.clear(); botTrennungen.clear();
            if(botZug) botZug.reset();
            
            bMsg=" Bot: +"+std::to_string((int)botPkt)+"$";
        } else {
            bMsg=" Bot: falsch";
            std::vector<int> s=botDieseRunde; std::sort(s.rbegin(),s.rend());
            
            // ── Falsche Bot-Karten zu Ablage ──
            for(int idx:s) if(idx<(int)botTisch.size()){
                if(botTisch[idx]>=0) botAblageStapel.push_back(botTisch[idx]);
                botTisch.erase(botTisch.begin()+idx);
                if(idx<(int)botTrennungen.size()) botTrennungen.erase(botTrennungen.begin()+idx);
            }
            
            botDieseRunde.clear();
            if(botZug) botZug.reset();
        }

        // ── Reaktionsbonus ──
        if(sOk && !botTisch.empty()){
            std::set<std::string> spielerSyms, botSyms;
            for(auto& tk:tisch) if(!tk.isSpezial()&&!tk.bereitsGeschadet) spielerSyms.insert(elemente[tk.elemIdx].sym);
            for(int e:botTisch) if(e>=0) botSyms.insert(elemente[e].sym);
            int treffer=0;
            for(auto& s:spielerSyms) if(botSyms.count(s)) treffer++;
            if(treffer>0){
                float bonus=treffer*8.f;
                rundenGeld+=bonus;
                spielerPkt+=bonus;
                reaktText=" REAKTION +"+std::to_string((int)bonus)+"$!";
                reaktionMsg=reaktText;
                reaktionTimer=2.5f;
            }
        }

        // ── Reaktionstypen bestimmen ──
        auto [spielerReaktTyp, botReaktTyp] = bestimmeReaktionsTypen(sOk, bOk);

        if(spielerReaktTyp!=ReaktionsTyp::KEINER){
            reaktionMsg=reaktionsName(spielerReaktTyp)+"!";
            reaktionsHistory.push_back({spielerReaktTyp, runde});
            if((int)reaktionsHistory.size()>6) reaktionsHistory.erase(reaktionsHistory.begin());
        }
        reaktionTimer=2.5f;

        // ── Verbindungs-Animation ──
        if(sOk) erstelleVerbFlashes(spielerReaktTyp);

        // ── Boost-Flashes ──
        erstelleBoostFlashes(spielerReaktTyp);

        // ── Multiplier berechnen ──
        float sMult = katalysatorMult;
        float bMult = botKatalysator ? 2.f : 1.f;
        katalysatorMult=1.f; botKatalysator=false;

        // Explosiv-Boost: H, Na, K, Li auf der Hand
        if(spielerReaktTyp==ReaktionsTyp::EXPLOSIV){
            for(auto& hk:hand) if(!hk.isSpezial()){
                const std::string& s=elemente[hk.elemIdx].sym;
                if(s=="H"||s=="Na"||s=="K"||s=="Li"||s=="Rb"||s=="Cs") sMult+=0.15f;
            }
        }

        if(spielerStatus.typ==ReaktionsTyp::ELEKTRISCH && spielerStatus.rest>0.f) sMult*=0.5f;
        if(botStatus.typ  ==ReaktionsTyp::ELEKTRISCH && botStatus.rest  >0.f) bMult*=0.5f;

        // ── Schaden berechnen & anwenden ──
        if(sOk || bOk){
            float diff = spielerPkt - botPkt;
            auto er = berechneSchadenNachSchild(diff, spielerReaktTyp, botReaktTyp,
                                                 sMult, bMult, sMsg, bMsg);

            if(std::abs(diff) > 0.001f){
                ReaktionsTyp aktTyp = er.amSpieler ? botReaktTyp : spielerReaktTyp;
                wendeReaktionsEffekte(er.schaden, aktTyp, er.amSpieler, sMsg, bMsg);

                if(!er.amSpieler){
                    botHP=std::max(0.f, botHP-er.schaden);
                    schadensMsg="Bot -"+std::to_string((int)er.schaden)+" HP";
                    if(spielerReaktTyp!=ReaktionsTyp::KEINER){
                        schadensMsg+=" ("+reaktionsName(spielerReaktTyp)+")";
                        sfx().playReaktion((int)spielerReaktTyp);
                    } else {
                        sfx().play("treffer");
                    }
                    schadensAmSpieler=false; schadensTimer=2.5f;
                } else {
                    spielerHP=std::max(0.f, spielerHP-er.schaden);
                    schadensMsg="Du -"+std::to_string((int)er.schaden)+" HP";
                    if(botReaktTyp!=ReaktionsTyp::KEINER)
                        schadensMsg+=" ("+reaktionsName(botReaktTyp)+")";
                    sfx().play("schaden");
                    schadensAmSpieler=true; schadensTimer=2.5f;
                }
                for(auto& tk:tisch) if(!tk.isSpezial()&&!tk.bereitsGeschadet) tk.bereitsGeschadet=true;
            }
        }

        // ── DoT-Effekte ──
        wendeDoT(sMsg, bMsg);

        fbOk=sOk;
        fbMsg=sMsg+" |"+bMsg+reaktText;
        fbTimer=3.f;
        verlauf.push_back(re);

        // ── Spielende ──
        if(spielerHP<=0.f || botHP<=0.f){
            spielVorbei=true; zeigeEndscreen=false; endscreenDelay=2.5f;
            spielerGewann=(spielerHP>botHP)||(spielerHP==botHP&&rundenGeld>=botGesamtPunkte);
            if(spielerGewann){
                sfx().play("sieg");
                float gewinn = rundenGeld * letzterMult;
                dauerGeld += gewinn;
                persistentMoney = dauerGeld;
                fbMsg="Bot besiegt!  "+std::to_string((int)rundenGeld)+"$ x"+
                    std::to_string(letzterMult).substr(0,4)+" = +"+
                    std::to_string((int)gewinn)+"$  Bank: "+std::to_string((int)dauerGeld)+"$";
            } else {
                sfx().play("niederlage");
                persistentMoney = dauerGeld;
                fbMsg="Besiegt! "+std::to_string((int)rundenGeld)+"$ verloren. Bank: "+std::to_string((int)dauerGeld)+"$";
            }
            fbTimer=99.f;
        } else {
            starteNaechsteRunde();
            // ── Comeback-Mechanik: unter 20 HP → Gratis-Startkarte ──
            if(!comebackGenutzt && spielerHP < 20.f && spielerHP > 0.f){
                comebackGenutzt = true;
                // Zufälliges wertvolles Element (Wert > 8) als Gratis-Karte
                std::vector<int> gute;
                for(int i=0;i<(int)elemWert.size();++i)
                    if(elemWert[i]>8.f) gute.push_back(i);
                if(!gute.empty()){
                    std::uniform_int_distribution<int> ri(0,(int)gute.size()-1);
                    int idx = gute[ri(rng)];
                    HandKarte hk; hk.elemIdx=idx; hk.eleks=machEleks(idx,HW*0.25f);
                    hand.push_back(hk);
                    sabotageMsg = "COMEBACK! Gratis-Karte: "+elemente[idx].sym+" ("+elemente[idx].name+")";
                    sabotageTimer = 3.5f;
                    sfx().play("schild");
                }
            }
        }
        rZug={};
    }

    // Whitelist + Bot-Logik: identisch zum Original
    static bool inWhitelist(const std::string& f){
        static const std::set<std::string> wl = {
            "ClH","BrH","FH","HI","ClLi","ClNa","ClK","ClRb","ClCs",
            "BrLi","BrNa","BrK","BrRb","BrCs","FLi","FNa","FK","FRb","FCs",
            "ILi","INa","IK","IRb","ICs","AgCl","AgBr","AgI","AgF",
            "CuCl","CuBr","CuI","CuF","MgO","CaO","BaO","SrO","BeO",
            "MgS","CaS","BaS","SrS","FeO","NiO","CoO","MnO","ZnO","CuO",
            "H2O","H2S","H2Se","H2Te","SO2","SO3","SeO2","AlN","GaN","InN","BN",
            "AlP","GaP","InP","BP","AlAs","GaAs","InAs","SiC","SiN",
            "CO","CO2","CS2","SiO2","N2O","NO","NO2","N2O3","N2O4","N2O5",
            "P4O10","P2O5","P4O6","Na2O","K2O","Li2O","Rb2O","Cs2O",
            "Na2S","K2S","Li2S","Na2Se","K2Se","Ag2O","Ag2S","Cu2O","Cu2S",
            "NH3","PH3","AsH3","NF3","NCl3","NBr3","NI3","PF3","PCl3","PBr3","PI3",
            "BF3","BCl3","BBr3","BI3","AlF3","AlCl3","AlBr3","AlI3",
            "GaF3","GaCl3","GaBr3","GaI3","CH4","SiH4","GeH4","SnH4",
            "CF4","CCl4","CBr4","CI4","SiF4","SiCl4","SiBr4","SiI4",
            "TiCl4","SnCl4","PbCl4","FeS","Fe2O3","Fe3O4","FeCl2","FeCl3",
            "CuCl2","CuSO4","ZnCl2","ZnS","MnO2","CrO3","Cr2O3",
            "NaOH","KOH","Ca(OH)2","HCN","H2CO3","HNO3","H2SO4","H3PO4",
        };
        return wl.count(f)>0;
    }

    static std::string botBaueFormel(int idxA, int idxB){
        int va = elemente[idxA].valenz;
        int vb = elemente[idxB].valenz;
        if(va==0||vb==0) return "";
        int g=va,r=vb;
        while(r){int t=r;r=g%r;g=t;}
        int lcm=(va/g)*vb;
        int na=lcm/va, nb=lcm/vb;
        std::string f = elemente[idxA].sym;
        if(na>1) f+=std::to_string(na);
        f += elemente[idxB].sym;
        if(nb>1) f+=std::to_string(nb);
        return f;
    }

    std::vector<int> botFindeBeste(const std::vector<int>& hand2, std::vector<bool>& verwendet){
        int n=(int)hand2.size();
        for(int i=0;i<n;++i){
            if(verwendet[i]||hand2[i]<0||elemente[hand2[i]].valenz==0) continue;
            for(int j=i+1;j<n;++j){
                if(verwendet[j]||hand2[j]<0||elemente[hand2[j]].valenz==0) continue;
                std::string f1=botBaueFormel(hand2[i],hand2[j]);
                std::string f2=botBaueFormel(hand2[j],hand2[i]);
                if(inWhitelist(f1)||inWhitelist(f2)){
                    // Boss bevorzugt explosive Reaktionen
                    if(botTyp==1){
                        std::vector<int> g={hand2[i],hand2[j]};
                        auto rt=klassifiziereReaktion(g);
                        if(rt==ReaktionsTyp::EXPLOSIV||rt==ReaktionsTyp::AETZEND)
                            return {i,j};
                    }
                    return {i,j};
                }
            }
        }
        for(int i=0;i<n;++i){
            if(verwendet[i]||hand2[i]<0||elemente[hand2[i]].valenz==0) continue;
            int vi=elemente[hand2[i]].valenz;
            for(int j=i+1;j<n;++j){
                if(verwendet[j]||hand2[j]<0||elemente[hand2[j]].valenz==0) continue;
                if(vi+elemente[hand2[j]].valenz==8) return {i,j};
            }
        }
        for(int i=0;i<n;++i){
            if(verwendet[i]||hand2[i]<0||elemente[hand2[i]].valenz==0) continue;
            int vi=elemente[hand2[i]].valenz;
            for(int j=i+1;j<n;++j){
                if(verwendet[j]||hand2[j]<0||elemente[hand2[j]].valenz==0) continue;
                int vj=elemente[hand2[j]].valenz;
                for(int k=j+1;k<n;++k){
                    if(verwendet[k]||hand2[k]<0||elemente[hand2[k]].valenz==0) continue;
                    if(vi+vj+elemente[hand2[k]].valenz==8) return {i,j,k};
                }
            }
        }
        for(int i=0;i<n;++i){
            if(verwendet[i]||hand2[i]<0||elemente[hand2[i]].valenz==0) continue;
            int vi=elemente[hand2[i]].valenz;
            for(int j=i+1;j<n;++j){
                if(verwendet[j]||hand2[j]<0||elemente[hand2[j]].valenz==0) continue;
                if(vi+elemente[hand2[j]].valenz==6) return {i,j};
            }
        }
        for(int i=0;i<n;++i){
            if(verwendet[i]||hand2[i]<0||elemente[hand2[i]].valenz==0) continue;
            int vi=elemente[hand2[i]].valenz;
            for(int j=i+1;j<n;++j){
                if(verwendet[j]||hand2[j]<0||elemente[hand2[j]].valenz==0) continue;
                if(vi+elemente[hand2[j]].valenz==4) return {i,j};
            }
        }
        return {};
    }

    void botMacheZug(){
        botDenkt=false;
        if(botZug&&botZug->laeuft) return;
        std::uniform_real_distribution<float> fd(0.f,1.f);
        // Boss macht weniger Fehler (5% statt 10%)
        float fehlerChance = (botTyp==1) ? 0.05f : 0.10f;
        bool fehler=(fd(rng)<fehlerChance);

        std::vector<int> edelgase;
        std::vector<int> normale;
        for(int i=0;i<(int)botHand.size();++i){
            if(botHand[i]<0) continue;
            if(elemente[botHand[i]].valenz==0) edelgase.push_back(i);
            else normale.push_back(i);
        }

        std::vector<bool> verwendet((int)normale.size(), false);
        std::vector<std::vector<int>> gruppen;

        for(int versuch=0; versuch<2; ++versuch){
            std::vector<int> teilHand;
            std::vector<int> teilZuNormale;
            for(int i=0;i<(int)normale.size();++i){
                if(!verwendet[i]){
                    teilZuNormale.push_back(i);
                    teilHand.push_back(botHand[normale[i]]);
                }
            }
            std::vector<bool> teilVerw((int)teilHand.size(),false);
            auto gruppe = botFindeBeste(teilHand, teilVerw);
            if(gruppe.empty()) break;
            std::vector<int> grpElems;
            for(int ti : gruppe){
                grpElems.push_back(teilHand[ti]);
                verwendet[teilZuNormale[ti]]=true;
            }
            gruppen.push_back(grpElems);
        }

        if(!edelgase.empty() && (int)gruppen.size()<2){
            int idx=edelgase[(int)(fd(rng)*edelgase.size())];
            gruppen.push_back({botHand[idx]});
        }

        if(gruppen.empty()){ botConfirm(); return; }

        std::vector<int> gew;
        std::vector<bool> hatTrennung;
        for(int gi=0;gi<(int)gruppen.size();++gi){
            auto& g=gruppen[gi];
            for(int k=0;k<(int)g.size();++k){
                gew.push_back(g[k]);
                bool letzteInGruppe=(k==(int)g.size()-1);
                bool letzteGruppe=(gi==(int)gruppen.size()-1);
                hatTrennung.push_back(letzteInGruppe && !letzteGruppe);
            }
        }

        botDieseRunde.clear();
        int startIdx=(int)botTisch.size();
        for(int k=0;k<(int)gew.size();++k){
            botTisch.push_back(gew[k]);
            botDieseRunde.push_back(startIdx+k);
        }
        while((int)botTrennungen.size()<(int)botTisch.size()) botTrennungen.push_back(false);
        for(int k=0;k<(int)gew.size();++k)
            botTrennungen[startIdx+k]=hatTrennung[k];

        for(int e:gew){ auto it=std::find(botHand.begin(),botHand.end(),e); if(it!=botHand.end()) botHand.erase(it); }

        std::string bf=formelAusGruppe(std::vector<int>(botTisch.begin(),botTisch.end()));
        botZug=std::make_unique<BotZug>();
        botZug->dieseRundeSlots=botDieseRunde;
        botZug->formel=bf;
        botZug->laeuft=true;
        bool fe=fehler; BotZug* bz=botZug.get();
        bz->t=std::thread([bz,bf,fe](){ bz->ergebnis=fe?false:pubchemPruefen(bf); bz->fertig=true; });
        botConfirm();
    }

    void update(float dt){
        if(fbTimer>0.f) fbTimer-=dt;
        if(reaktionTimer>0.f) reaktionTimer-=dt;
        if(schadensTimer>0.f) schadensTimer-=dt;
        if(sabotageTimer>0.f) sabotageTimer-=dt;
        if(endscreenDelay>0.f){ endscreenDelay-=dt; if(endscreenDelay<=0.f) zeigeEndscreen=true; }

        // Synergien berechnen
        synergieHandIdxs.clear();
        if(!rZug.spielerBereit && !tisch.empty()){
            std::vector<int> tischElems;
            for(auto& tk:tisch) if(!tk.isSpezial()&&!tk.bereitsGeschadet)
                tischElems.push_back(tk.elemIdx);
            for(int hi=0;hi<(int)hand.size();++hi){
                if(hand[hi].isSpezial()) continue;
                int hElem=hand[hi].elemIdx;
                int hVal=elemente[hElem].valenz;
                if(hVal==0) continue;
                for(int te:tischElems){
                    int tVal=elemente[te].valenz;
                    if(hVal+tVal==8||hVal+tVal==6||hVal+tVal==4){
                        synergieHandIdxs.insert(hi); break;
                    }
                    std::string f1=botBaueFormel(hElem,te);
                    std::string f2=botBaueFormel(te,hElem);
                    if(inWhitelist(f1)||inWhitelist(f2)){
                        synergieHandIdxs.insert(hi); break;
                    }
                }
            }
        }

        for(auto& b:boostFlashes) b.timer-=dt;
        boostFlashes.erase(std::remove_if(boostFlashes.begin(),boostFlashes.end(),
            [](const BoostFlash& b){return b.timer<=0.f;}),boostFlashes.end());
        for(auto& v:verbindungsFlashes) v.timer-=dt;
        verbindungsFlashes.erase(std::remove_if(verbindungsFlashes.begin(),verbindungsFlashes.end(),
            [](const VerbindungsFlash& v){return v.timer<=0.f;}),verbindungsFlashes.end());

        for(auto& p:partikel){ p.timer-=dt; }
        partikel.erase(std::remove_if(partikel.begin(),partikel.end(),[](const Partikel& p){return p.timer<=0.f;}),partikel.end());

        bool strahlung = (spielerStatus.typ==ReaktionsTyp::STRAHLEND && spielerStatus.rest>0.f)
                       ||(botStatus.typ==ReaktionsTyp::STRAHLEND && botStatus.rest>0.f);
        if(strahlung && !spielVorbei){
            partikelSpawnTimer-=dt;
            if(partikelSpawnTimer<=0.f){
                partikelSpawnTimer=0.08f;
                std::uniform_real_distribution<float> rx(0.f,WIN_W), ry(60.f,WIN_H-120.f);
                std::uniform_real_distribution<float> rt(0.4f,1.2f), rr(2.f,5.f);
                std::uniform_int_distribution<int> rc(0,2);
                sf::Color cols[3]={{180,255,80},{255,255,100},{100,255,180}};
                Partikel np; np.pos={rx(rng),ry(rng)}; np.timer=rt(rng); np.maxTimer=np.timer;
                np.radius=rr(rng); np.farbe=cols[rc(rng)];
                partikel.push_back(np);
            }
        }
        for(auto& hk:hand) for(auto& e:hk.eleks) e.winkel+=e.geschw*dt;
        for(auto& tk:tisch) for(auto& e:tk.eleks) e.winkel+=e.geschw*dt;
        if(botDenkt){ botDenkTimer-=dt; if(botDenkTimer<=0.f) botMacheZug(); }
        bool sFertig=!pruefLaeuft||pruefFertig;
        bool bFertig=!botZug||botZug->fertig;
        if(aufloesungLaeuft&&sFertig&&bFertig){
            if(pruefThread.joinable()) pruefThread.join();
            if(botZug&&botZug->t.joinable()) botZug->t.join();
            loeseRundeAuf();
        }
    }

    void zeichneTrennung(sf::RenderWindow& win, sf::Vector2f kPos) const {
        float gapMitte=kPos.x+KW+TRENN_GAP/2.f;
        float cardY=TISCH_Y+TISCH_H/2.f-KH/2.f;
        sf::RectangleShape ln({2.f,KH+4.f});
        ln.setPosition({gapMitte-1.f, cardY-2.f});
        ln.setFillColor(sf::Color{255,120,40,180});
        win.draw(ln);
        sf::Text t{fnt,"//",10}; t.setFillColor(sf::Color{255,140,60,220});
        sf::FloatRect tb=t.getLocalBounds();
        t.setPosition({gapMitte-tb.size.x/2.f, cardY-13.f});
        win.draw(t);
    }

    void drawEndscreen(sf::RenderWindow& win) const {
        sf::RectangleShape overlay({WIN_W, WIN_H});
        overlay.setFillColor(sf::Color{0,0,0,180});
        win.draw(overlay);

        float pw=700.f, ph=360.f;
        float px=WIN_W/2.f-pw/2.f, py=WIN_H/2.f-ph/2.f - 30.f;

        sf::Color bgCol  = spielerGewann ? sf::Color{0,55,25,245}   : sf::Color{60,10,10,245};
        sf::Color rimCol = spielerGewann ? sf::Color{0,220,80}       : sf::Color{220,40,40};
        zeichneRundeRect(win,{px,py},{pw,ph},bgCol,rimCol,3.f,18.f);

        std::string titelStr = spielerGewann ? "GEWONNEN!" : "VERLOREN!";
        sf::Text titel{fnt, titelStr, 48};
        titel.setFillColor(spielerGewann ? sf::Color{80,255,120} : sf::Color{255,80,80});
        sf::FloatRect tb = titel.getLocalBounds();
        titel.setPosition({WIN_W/2.f - tb.size.x/2.f, py+22.f});
        win.draw(titel);

        sf::Text score{fnt, "Bank: "+std::to_string((int)dauerGeld)
            +"$   Runde: "+std::to_string((int)rundenGeld)
            +"$   ("+std::to_string((int)spielerHP)+"HP)", 16};
        score.setFillColor(sf::Color{200,200,200});
        sf::FloatRect sb = score.getLocalBounds();
        score.setPosition({WIN_W/2.f - sb.size.x/2.f, py+90.f});
        win.draw(score);

        sf::Text moneyInfo{fnt, "Geld bleibt beim naechsten Spiel erhalten!", 13};
        moneyInfo.setFillColor(sf::Color{255,215,0});
        sf::FloatRect mib=moneyInfo.getLocalBounds();
        moneyInfo.setPosition({WIN_W/2.f-mib.size.x/2.f, py+118.f}); win.draw(moneyInfo);

        std::string streakStr;
        if(spielerGewann){
            streakStr = "Win Streak: " + std::to_string(winStreak);
        } else {
            streakStr = "Streak verloren  (war: "+std::to_string(winStreak)+")";
        }
        sf::Text streakTxt{fnt, streakStr, 20};
        streakTxt.setFillColor(spielerGewann ? sf::Color{255,215,0} : sf::Color{180,100,100});
        sf::FloatRect stb = streakTxt.getLocalBounds();
        streakTxt.setPosition({WIN_W/2.f - stb.size.x/2.f, py+135.f});
        win.draw(streakTxt);

        if(spielerGewann && winStreak > 0){
            int stars = std::min(winStreak, 10);
            float starSpacing = 28.f;
            float starStartX = WIN_W/2.f - (stars * starSpacing)/2.f;
            for(int i=0;i<stars;++i){
                sf::Text star{fnt,"*",22};
                star.setFillColor(sf::Color{255,215,0});
                star.setPosition({starStartX + i*starSpacing, py+163.f});
                win.draw(star);
            }
        }

        auto cbx = endContinueBox();
        auto lbx = endLeaveBox();
        sf::Color cHg = endContinueHov ? sf::Color{0,150,70}  : sf::Color{0,100,45};
        sf::Color lHg = endLeaveHov    ? sf::Color{120,30,30} : sf::Color{75,15,15};
        zeichneRundeRect(win, cbx.position, cbx.size, cHg, sf::Color{0,200,80},  2.f, 10.f);
        zeichneRundeRect(win, lbx.position, lbx.size, lHg, sf::Color{200,50,50}, 2.f, 10.f);

        // ── FIX: Typo "weiter" button label klarer
        sf::Text ctxt{fnt, spielerGewann ? "weiter (+1 streak)" : "nochmal", 16};
        ctxt.setFillColor(sf::Color::White);
        sf::FloatRect ctb2 = ctxt.getLocalBounds();
        ctxt.setPosition({cbx.position.x+(cbx.size.x-ctb2.size.x)/2.f,
                          cbx.position.y+(cbx.size.y-ctb2.size.y)/2.f-2.f});
        win.draw(ctxt);

        sf::Text ltxt{fnt, "zurueck zum menu", 16};
        ltxt.setFillColor(sf::Color::White);
        sf::FloatRect ltb = ltxt.getLocalBounds();
        ltxt.setPosition({lbx.position.x+(lbx.size.x-ltb.size.x)/2.f,
                          lbx.position.y+(lbx.size.y-ltb.size.y)/2.f-2.f});
        win.draw(ltxt);

        // ── NEU: Gespeichert-Hinweis ──
        sf::Text saveHint{fnt,"[Fortschritt gespeichert]", 10};
        saveHint.setFillColor(sf::Color{60,160,60});
        sf::FloatRect shb=saveHint.getLocalBounds();
        saveHint.setPosition({WIN_W/2.f-shb.size.x/2.f, py+ph-38.f}); win.draw(saveHint);

        sf::Text hint{fnt, "bei verlust wird streak auf 0 gesetzt", 11};
        hint.setFillColor(sf::Color{90,90,90});
        sf::FloatRect htb = hint.getLocalBounds();
        hint.setPosition({WIN_W/2.f - htb.size.x/2.f, py+ph-22.f});
        win.draw(hint);

        // ── Rundenprotokoll: Balkendiagramm ──
        if(!verlauf.empty()){
            float chartX = px + 30.f;
            float chartY = py + ph + 18.f;
            float chartW = pw - 60.f;
            float chartH = 80.f;

            zeichneRundeRect(win,{chartX-8.f,chartY-8.f},{chartW+16.f,chartH+28.f},
                sf::Color{8,8,20,220},sf::Color{50,50,80},1.f,8.f);

            sf::Text ct{fnt,"Rundenprotokoll",10};
            ct.setFillColor(sf::Color{140,140,180});
            sf::FloatRect ctb2=ct.getLocalBounds();
            ct.setPosition({chartX+chartW/2.f-ctb2.size.x/2.f, chartY-6.f});
            win.draw(ct);

            int n = (int)verlauf.size();
            float barW = std::min(28.f, (chartW - n*2.f) / n);
            float gap  = (chartW - n*barW) / std::max(1,n-1);

            // Maximalen Wert für Skalierung finden
            float maxVal = 1.f;
            for(auto& r : verlauf) maxVal = std::max(maxVal, std::max(r.spielerPkt, r.botPkt));

            for(int i=0;i<n;++i){
                float bx = chartX + i*(barW+gap);
                float sH = (verlauf[i].spielerPkt/maxVal)*chartH;
                float bH = (verlauf[i].botPkt    /maxVal)*chartH;
                bool sGewann = verlauf[i].spielerPkt >= verlauf[i].botPkt;

                // Bot-Balken (hinter Spieler)
                sf::RectangleShape botBar({barW*0.45f, bH});
                botBar.setPosition({bx + barW*0.52f, chartY+chartH-bH});
                botBar.setFillColor(sf::Color{160,40,40,180});
                win.draw(botBar);

                // Spieler-Balken
                sf::RectangleShape splBar({barW*0.45f, sH});
                splBar.setPosition({bx, chartY+chartH-sH});
                splBar.setFillColor(sGewann ? sf::Color{40,180,80,220} : sf::Color{80,80,200,180});
                win.draw(splBar);

                // Rundennummer
                sf::Text rn{fnt,std::to_string(i+1),7};
                rn.setFillColor(sf::Color{100,100,120});
                sf::FloatRect rnb=rn.getLocalBounds();
                rn.setPosition({bx+barW/2.f-rnb.size.x/2.f, chartY+chartH+2.f});
                win.draw(rn);
            }
            // Legende
            sf::RectangleShape ls({8.f,8.f}); ls.setPosition({chartX, chartY+chartH+14.f});
            ls.setFillColor(sf::Color{40,180,80}); win.draw(ls);
            sf::Text ll{fnt,"Du",8}; ll.setFillColor(sf::Color{140,220,140});
            ll.setPosition({chartX+10.f, chartY+chartH+13.f}); win.draw(ll);
            sf::RectangleShape lb2({8.f,8.f}); lb2.setPosition({chartX+40.f, chartY+chartH+14.f});
            lb2.setFillColor(sf::Color{160,40,40}); win.draw(lb2);
            sf::Text lb3{fnt,"Bot",8}; lb3.setFillColor(sf::Color{220,140,140});
            lb3.setPosition({chartX+50.f, chartY+chartH+13.f}); win.draw(lb3);
        }
    } // end drawEndscreen

    void drawHPBar(sf::RenderWindow& win, float x, float y, float w, float h,
                   float hp, float maxHp, sf::Color col, float flash=0.f) const {
        sf::Color outline = (flash>0.f)
            ? sf::Color{255,(uint8_t)(80*(1.f-flash)),80,(uint8_t)(200+55*flash)}
            : sf::Color{60,60,60};
        float ot = (flash>0.f) ? 2.f+flash*2.f : 1.f;
        sf::RectangleShape bg({w,h}); bg.setPosition({x,y});
        bg.setFillColor(sf::Color{30,10,10});
        bg.setOutlineColor(outline); bg.setOutlineThickness(ot);
        win.draw(bg);
        float pct=std::max(0.f,std::min(1.f,hp/maxHp));
        if(pct>0.f){
            sf::Color barCol = col;
            if(flash>0.f){
                barCol.r=std::min(255,(int)(col.r+flash*100));
                barCol.g=std::min(255,(int)(col.g+flash*60));
                barCol.b=std::min(255,(int)(col.b+flash*60));
            }
            sf::RectangleShape bar({w*pct,h}); bar.setPosition({x,y});
            bar.setFillColor(barCol); win.draw(bar);
        }
        sf::Text t{fnt,std::to_string((int)hp)+"/"+std::to_string((int)maxHp),9};
        t.setFillColor(sf::Color::White);
        sf::FloatRect tb=t.getLocalBounds();
        t.setPosition({x+w/2.f-tb.size.x/2.f, y+h/2.f-tb.size.y/2.f-1.f});
        win.draw(t);
    }

    // ── NEU: Formel-Vorschau über Confirm-Button ──
    std::string berechneFormelVorschau() const {
        if(dieseRunde.empty()) return "";
        auto gruppen = extrahiereGruppen(tisch);
        std::string vorschau;
        for(auto& g : gruppen){
            if(!vorschau.empty()) vorschau += " | ";
            vorschau += formelAusGruppe(g);
        }
        return vorschau;
    }

    void draw(sf::RenderWindow& win){
        // ── Sternenhintergrund ──
        static std::vector<sf::Vector2f> sterne;
        static bool sterneInit=false;
        if(!sterneInit){
            sterneInit=true;
            std::mt19937 sr(42);
            std::uniform_real_distribution<float> rx(0.f,WIN_W), ry(0.f,WIN_H);
            std::uniform_int_distribution<int> rb(40,160);
            for(int i=0;i<120;++i) sterne.push_back({rx(sr),ry(sr)});
        }
        for(int i=0;i<(int)sterne.size();++i){
            float pulse=0.5f+0.5f*std::sin(fbTimer*0.3f+i*0.7f);
            uint8_t a=(uint8_t)(30+20*pulse);
            sf::CircleShape s(i%3==0?1.5f:0.8f); s.setPosition(sterne[i]);
            s.setFillColor(sf::Color{180,180,255,a}); win.draw(s);
        }
        // ── HP Bars ──
        float hpW=280.f, hpH=16.f, hpY=4.f;
        float sFlash = (schadensTimer>0.f&&schadensAmSpieler) ? std::min(1.f,schadensTimer) : 0.f;
        drawHPBar(win, 110.f, hpY, hpW, hpH, spielerHP, MAX_HP, sf::Color{30,180,60}, sFlash);
        // Schild-Badge direkt in HP-Bar einblenden
        if(spielerSchild){
            sf::Text sh{fnt,"[]"+std::to_string((int)spielerSchildStaerke),8};
            sh.setFillColor(sf::Color{120,200,255}); sh.setPosition({114.f,hpY+1.f}); win.draw(sh);
        }

        float bHpX=WIN_W-110.f-hpW;
        float bFlash = (schadensTimer>0.f&&!schadensAmSpieler) ? std::min(1.f,schadensTimer) : 0.f;
        drawHPBar(win, bHpX, hpY, hpW, hpH, botHP, (botTyp==1)?150.f:MAX_HP, sf::Color{180,40,40}, bFlash);
        // Bot-Typ kompakt rechts neben Bar
        std::string botTypStr = (botTyp==1)?"BOSS":(botTyp==2)?"AGG":(botTyp==3)?"DEF":"NRM";
        sf::Color botTypCol   = (botTyp==1)?sf::Color{255,80,80}:(botTyp==2)?sf::Color{255,160,0}:sf::Color{100,100,120};
        sf::Text botTypTxt{fnt,botTypStr,8}; botTypTxt.setFillColor(botTypCol);
        botTypTxt.setPosition({WIN_W-106.f, hpY+1.f}); win.draw(botTypTxt);
        if(botSchild){
            sf::Text sh{fnt,"[]"+std::to_string((int)botSchildStaerke),8};
            sh.setFillColor(sf::Color{120,200,255}); sh.setPosition({bHpX+2.f,hpY+1.f}); win.draw(sh);
        }

        // ── Kompakte Mitte-HUD-Zeile: Bank | Runde | Bot ──
        std::string midStr = std::to_string((int)dauerGeld)+"$  ·  R"+std::to_string(runde)
            +"/10  ·  streak "+std::to_string(winStreak);
        sf::Text midHud{fnt,midStr,11};
        midHud.setFillColor(sf::Color{200,190,120});
        sf::FloatRect mhb=midHud.getLocalBounds();
        midHud.setPosition({WIN_W/2.f-mhb.size.x/2.f, 3.f}); win.draw(midHud);

        // ── Bot-Status kurz ──
        if(rZug.botBereit || botDenkt){
            std::string bst = botDenkt?"bot denkt...":rZug.botBereit?"bot bereit":"";
            if(!bst.empty()){
                sf::Text bs{fnt,bst,8}; bs.setFillColor(sf::Color{100,80,80});
                bs.setPosition({bHpX, hpY+hpH+2.f}); win.draw(bs);
            }
        }

        // ── Schaden-Flash ──
        if(schadensTimer>0.f){
            float alpha=std::min(1.f,schadensTimer)*220.f;
            sf::Color flashCol = schadensAmSpieler
                ? sf::Color{200,20,20,(uint8_t)alpha}
                : sf::Color{20,200,80,(uint8_t)alpha};
            float fx = schadensAmSpieler ? 110.f : WIN_W-260.f;
            sf::Text dmgTxt{fnt,schadensMsg,16};
            dmgTxt.setFillColor(flashCol);
            sf::FloatRect dtb=dmgTxt.getLocalBounds();
            dmgTxt.setPosition({fx+(150.f-dtb.size.x)/2.f, hpY+hpH+14.f});
            win.draw(dmgTxt);
        }

        // ── Partikel ──
        for(auto& p:partikel){
            float alpha=(p.timer/p.maxTimer)*220.f;
            sf::CircleShape c(p.radius); c.setOrigin({p.radius,p.radius}); c.setPosition(p.pos);
            sf::Color col=p.farbe; col.a=(uint8_t)alpha;
            c.setFillColor(col); win.draw(c);
        }

        // ── Status-Icons als Badges über den HP-Bars ──
        auto drawStatusBadge = [&](const StatusEffekt& st, float x, float y){
            if(st.typ==ReaktionsTyp::KEINER || st.rest<=0.f) return;
            sf::Color col = reaktionsFarbe(st.typ);
            std::string icon;
            switch(st.typ){
                case ReaktionsTyp::ELEKTRISCH: icon="E"+std::to_string((int)st.rest)+"R"; break;
                case ReaktionsTyp::TOXISCH:    icon="T"+std::to_string((int)st.rest)+"R"; break;
                case ReaktionsTyp::STRAHLEND:  icon="R"+std::to_string((int)st.rest)+"R"; break;
                case ReaktionsTyp::AETZEND:    icon="ATZ"; break;
                default: icon=reaktionsName(st.typ).substr(0,3); break;
            }
            sf::Text badge{fnt,icon,8};
            badge.setFillColor(col);
            sf::FloatRect bb=badge.getLocalBounds();
            zeichneRundeRect(win,{x,y},{bb.size.x+8.f,14.f},
                sf::Color{0,0,0,160},sf::Color(col.r,col.g,col.b,180),1.f,3.f);
            badge.setPosition({x+4.f,y+1.f}); win.draw(badge);
        };
        drawStatusBadge(spielerStatus, 112.f, hpY-16.f);
        drawStatusBadge(botStatus,     bHpX,  hpY-16.f);

        // ── Sabotage-Flash ──
        if(sabotageTimer>0.f){
            sf::Text st{fnt,sabotageMsg,13};
            st.setFillColor(sf::Color{255,100,0,(uint8_t)(std::min(1.f,sabotageTimer)*255.f)});
            sf::FloatRect stb=st.getLocalBounds();
            st.setPosition({WIN_W/2.f-stb.size.x/2.f,TISCH_Y-30.f}); win.draw(st);
        }

        // ── Reaktions-Flash ──
        if(reaktionTimer>0.f){
            sf::Text rt{fnt,reaktionMsg,15};
            rt.setFillColor(sf::Color{255,200,0,(uint8_t)(std::min(1.f,reaktionTimer)*255.f)});
            sf::FloatRect rtb=rt.getLocalBounds();
            rt.setPosition({WIN_W/2.f-rtb.size.x/2.f,36.f}); win.draw(rt);
        }

        // ── Reaktions-History (kompakte Badges) ──
        {
            float hx=TX+190.f;
            for(int hi=(int)reaktionsHistory.size()-1;hi>=0;--hi){
                auto& he=reaktionsHistory[hi];
                std::string lbl=reaktionsName(he.typ).substr(0,4);
                sf::Color col=reaktionsFarbe(he.typ);
                int alter=(int)reaktionsHistory.size()-1-hi;
                col.a=(uint8_t)std::max(60, 220-alter*35);
                zeichneRundeRect(win,{hx,TISCH_Y-15.f},{36.f,12.f},
                    sf::Color{0,0,0,100},col,1.f,3.f);
                sf::Text ht{fnt,lbl,7};
                ht.setFillColor(col);
                sf::FloatRect htb=ht.getLocalBounds();
                ht.setPosition({hx+18.f-htb.size.x/2.f,TISCH_Y-14.f}); win.draw(ht);
                // ── NEU: Runden-Tooltip neben jedem History-Eintrag ──
                sf::Text rn{fnt,"R"+std::to_string(he.runde),6};
                rn.setFillColor(sf::Color{100,100,100,(uint8_t)col.a});
                rn.setPosition({hx+1.f,TISCH_Y-6.f}); win.draw(rn);
                hx+=40.f;
            }
        }

        zeichneRundeRect(win,{TX,TISCH_Y},{TW,TISCH_H},sf::Color{12,12,30},sf::Color{35,35,65},1.5f,10.f);

        int tn=(int)tisch.size();
        auto gruppen=extrahiereGruppen(tisch);
        int gi=0,ki=0;
        for(auto& g:gruppen){
            if(g.size()>=2){
                sf::Vector2f p0=tischPos(ki,tn);
                sf::Vector2f p1=tischPos(ki+(int)g.size()-1,tn);
                float w=p1.x+KW-p0.x+4.f;
                // Gruppen-Farbe aus erstem Element ableiten
                sf::Color gc = elemente[g[0]].farbe;
                sf::Color glowFill{gc.r,gc.g,gc.b,15};
                sf::Color glowRim{gc.r,gc.g,gc.b,100};
                zeichneRundeRect(win,{p0.x-2.f,TISCH_Y+TISCH_H/2.f-KH/2.f-2.f},{w,KH+4.f},
                    glowFill,glowRim,1.5f,8.f);
            }
            ki+=(int)g.size(); gi++;
        }

        for(int i=0;i<tn;++i){
            if(ziehen && ziehtVomTisch && i==ziehtTischIdx) continue;
            if(i==tischHoverIdx) continue;
            bool dr=std::find(dieseRunde.begin(),dieseRunde.end(),i)!=dieseRunde.end();
            sf::Vector2f p=tischPos(i,tn);
            if(tisch[i].isSpezial()){
                zeichneSpezialKarte(win,fnt,tisch[i].elemIdx,p,KW,KH,false);
            } else {
                zeichneKarteRund(win,fnt,elemente[tisch[i].elemIdx],p,KW,KH,false,dr,{});
            }
            if(tisch[i].trennung) zeichneTrennung(win,p);
            if(!tisch[i].isSpezial() && tisch[i].bereitsGeschadet){
                sf::RectangleShape dim({KW,KH}); dim.setPosition(p);
                dim.setFillColor(sf::Color{0,0,0,145}); win.draw(dim);
                sf::Text used{fnt,"used",7}; used.setFillColor(sf::Color{200,80,80,220});
                sf::FloatRect ub=used.getLocalBounds();
                used.setPosition({p.x+KW/2.f-ub.size.x/2.f, p.y+KH/2.f-6.f}); win.draw(used);
            }
        }
        if(tischHoverIdx>=0&&tischHoverIdx<tn&&!(ziehen&&ziehtVomTisch&&tischHoverIdx==ziehtTischIdx)){
            bool dr=std::find(dieseRunde.begin(),dieseRunde.end(),tischHoverIdx)!=dieseRunde.end();
            sf::Vector2f p=tischPos(tischHoverIdx,tn); p.y-=8.f;
            if(tisch[tischHoverIdx].isSpezial()){
                zeichneSpezialKarte(win,fnt,tisch[tischHoverIdx].elemIdx,p,KW,KH,true);
            } else {
                zeichneKarteRund(win,fnt,elemente[tisch[tischHoverIdx].elemIdx],p,KW,KH,true,dr,tisch[tischHoverIdx].eleks);
            }
            if(tisch[tischHoverIdx].trennung) zeichneTrennung(win,{p.x,p.y+8.f});
            if(!tisch[tischHoverIdx].isSpezial() && tisch[tischHoverIdx].bereitsGeschadet){
                sf::RectangleShape dim({KW,KH}); dim.setPosition(p);
                dim.setFillColor(sf::Color{0,0,0,145}); win.draw(dim);
                sf::Text used{fnt,"used",7}; used.setFillColor(sf::Color{200,80,80,220});
                sf::FloatRect ub=used.getLocalBounds();
                used.setPosition({p.x+KW/2.f-ub.size.x/2.f, p.y+KH/2.f-6.f}); win.draw(used);
            }
        }

        for(auto& vf:verbindungsFlashes){
            if(vf.tischIdx<0||vf.tischIdx>=(int)tisch.size()) continue;
            sf::Vector2f p=tischPos(vf.tischIdx,tn);
            float pct=vf.timer/vf.maxTimer;
            float expand=(1.f-pct)*14.f;
            // Äußerer Glow
            sf::RectangleShape glow({KW+expand*3,KH+expand*3});
            glow.setPosition({p.x-expand*1.5f,p.y-expand*1.5f});
            sf::Color gc=vf.farbe; gc.a=(uint8_t)(pct*60.f);
            glow.setFillColor(gc); win.draw(glow);
            // Outline-Flash
            sf::RectangleShape fl({KW+expand*2,KH+expand*2});
            fl.setPosition({p.x-expand,p.y-expand});
            sf::Color fc=vf.farbe; fc.a=(uint8_t)(pct*200.f);
            fl.setFillColor(sf::Color::Transparent);
            fl.setOutlineColor(fc); fl.setOutlineThickness(3.f); win.draw(fl);
        }

        if(tisch.empty()){
            // Nur ein subtiler Pfeil-Hinweis, kein Text
            sf::Text leer{fnt,">>",16}; leer.setFillColor(sf::Color{40,40,65});
            sf::FloatRect lb=leer.getLocalBounds();
            leer.setPosition({TX+TW/2.f-lb.size.x/2.f,TISCH_Y+TISCH_H/2.f-12.f}); win.draw(leer);
        }

        sf::RectangleShape mitte({2.f,TISCH_H+80.f}); mitte.setPosition({708.f,TISCH_Y-5.f});
        mitte.setFillColor(sf::Color{40,40,55}); win.draw(mitte);

        // Bot-Tisch (nur Status-Indikator wenn aktiv)
        if(botDenkt){
            float pulse=0.5f+0.5f*std::sin(fbTimer*3.f);
            sf::CircleShape dot(4.f); dot.setOrigin({4.f,4.f});
            dot.setPosition({BTX+BTW-12.f, TISCH_Y-10.f});
            dot.setFillColor(sf::Color{180,80,80,(uint8_t)(120+80*pulse)});
            win.draw(dot);
        }
        zeichneRundeRect(win,{BTX,TISCH_Y},{BTW,TISCH_H},sf::Color{22,6,6},sf::Color{55,22,22},1.5f,10.f);

        int btn=(int)botTisch.size();
        float bkw=70.f,bkh=KH;
        std::set<int> eZiele(elektronAufBotTisch.begin(),elektronAufBotTisch.end());
        for(int i=0;i<btn;++i){
            bool bdr=std::find(botDieseRunde.begin(),botDieseRunde.end(),i)!=botDieseRunde.end();
            sf::Vector2f p=botTischPos(i,btn);
            bool istNeu = bdr;
            if(istNeu && !botTischSichtbar){
                zeichneRundeRect(win,p,{bkw,bkh},sf::Color{20,10,30},sf::Color{100,50,150},2.f,9.f);
                sf::Text back{fnt,"?",28}; back.setFillColor(sf::Color{120,70,180});
                sf::FloatRect bb=back.getLocalBounds();
                back.setPosition({p.x+bkw/2.f-bb.size.x/2.f,p.y+bkh/2.f-bb.size.y/2.f-4.f}); win.draw(back);
                if(eZiele.count(i)){
                    float pulse = 0.5f + 0.5f * std::sin(sabotageTimer * 5.f + i * 1.5f);
                    uint8_t alpha = (uint8_t)(100 + 80 * pulse);

                    // Runde Ecken Overlay mit Cyan-Rand
                    zeichneRundeRect(win, p, {bkw, bkh},
                        sf::Color{0, 30, 60, (uint8_t)(alpha * 0.4f)},
                        sf::Color{0, 200, 255, alpha}, 2.5f, 9.f);

                    // Kleines "e-" Label oben links
                    sf::Text el{fnt, "e-", 11};
                    el.setFillColor(sf::Color{0, 220, 255, alpha});
                    el.setPosition({p.x + 5.f, p.y + 3.f});
                    win.draw(el);
                }
            } else {
                if(botTisch[i]>=0)
                    zeichneKarteRund(win,fnt,elemente[botTisch[i]],p,bkw,bkh,false,bdr,{});
            }
            if(i<btn-1&&i<(int)botTrennungen.size()&&botTrennungen[i]){
                float gapMitte=p.x+bkw+TRENN_GAP/2.f;
                float cardY=TISCH_Y+TISCH_H/2.f-bkh/2.f;
                sf::RectangleShape ln({2.f,bkh+4.f});
                ln.setPosition({gapMitte-1.f,cardY-2.f});
                ln.setFillColor(sf::Color{255,120,40,180}); win.draw(ln);
                sf::Text t{fnt,"//",10}; t.setFillColor(sf::Color{255,140,60,220});
                sf::FloatRect tb=t.getLocalBounds();
                t.setPosition({gapMitte-tb.size.x/2.f,cardY-13.f}); win.draw(t);
            }
        }
        if(btn==0){
            sf::Text bl{fnt,"Bot denkt noch...",12}; bl.setFillColor(sf::Color{60,30,30});
            sf::FloatRect bb=bl.getLocalBounds();
            bl.setPosition({BTX+BTW/2.f-bb.size.x/2.f,TISCH_Y+TISCH_H/2.f-8.f}); win.draw(bl);
        }

        // ── Confirm-Button mit Formel-Vorschau (NEU) ──
        auto cb=confirmBox();
        bool grau=spielVorbei||pruefLaeuft||rZug.spielerBereit||dieseRunde.empty();
        sf::Color btnF=grau?sf::Color{45,45,45}:(confirmHov?sf::Color{0,160,80}:sf::Color{0,115,55});
        zeichneRundeRect(win,cb.position,cb.size,btnF,sf::Color{160,160,160},1.5f,7.f);
        // ── FIX: "comfirm" / "confiirm" → "confirm"
        sf::Text ctxt{fnt,"confirm",13}; ctxt.setFillColor(sf::Color::White);
        sf::FloatRect ctb=ctxt.getLocalBounds();
        ctxt.setPosition({cb.position.x+(cb.size.x-ctb.size.x)/2.f,cb.position.y+(cb.size.y-ctb.size.y)/2.f-2.f});
        win.draw(ctxt);
        // Formel-Vorschau unter dem Button
        if(!dieseRunde.empty() && !rZug.spielerBereit){
            std::string vorschau = berechneFormelVorschau();
            if(!vorschau.empty()){
                sf::Text vt{fnt,vorschau,8}; vt.setFillColor(sf::Color{160,220,160});
                sf::FloatRect vtb=vt.getLocalBounds();
                vt.setPosition({cb.position.x+(cb.size.x-vtb.size.x)/2.f, cb.position.y+cb.size.y+2.f});
                win.draw(vt);
            }
        }

        // ── Neu-Button (FIX: "nEu" → "Neu") ──
        auto nb=neuesSpielBox();
        zeichneRundeRect(win,nb.position,nb.size,sf::Color{45,20,60},sf::Color{120,70,160},1.f,7.f);
        sf::Text ntxt{fnt,"Neu",12}; ntxt.setFillColor(sf::Color{180,180,180});
        sf::FloatRect ntb=ntxt.getLocalBounds();
        ntxt.setPosition({nb.position.x+(nb.size.x-ntb.size.x)/2.f,nb.position.y+(nb.size.y-ntb.size.y)/2.f-2.f});
        win.draw(ntxt);

        // ── Deck-Ansicht Button ──
        {
            auto db=deckAnsichtBox();
            sf::Color dbF=deckAnsichtOffen?sf::Color{60,40,80}:(deckAnsichtHov?sf::Color{50,30,70}:sf::Color{30,15,45});
            zeichneRundeRect(win,db.position,db.size,dbF,sf::Color{150,100,200},1.f,5.f);
            sf::Text dt{fnt,"DECK ("+std::to_string(deck.size())+")",9};
            dt.setFillColor(sf::Color{200,160,255});
            sf::FloatRect dtb=dt.getLocalBounds();
            dt.setPosition({db.position.x+(db.size.x-dtb.size.x)/2.f,db.position.y+(db.size.y-dtb.size.y)/2.f-2.f});
            win.draw(dt);
        }

        // ── Deck-Ansicht Overlay (NEU: Hand-Karten markiert) ──
        if(deckAnsichtOffen){
            std::map<int,int> deckZaehler;
            for(int idx:deck) deckZaehler[idx]++;
            // Hand-Symbole sammeln für Markierung
            std::set<int> handElems;
            for(auto& hk:hand) if(!hk.isSpezial()) handElems.insert(hk.elemIdx);

            float ow=660.f, oh=420.f;
            float ox=5.f, oy=115.f;
            zeichneRundeRect(win,{ox,oy},{ow,oh},sf::Color{8,5,20,240},sf::Color{150,100,200},2.f,12.f);
            sf::Text otit{fnt,"Verbleibendes Deck  ("+std::to_string(deck.size())+" Karten)  [* = in Hand]",12};
            otit.setFillColor(sf::Color{200,160,255});
            sf::FloatRect otb=otit.getLocalBounds();
            otit.setPosition({ox+ow/2.f-otb.size.x/2.f,oy+8.f}); win.draw(otit);

            float cx=ox+10.f, cy=oy+32.f;
            float cw=58.f, ch=30.f, cgx=4.f, cgy=4.f;
            int col=0, maxCols=10;
            for(auto& [idx,anz]:deckZaehler){
                bool inHand = (idx>=0 && handElems.count(idx)>0);
                if(idx<0){
                    zeichneRundeRect(win,{cx,cy},{cw,ch},sf::Color{10,10,40},sf::Color{0,180,255},1.f,4.f);
                    sf::Text et{fnt,"e- x"+std::to_string(anz),8};
                    et.setFillColor(sf::Color{0,200,255});
                    sf::FloatRect eb=et.getLocalBounds();
                    et.setPosition({cx+cw/2.f-eb.size.x/2.f,cy+ch/2.f-eb.size.y/2.f-1.f}); win.draw(et);
                } else {
                    sf::Color rim = inHand ? sf::Color{80,255,120} : elemente[idx].farbe;
                    zeichneRundeRect(win,{cx,cy},{cw,ch},sf::Color{15,15,35},rim,inHand?2.f:1.f,4.f);
                    std::string lbl = elemente[idx].sym+" x"+std::to_string(anz);
                    if(inHand) lbl += "*";
                    sf::Text et{fnt,lbl,8};
                    et.setFillColor(inHand?sf::Color{80,255,120}:sf::Color::White);
                    sf::FloatRect eb=et.getLocalBounds();
                    et.setPosition({cx+cw/2.f-eb.size.x/2.f,cy+ch/2.f-eb.size.y/2.f-1.f}); win.draw(et);
                }
                col++;
                cx+=cw+cgx;
                if(col>=maxCols){ col=0; cx=ox+10.f; cy+=ch+cgy; }
                if(cy+ch>oy+oh-10.f) break;
            }
        }

        sf::RectangleShape hl({HAND_MAXW,1.f}); hl.setPosition({HAND_X0,HAND_Y-6.f});
        hl.setFillColor(sf::Color{40,40,60}); win.draw(hl);

        for(int i=0;i<(int)hand.size();++i){
            if(ziehen && !ziehtVomTisch && i==ziehtHandIdx) continue;
            if(i==handHoverIdx&&!handGesperrt) continue;
            sf::Vector2f hp=handPosHov(i);

            if(synergieHandIdxs.count(i)){
                float pulse=0.5f+0.5f*std::sin(fbTimer*4.f + i*0.8f);
                uint8_t glowA=(uint8_t)(60+40*pulse);
                sf::RectangleShape glow({HW+8.f,HH+8.f});
                glow.setPosition({hp.x-4.f,hp.y-4.f});
                glow.setFillColor(sf::Color{0,0,0,0});
                glow.setOutlineColor(sf::Color{80,255,120,glowA});
                glow.setOutlineThickness(3.f); win.draw(glow);
                sf::Text syn{fnt,"SYNC",7};
                syn.setFillColor(sf::Color{80,255,120,(uint8_t)(120+80*pulse)});
                sf::FloatRect sb2=syn.getLocalBounds();
                syn.setPosition({hp.x+HW/2.f-sb2.size.x/2.f, hp.y-11.f});
                win.draw(syn);
            }

            if(hand[i].isSpezial()){
                zeichneSpezialKarte(win,fnt,hand[i].elemIdx,hp,HW,HH,false);
            } else {
                zeichneKarteRund(win,fnt,elemente[hand[i].elemIdx],hp,HW,HH,false,false,{});
            }
            if(handGesperrt){
                sf::RectangleShape ov({HW,HH}); ov.setPosition(hp);
                ov.setFillColor(sf::Color{0,0,0,170}); win.draw(ov);
            }
            if(hand[i].bereitsGeschadet){
                sf::RectangleShape dim({HW,HH}); dim.setPosition(hp);
                dim.setFillColor(sf::Color{0,0,0,130}); win.draw(dim);
                sf::Text used{fnt,"used",7}; used.setFillColor(sf::Color{200,80,80,220});
                sf::FloatRect ub=used.getLocalBounds();
                used.setPosition({hp.x+HW/2.f-ub.size.x/2.f, hp.y+HH/2.f-6.f}); win.draw(used);
            }
        }
        if(!handGesperrt&&handHoverIdx>=0&&handHoverIdx<(int)hand.size()&&!(ziehen&&!ziehtVomTisch&&handHoverIdx==ziehtHandIdx)){
            sf::Vector2f hp=handPosHov(handHoverIdx);
            if(hand[handHoverIdx].isSpezial()){
                zeichneSpezialKarte(win,fnt,hand[handHoverIdx].elemIdx,hp,HW,HH,true);
            } else {
                zeichneKarteRund(win,fnt,elemente[hand[handHoverIdx].elemIdx],hp,HW,HH,true,false,hand[handHoverIdx].eleks);
            }
            if(!hand[handHoverIdx].isSpezial() && hand[handHoverIdx].bereitsGeschadet){
                sf::RectangleShape dim({HW,HH}); dim.setPosition({hp.x,hp.y-8.f});
                dim.setFillColor(sf::Color{0,0,0,130}); win.draw(dim);
                sf::Text used{fnt,"used",7}; used.setFillColor(sf::Color{200,80,80,220});
                sf::FloatRect ub=used.getLocalBounds();
                used.setPosition({hp.x+HW/2.f-ub.size.x/2.f, hp.y-8.f+HH/2.f-6.f}); win.draw(used);
            }
        }
        if(handGesperrt){
            // ── FIX: "comfirm" → "confirm"
            sf::Text sptxt{fnt,"Hand gesperrt -- Trenner setzen, dann confirm",9};
            sptxt.setFillColor(sf::Color{180,80,80});
            sf::FloatRect sb=sptxt.getLocalBounds();
            sptxt.setPosition({HAND_X0+(HAND_MAXW-sb.size.x)/2.f,HAND_Y-18.f}); win.draw(sptxt);
        }

        if(ziehen){
            sf::Vector2f dp={ziehtPos.x-KW/2.f,ziehtPos.y-KH/2.f};
            if(ziehtElemIdx<0){
                zeichneSpezialKarte(win,fnt,ziehtElemIdx,dp,KW,KH,false);
            } else {
                zeichneKarteRund(win,fnt,elemente[ziehtElemIdx],dp,KW,KH,false,true,{});
            }
        }

        for(auto& bf:boostFlashes){
            if(bf.handIdx<0||bf.handIdx>=(int)hand.size()) continue;
            float alpha=std::min(1.f,bf.timer)*255.f;
            float yOff=(1.f-std::min(1.f,bf.timer))*18.f;
            sf::Vector2f hp=handPosHov(bf.handIdx);
            sf::Text bt{fnt,bf.label,11};
            sf::Color col=bf.farbe; col.a=(uint8_t)alpha;
            bt.setFillColor(col);
            sf::FloatRect tb=bt.getLocalBounds();
            bt.setPosition({hp.x+HW/2.f-tb.size.x/2.f, hp.y-16.f-yOff});
            win.draw(bt);
        }


        if(!zeigeEndscreen && fbTimer>0.f){
            float bw2=700.f, bh=40.f;
            sf::RectangleShape fbb({bw2,bh});
            fbb.setPosition({WIN_W/2.f-bw2/2.f, TISCH_Y+TISCH_H/2.f-bh/2.f});
            sf::Color bgC=fbOk?sf::Color{0,65,30,220}:sf::Color{75,15,15,220};
            fbb.setFillColor(bgC);
            fbb.setOutlineColor(fbOk?sf::Color{0,200,80}:sf::Color{200,50,50});
            fbb.setOutlineThickness(2.f); win.draw(fbb);
            sf::Text fbt{fnt,fbMsg,12u};
            fbt.setFillColor(sf::Color::White);
            sf::FloatRect ftb=fbt.getLocalBounds();
            fbt.setPosition({WIN_W/2.f-ftb.size.x/2.f,TISCH_Y+TISCH_H/2.f-ftb.size.y/2.f});
            win.draw(fbt);
        }

        if(zeigeEndscreen) drawEndscreen(win);
    }
};

// ── StartBildschirm, LevelAuswahl: identisch zum Original ──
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

struct MenuText {
    sf::Text txt;
    bool gehover = false;
    int index = 0;
    MenuText(const sf::Text& t, int idx) : txt(t), index(idx) {}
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

class StartBildschirm {
public:
    struct Particle {
        sf::Vector2f pos;
        sf::Vector2f vel;
        sf::Color color;
        float life = 0.f;
    };

    enum class RocketPhase { WAIT, ASCEND };
    struct Rocket {
        sf::Vector2f pos;
        sf::Vector2f vel;
        sf::Color color;
        float delay = 0.f; // time before launch
        float ttl = 0.f;   // time until explosion once launched
        RocketPhase phase = RocketPhase::WAIT;
    };

    std::vector<MenuText> knoepfe;
    int gewahlOpt=-1;
    sf::Font fnt;
    std::optional<sf::Text> titel;
    std::vector<Particle> particles;
    std::vector<Rocket> rockets;
    float spawnTimer = 0.f;

    StartBildschirm(int w,int h){
        srand((unsigned)time(NULL));
        if(!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))std::cerr<<"font fehler\n";
        titel.emplace(fnt,"Atoms Game",80);
        titel->setFillColor(sf::Color::White);
        titel->setPosition({w/2.f-220.f,200.f});
        std::vector<std::string> lb={"Play","Settings","Info","Quit"};
        float startY = 350.f;
        float spacing = 80.f;
        for(size_t i=0;i<lb.size();++i) {
            sf::Text txt(fnt, lb[i], 40);
            txt.setFillColor(sf::Color::White);
            txt.setOutlineThickness(0.f);
            txt.setPosition({w/2.f - txt.getLocalBounds().size.x/2.f, startY + i * spacing});
            knoepfe.emplace_back(txt, i);
        }
        gewahlOpt = 0; // Start mit Play ausgewählt
        updateHighlight();
    }
    void mausMove(float x,float y){
        for(auto& k:knoepfe){
            k.gehover = k.txt.getGlobalBounds().contains({x,y});
            if(k.gehover){
                k.txt.setFillColor(sf::Color::Cyan);
                k.txt.setOutlineColor(sf::Color::White);
                k.txt.setOutlineThickness(2.f);
            } else {
                k.txt.setFillColor(sf::Color::White);
                k.txt.setOutlineThickness(0.f);
            }
        }
    }

    // explosion burst (particles)
    void spawnBurst(float x, float y, sf::Color color){
        int count = 12 + rand() % 12;
        for(int i=0;i<count;++i){
            float angle = (rand() % 360) * 3.14159f / 180.f;
            float speed = 60.f + rand() % 120;
            particles.push_back({
                {x, y},
                {std::cos(angle) * speed, std::sin(angle) * speed},
                color,
                0.6f + (rand() % 40) / 100.f
            });
        }
    }

    // schedule a rocket (may be delayed)
    void spawnRocket(float startX, float startY, sf::Color color, float delay){
        Rocket r;
        r.pos = {startX, startY};
        r.vel = {((rand() % 60) - 30) / 10.f, -(200.f + rand() % 160)}; // up
        r.color = color;
        r.delay = delay;
        r.ttl = 0.9f + (rand() % 100) / 100.f; // time to explosion after launch
        r.phase = RocketPhase::WAIT;
        rockets.push_back(r);
    }

    // spawn a group of scheduled rockets (staggered) around x,y
    void scheduleRocketsGroup(float x, float y, int n){
        for(int i=0;i<n;++i){
            float dx = (rand() % 200) - 100;
            float dy = (rand() % 80) - 40;
            int choice = rand() % 100;
            sf::Color color = sf::Color::Blue;
            if(choice < 8) color = sf::Color::Red;
            else if(choice < 36) color = sf::Color::Yellow;
            float delay = (rand() % 200) / 1000.f * i; // stagger
            spawnRocket(x+dx, y+dy, color, delay);
        }
    }

    bool mausKlick(float x,float y){
        for(size_t i=0;i<knoepfe.size();++i){
            if(knoepfe[i].txt.getGlobalBounds().contains({x,y})){
                gewahlOpt=(int)i;
                updateHighlight();
                return true;
            }
        }
        // click in empty space: spawn a single rocket at click
        int choice = rand() % 100;
        sf::Color color = sf::Color::Blue;
        if(choice < 8) color = sf::Color::Red;
        else if(choice < 36) color = sf::Color::Yellow;
        spawnRocket(x, y+20.f, color, 0.f);
        return false;
    }
    void selectNext(){
        gewahlOpt = (gewahlOpt + 1) % (int)knoepfe.size();
        updateHighlight();
    }
    void selectPrev(){
        gewahlOpt = (gewahlOpt - 1 + (int)knoepfe.size()) % (int)knoepfe.size();
        updateHighlight();
    }
    void navigateUp(){ selectPrev(); }
    void navigateDown(){ selectNext(); }
    void navigateLeft(){ selectPrev(); }
    void navigateRight(){ selectNext(); }
    void updateHighlight(){
        for(size_t i=0;i<knoepfe.size();++i){
            if((int)i==gewahlOpt){
                knoepfe[i].txt.setFillColor(sf::Color::Cyan);
                knoepfe[i].txt.setOutlineColor(sf::Color::White);
                knoepfe[i].txt.setOutlineThickness(2.f);
            } else {
                knoepfe[i].txt.setFillColor(sf::Color::White);
                knoepfe[i].txt.setOutlineThickness(0.f);
            }
        }
    }
    void update(float dt){
        // probabilistic spawns each second-ish (non-uniform)
        spawnTimer -= dt;
        if(spawnTimer <= 0.f){
            // next tick random (0.6 - 1.6s) to avoid rigid intervals
            spawnTimer = 0.6f + (rand() % 100) / 100.f;
            // decide up to 3 rockets this cycle, each with independent chance
            for(int i=0;i<3;++i){
                float r = (rand() % 100) / 100.f;
                if(r < 0.35f){
                    // spawn one rocket (staggered slightly)
                    float px = titel->getPosition().x - 60.f + (rand() % 520);
                    float py = titel->getPosition().y + 260.f; // launch baseline
                    scheduleRocketsGroup(px, py, 1);
                }
            }
        }

        // update rockets
        for(auto it = rockets.begin(); it != rockets.end();){
            if(it->phase == RocketPhase::WAIT){
                it->delay -= dt;
                if(it->delay <= 0.f) it->phase = RocketPhase::ASCEND;
                ++it;
            } else {
                it->ttl -= dt;
                it->pos += it->vel * dt;
                // slight gravity
                it->vel.y += 200.f * dt;
                if(it->ttl <= 0.f || it->vel.y >= 0.f){
                    // explode
                    spawnBurst(it->pos.x, it->pos.y, it->color);
                    it = rockets.erase(it);
                } else ++it;
            }
        }

        // update particles
        for(auto it = particles.begin(); it != particles.end();){
            it->life -= dt;
            it->pos += it->vel * dt;
            // apply slight gravity and fade
            it->vel.y += 80.f * dt;
            if(it->life <= 0.f) it = particles.erase(it);
            else ++it;
        }
    }

    void draw(sf::RenderWindow& w){
        for(auto& p : particles){
            sf::RectangleShape px({3.f, 3.f});
            px.setPosition(p.pos);
            px.setFillColor(p.color);
            w.draw(px);
        }
        for(auto& r : rockets){
            // draw ascending rocket as a tiny rectangle
            if(r.phase == RocketPhase::ASCEND){
                sf::RectangleShape rk({4.f, 8.f});
                rk.setPosition(r.pos);
                rk.setFillColor(r.color);
                w.draw(rk);
            }
        }
        if(titel) w.draw(*titel);
        for(auto& k:knoepfe){w.draw(k.txt);}
    }
    int getOpt()const{return gewahlOpt;}
    void reset(){gewahlOpt=0;updateHighlight();}
};

class LevelAuswahl {
public:
    struct LevelCard {
        sf::RectangleShape form;
        sf::Text txt;
        sf::Text subTxt;
        bool gehover = false;
        int lvlNr = 0;
        sf::Color baseColor;
        sf::Color hoverColor;
        float glowIntensity = 0.f;
        
        LevelCard(const sf::Font& f) : txt(f), subTxt(f), lvlNr(0) {}
    };

    std::vector<LevelCard> knoepfe;
    int gewahlLvl=-1;
    sf::Font fnt;
    std::optional<sf::Text> titel;

    LevelAuswahl(int w,int h){
        if(!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))std::cerr<<"font fehler\n";
        titel.emplace(fnt,"Level Selection",60);
        titel->setFillColor(sf::Color::White);
        titel->setPosition({w/2.f-200.f,60.f});
        
        // Level Cards mit besserer Anordnung
        std::vector<std::pair<int, std::string>> levels = {
            {1, "Periodensystem"}, {2, "Karten Match"}, {3, "Karten Hard"}
        };
        std::vector<sf::Color> colors = {
            sf::Color{30, 100, 200},    // Blau
            sf::Color{50, 180, 90},     // Grün
            sf::Color{220, 60, 60}      // Rot
        };
        
        float cardW = 200.f, cardH = 240.f;
        float startX = w/2.f - (cardW * 3.f + 60.f) / 2.f;
        float cardY = 200.f;
        float spacing = 230.f;
        
        for(size_t i=0; i<levels.size(); ++i){
            LevelCard card(fnt);
            card.form.setSize({cardW, cardH});
            card.form.setPosition({startX + i * spacing, cardY});
            card.form.setFillColor(colors[i]);
            card.form.setOutlineColor(sf::Color::White);
            card.form.setOutlineThickness(3.f);
            card.baseColor = colors[i];
            card.hoverColor = sf::Color{255, 255, 150};
            
            card.txt.setString("Level " + std::to_string(levels[i].first));
            card.txt.setCharacterSize(32);
            card.txt.setFillColor(sf::Color::White);
            sf::FloatRect tb = card.txt.getLocalBounds();
            card.txt.setPosition({
                card.form.getPosition().x + (cardW - tb.size.x) / 2.f,
                card.form.getPosition().y + 50.f
            });
            
            card.subTxt.setString(levels[i].second);
            card.subTxt.setCharacterSize(16);
            card.subTxt.setFillColor(sf::Color{200, 200, 200});
            sf::FloatRect sb = card.subTxt.getLocalBounds();
            card.subTxt.setPosition({
                card.form.getPosition().x + (cardW - sb.size.x) / 2.f,
                card.form.getPosition().y + 110.f
            });
            
            card.lvlNr = levels[i].first;
            knoepfe.push_back(card);
        }
        
        // Settings Button
        LevelCard settingsCard(fnt);
        float settingsX = w/2.f - 110.f;
        float settingsY = cardY + cardH + 80.f;
        settingsCard.form.setSize({220.f, 80.f});
        settingsCard.form.setPosition({settingsX, settingsY});
        settingsCard.form.setFillColor(sf::Color{150, 80, 180});
        settingsCard.form.setOutlineColor(sf::Color::White);
        settingsCard.form.setOutlineThickness(3.f);
        settingsCard.baseColor = sf::Color{150, 80, 180};
        settingsCard.hoverColor = sf::Color{200, 150, 255};
        
        settingsCard.txt.setString("SETTINGS");
        settingsCard.txt.setCharacterSize(28);
        settingsCard.txt.setFillColor(sf::Color::White);
        sf::FloatRect stb = settingsCard.txt.getLocalBounds();
        settingsCard.txt.setPosition({
            settingsX + (220.f - stb.size.x) / 2.f,
            settingsY + (80.f - stb.size.y) / 2.f - 5.f
        });
        
        settingsCard.lvlNr = -1;
        knoepfe.push_back(settingsCard);
        
        gewahlLvl = 1;
        updateHighlight();
    }
    
    void mausMove(float x,float y){
        for(auto& k:knoepfe){
            k.gehover = k.form.getGlobalBounds().contains({x,y});
        }
    }
    
    void mausKlick(float x,float y){
        for(auto& k:knoepfe){
            if(k.form.getGlobalBounds().contains({x,y})){
                gewahlLvl = k.lvlNr;
                updateHighlight();
                return;
            }
        }
    }
    
    void navigateUp(){
        if(gewahlLvl == 3) gewahlLvl = 1;
        else if(gewahlLvl == -1) gewahlLvl = 1;
        else if(gewahlLvl < 1) gewahlLvl = 1;
        updateHighlight();
    }
    
    void navigateDown(){
        if(gewahlLvl == 1) gewahlLvl = 3;
        else if(gewahlLvl == 2) gewahlLvl = -1;
        else if(gewahlLvl < 1) gewahlLvl = 1;
        updateHighlight();
    }
    
    void navigateLeft(){
        if(gewahlLvl == 2) gewahlLvl = 1;
        else if(gewahlLvl == 3) gewahlLvl = 2;
        else if(gewahlLvl == -1) gewahlLvl = 2;
        else if(gewahlLvl < 1) gewahlLvl = 1;
        updateHighlight();
    }
    
    void navigateRight(){
        if(gewahlLvl == 1) gewahlLvl = 2;
        else if(gewahlLvl == 2) gewahlLvl = 3;
        else if(gewahlLvl == 3) gewahlLvl = 1;
        else if(gewahlLvl < 1) gewahlLvl = 1;
        updateHighlight();
    }
    
    void updateHighlight(){
        for(auto& k:knoepfe){
            if(k.lvlNr == gewahlLvl){
                k.form.setOutlineThickness(5.f);
                k.form.setOutlineColor(sf::Color::Yellow);
            } else if(k.gehover){
                k.form.setOutlineThickness(4.f);
                k.form.setOutlineColor(k.hoverColor);
                k.form.setFillColor(k.hoverColor);
            } else {
                k.form.setOutlineThickness(3.f);
                k.form.setOutlineColor(sf::Color::White);
                k.form.setFillColor(k.baseColor);
            }
        }
    }
    
    void update(float dt){
        for(auto& k:knoepfe){
            if(k.gehover && k.lvlNr != gewahlLvl){
                k.form.setFillColor(k.hoverColor);
                k.form.setOutlineColor(k.hoverColor);
            } else if(k.lvlNr != gewahlLvl){
                k.form.setFillColor(k.baseColor);
                k.form.setOutlineColor(sf::Color::White);
            }
        }
    }
    
    void draw(sf::RenderWindow& w){
        if(titel) w.draw(*titel);
        for(auto& k:knoepfe){
            w.draw(k.form);
            w.draw(k.txt);
            if(k.lvlNr > 0) w.draw(k.subTxt);
        }
    }
    
    int getLvl()const{return gewahlLvl;}
    void reset(){gewahlLvl=1;updateHighlight();}
};

// ──────────────────────────────────────────────────────────────
//  SettingsMenu
// ──────────────────────────────────────────────────────────────

class SettingsMenu {
public:
    sf::Font fnt;
    std::optional<sf::Text> titel;
    std::vector<Knopf> knoepfe;
    std::vector<sf::Color> tabColors;
    int gewahlTab = 0; // 0=Audio, 1=Controls
    float audioVolume = 100.f; // 0-100
    sf::RectangleShape contentCard;
    sf::RectangleShape footerCard;
    
    SettingsMenu(int w, int h){
        if(!fnt.openFromFile("JetBrainsMonoNLNerdFontPropo-Light.ttf"))
            std::cerr<<"font fehler\n";
        
        titel.emplace(fnt, "SETTINGS", 64);
        titel->setFillColor(sf::Color::White);
        titel->setPosition({w/2.f-160.f, 70.f});
        
        tabColors = { sf::Color{100, 180, 255}, sf::Color{170, 120, 255} };
        std::vector<std::string> tabs = {"AUDIO", "CONTROLS"};
        float bw = 240.f, bh = 58.f;
        float sx = w/2.f - (bw*2.f + 30.f)/2.f;
        for(size_t i=0; i<tabs.size(); ++i){
            knoepfe.emplace_back(fnt, tabs[i], 
                sf::Vector2f{sx + (i*280.f), 180.f}, 
                sf::Vector2f{bw, bh});
            knoepfe.back().txt.setCharacterSize(20);
            knoepfe.back().form.setFillColor(sf::Color{24, 30, 56});
            knoepfe.back().form.setOutlineThickness(0.f);
            knoepfe.back().txt.setFillColor(sf::Color{190, 190, 220});
        }
        updateHighlight();
        
        contentCard.setSize({780.f, 360.f});
        contentCard.setPosition({w/2.f - 390.f, 280.f});
        contentCard.setFillColor(sf::Color{18, 24, 48, 220});
        contentCard.setOutlineColor(sf::Color{255, 255, 255, 50});
        contentCard.setOutlineThickness(2.f);
        
        footerCard.setSize({w - 140.f, 84.f});
        footerCard.setPosition({70.f, h - 140.f});
        footerCard.setFillColor(sf::Color{14, 18, 34, 210});
        footerCard.setOutlineColor(sf::Color{255, 255, 255, 50});
        footerCard.setOutlineThickness(1.f);
    }
    
    void navigateLeft(){
        gewahlTab = (gewahlTab - 1 + 2) % 2;
        updateHighlight();
    }
    
    void navigateRight(){
        gewahlTab = (gewahlTab + 1) % 2;
        updateHighlight();
    }
    
    void adjustVolume(int delta){
        if(gewahlTab == 0){
            audioVolume = std::max(0.f, std::min(100.f, audioVolume + delta));
        }
    }
    
    void updateHighlight(){
        for(size_t i=0; i<knoepfe.size(); ++i){
            if((int)i == gewahlTab){
                knoepfe[i].form.setFillColor(tabColors[i]);
                knoepfe[i].txt.setFillColor(sf::Color::White);
            } else {
                knoepfe[i].form.setFillColor(sf::Color{28, 34, 62});
                knoepfe[i].txt.setFillColor(sf::Color{180, 180, 210});
            }
        }
    }
    
    void draw(sf::RenderWindow& win, int w, int h){
        if(titel) win.draw(*titel);
        
        sf::RectangleShape headerBar({400.f, 4.f});
        headerBar.setFillColor(sf::Color{120, 200, 255});
        headerBar.setPosition({w/2.f - 200.f, 160.f});
        win.draw(headerBar);
        
        for(auto& k : knoepfe){
            win.draw(k.form);
            win.draw(k.txt);
        }
        
        win.draw(contentCard);
        
        sf::Text sectionTitle(fnt, gewahlTab == 0 ? "Audio" : "Controls", 36);
        sectionTitle.setFillColor(sf::Color::White);
        sectionTitle.setPosition({contentCard.getPosition().x + 30.f, contentCard.getPosition().y + 30.f});
        win.draw(sectionTitle);
        
        sf::Text sectionDesc(fnt, gewahlTab == 0 ? "Master volume, sound effects and ambience" : "Bewege dich geschmeidig mit den Tasten.", 18);
        sectionDesc.setFillColor(sf::Color{200, 200, 220});
        sectionDesc.setPosition({contentCard.getPosition().x + 30.f, contentCard.getPosition().y + 80.f});
        win.draw(sectionDesc);
        
        if(gewahlTab == 0){
            sf::Text volumeLabel(fnt, "Master Volume", 24);
            volumeLabel.setFillColor(sf::Color::White);
            volumeLabel.setPosition({contentCard.getPosition().x + 40.f, contentCard.getPosition().y + 140.f});
            win.draw(volumeLabel);
            
            sf::RectangleShape track({660.f, 22.f});
            track.setFillColor(sf::Color{40, 48, 88});
            track.setPosition({contentCard.getPosition().x + 40.f, contentCard.getPosition().y + 200.f});
            win.draw(track);
            
            sf::RectangleShape fill({audioVolume * 6.4f, 22.f});
            fill.setFillColor(sf::Color{100, 220, 160});
            fill.setPosition(track.getPosition());
            win.draw(fill);
            
            sf::CircleShape knob(16.f);
            knob.setFillColor(sf::Color{240, 240, 255});
            knob.setPosition(sf::Vector2f(track.getPosition().x + audioVolume * 6.4f - 16.f, track.getPosition().y - 9.f));
            win.draw(knob);
            
            sf::Text valueText(fnt, std::to_string((int)audioVolume) + "%", 24);
            valueText.setFillColor(sf::Color::White);
            valueText.setPosition({contentCard.getPosition().x + 40.f, contentCard.getPosition().y + 240.f});
            win.draw(valueText);
            
            sf::Text hintText(fnt, "Links/Rechts um den Wert zu ändern", 18);
            hintText.setFillColor(sf::Color{170, 170, 210});
            hintText.setPosition({contentCard.getPosition().x + 40.f, contentCard.getPosition().y + 290.f});
            win.draw(hintText);
        } else {
            float y0 = contentCard.getPosition().y + 140.f;
            std::vector<std::pair<std::string, std::string>> rows = {
                {"UP / W", "Nach oben"},
                {"DOWN / S", "Nach unten"},
                {"LEFT / A", "Nach links"},
                {"RIGHT / D", "Nach rechts"},
                {"ENTER / SPACE", "Bestätigen"},
                {"ESC", "Zurück"}
            };
            for(size_t i = 0; i < rows.size(); ++i){
                sf::Text left(fnt, rows[i].first, 22);
                left.setFillColor(sf::Color::White);
                left.setPosition({contentCard.getPosition().x + 40.f, y0 + i * 42.f});
                win.draw(left);
                
                sf::Text right(fnt, rows[i].second, 20);
                right.setFillColor(sf::Color{180, 180, 220});
                right.setPosition({contentCard.getPosition().x + 240.f, y0 + i * 42.f + 2.f});
                win.draw(right);
            }
        }
        
        win.draw(footerCard);
        sf::Text backInfo(fnt, "ESC zum Zurück", 20);
        backInfo.setFillColor(sf::Color{180, 180, 255});
        backInfo.setPosition({footerCard.getPosition().x + 30.f, footerCard.getPosition().y + 24.f});
        win.draw(backInfo);
        
        sf::Text tipInfo(fnt, "TabLinks/Rechts navigieren, Links/Rechts ändern", 16);
        tipInfo.setFillColor(sf::Color{150, 150, 200});
        tipInfo.setPosition({footerCard.getPosition().x + 30.f, footerCard.getPosition().y + 48.f});
        win.draw(tipInfo);
    }
};

enum Zustand { START, LVLWAHL, SPIELEN, SHOP, BEENDEN, SETTINGS };

struct Upgrade {
    std::string id;
    std::string name;
    std::string beschreibung;
    int         preis;
    bool        gekauft = false;
    sf::Color   farbe;
};

struct Achievement {
    std::string id;
    std::string name;
    std::string beschreibung;
    bool        freigeschaltet = false;
};

enum class BotTyp { NORMAL, AGGRESSIV, DEFENSIV, BOSS };

class Spiel {
    sf::RenderWindow fenster;
    sf::View gameView;
    static constexpr float GAME_W=1400.f, GAME_H=900.f;
    Zustand zustand=START;
    std::unique_ptr<StartBildschirm>     startScreen;
    std::unique_ptr<LevelAuswahl>        lvlWahl;
    std::unique_ptr<SettingsMenu>        settings;
    std::unique_ptr<PeriodensystemScene> lvl1;
    std::unique_ptr<KartenHandScene>     lvl2;
    sf::Clock uhr;
    int aktivLvl=-1;

    int      winStreak       = 0;
    float    persistentMoney = 0.f;
    int      matchCount      = 0;
    BotTyp   naechsterBot    = BotTyp::NORMAL;
    int      bossCountdown   = 3;

    std::vector<Upgrade> upgrades = {
        {"explosiv_boost",  "Sprengmeister",   "+30% Explosiv-Schaden",          80,  false, sf::Color{255,100,20}},
        {"start_elektronen","Elektriker",       "Startet mit 4 Elektronen",       60,  false, sf::Color{0,180,255}},
        {"gift_dot",        "Giftmischer",      "Toxisch DoT +1 Runde",           70,  false, sf::Color{100,220,60}},
        {"schild_start",    "Schildtraeger",    "Startet jedes Match mit Schild 20",50, false, sf::Color{60,120,255}},
        {"kettenbonus",     "Kettenreakteur",   "Kettenbonus +10$ pro Element",   90,  false, sf::Color{255,200,0}},
        {"katalysator_x3",  "Superkatalysator", "Katalysator gibt x3 statt x2",   120, false, sf::Color{200,150,0}},
        {"magnet_2karten",  "Supermagnet",      "Magnetisch stiehlt 2 Karten",    100, false, sf::Color{180,80,255}},
        {"hp_boost",        "Lebenskraft",      "+25 Max HP pro Match",           80,  false, sf::Color{30,200,80}},
    };

    std::vector<Achievement> achievements = {
        {"erste_nacl",    "Erste Verbindung",  "Lege NaCl auf den Tisch",          false},
        {"toxisch_sieg",  "Vergifter",         "Besiege Bot mit Toxisch-Schaden",  false},
        {"boss_besiegt",  "Boss-Killer",       "Besiege einen Boss-Bot",           false},
        {"streak5",       "Auf Hochtouren",    "Erreiche Win-Streak 5",            false},
        {"elektronen10",  "Elektronen-Meister","Benutze 10 Elektronen in einem Match", false},
        {"vollekto",      "Perfekte Oktet",    "Lege 3 vollst. Oktetregel-Verbindungen in einer Runde", false},
    };
    std::vector<std::string> neueAchievements;
    float achievementTimer = 0.f;

    int  shopHovIdx  = -1;
    bool shopHovBack = false;
    int  elektronenBenutzt = 0;

    // Shop-Tabs
    enum class ShopTab { KARTEN, DECK_BUILDER };
    ShopTab shopTab = ShopTab::KARTEN;
    int  deckBuilderHovIdx = -1;  // welche Karte gehovered

    // Shop-Zähler: jede 3. Runde kommt der Upgrade-Shop
    int shopBesuchZaehler = 0;
    bool istUpgradeShop   = false;

    // ── Shop-Angebote ──
    std::vector<int> shopAngebote;
    std::mt19937     shopRng{std::random_device{}()};

    struct KartenAngebot {
        int  elemIdx;
        int  preis;
        bool gekauft = false;
    };
    std::vector<KartenAngebot> kartenAngebote;
    std::map<int,int> gekaufteKarten; // elemIdx → Anzahl extra

    // ── Passive Fähigkeiten ──
    struct PassiveFaehigkeit {
        std::string name;
        std::string beschreibung;
        int         rundenGespielt = 0;  // Fortschritt
        int         schwelle       = 5;  // alle X Runden leveln
        int         level          = 0;
        int         maxLevel       = 3;
    };
    std::vector<PassiveFaehigkeit> passives = {
        {"Alchemist",   "Alle 5 Runden: +5% Geld-Bonus",   0, 5, 0, 3},
        {"Ausdauer",    "Alle 5 Runden: +5 Max-HP",         0, 5, 0, 3},
        {"Schueler",     "Alle 3 Runden: Gratis Karte",      0, 3, 0, 3},
    };
    int passiveRundenZaehler = 0;

    void aktualisierePassives(){
        passiveRundenZaehler++;
        for(auto& p : passives){
            if(p.level >= p.maxLevel) continue;
            p.rundenGespielt++;
            if(p.rundenGespielt >= p.schwelle){
                p.rundenGespielt = 0;
                p.level++;
            }
        }
    }

    void erneuereShopAngebote(){
        shopBesuchZaehler++;
        istUpgradeShop = (shopBesuchZaehler % 3 == 0);
        shopAngebote.clear();
        kartenAngebote.clear();

        if(istUpgradeShop){
            // ── Upgrade-Shop: 3 zufällige nicht-gekaufte Upgrades ──
            std::vector<int> verfuegbar;
            for(int i=0;i<(int)upgrades.size();++i)
                if(!upgrades[i].gekauft) verfuegbar.push_back(i);
            std::shuffle(verfuegbar.begin(), verfuegbar.end(), shopRng);
            int anzahl = std::min(3, (int)verfuegbar.size());
            for(int i=0;i<anzahl;++i) shopAngebote.push_back(verfuegbar[i]);
        } else {
            // ── Karten-Shop: 2 zufällige Atom-Karten + 1 Spezial-Karte ──
            // Atom-Karten: zufällig aus allen Elementen, Preis = Wert*3 gerundet
            std::vector<int> alleElems;
            for(int i=0;i<(int)elemente.size();++i) alleElems.push_back(i);
            std::shuffle(alleElems.begin(), alleElems.end(), shopRng);
            int atomAnz = 0;
            for(int i=0;i<(int)alleElems.size() && atomAnz<2;++i){
                int idx = alleElems[i];
                int preis = std::max(10, (int)(getWert(idx) * 3.f));
                kartenAngebote.push_back({idx, preis, false});
                atomAnz++;
            }
            // Spezial-Karten: 1 zufällige aus {Elektron, Säure, Katalysator, Schild}
            std::vector<std::pair<int,int>> spezial = {
                {-1, 15},  // Elektron
                {-2, 40},  // Säure
                {-3, 50},  // Katalysator
                {-4, 35},  // Schild
            };
            std::shuffle(spezial.begin(), spezial.end(), shopRng);
            kartenAngebote.push_back({spezial[0].first, spezial[0].second, false});
        }
    }

public:
    float viewOffsetX=0.f, viewOffsetY=0.f, viewScaleX=1.f, viewScaleY=1.f;

    void aktualisiereView(){
        sf::Vector2u ws=fenster.getSize();
        float winW=(float)ws.x, winH=(float)ws.y;
        float winRatio=winW/winH;
        float gameRatio=GAME_W/GAME_H;
        float drawW,drawH;
        if(winRatio>gameRatio){ drawH=winH; drawW=winH*gameRatio; }
        else { drawW=winW; drawH=winW/gameRatio; }
        viewOffsetX=(winW-drawW)/2.f;
        viewOffsetY=(winH-drawH)/2.f;
        viewScaleX=GAME_W/drawW;
        viewScaleY=GAME_H/drawH;
        gameView.setSize({GAME_W,GAME_H});
        gameView.setCenter({GAME_W/2.f,GAME_H/2.f});
        gameView.setViewport(sf::FloatRect{
            {viewOffsetX/winW, viewOffsetY/winH},
            {drawW/winW, drawH/winH}
        });
    }
    sf::Vector2f mapMaus(sf::Vector2i p){
        float gx=(p.x-viewOffsetX)*viewScaleX;
        float gy=(p.y-viewOffsetY)*viewScaleY;
        return {gx,gy};
    }

    Spiel():fenster(sf::VideoMode{sf::Vector2u{1400,900}},"Atoms Game"),
            gameView(sf::FloatRect{{0.f,0.f},{GAME_W,GAME_H}}){
        fenster.setFramerateLimit(60);
        aktualisiereView();
        startScreen=std::make_unique<StartBildschirm>(1400,450);
        lvlWahl=std::make_unique<LevelAuswahl>(1400,450);
        settings=std::make_unique<SettingsMenu>(1400,800);
        // ── NEU: Savestate laden beim Start ──
        ladeSpielstand();
    }

    void run(){
        while(fenster.isOpen()&&zustand!=BEENDEN){
            float dt=uhr.restart().asSeconds();
            events();
            update(dt);
            render();
        }
    }

private:
    void ladeSpielstand(){
        SaveData d;
        if(loadGame(d)){
            persistentMoney = d.persistentMoney;
            winStreak       = d.winStreak;
            matchCount      = d.matchCount;
            for(auto& id : d.gekaufteUpgrades){
                for(auto& u : upgrades) if(u.id==id) u.gekauft=true;
            }
        }
    }

    void speichereSpielstand(){
        SaveData d;
        d.persistentMoney = persistentMoney;
        d.winStreak       = winStreak;
        d.matchCount      = matchCount;
        for(auto& u : upgrades) if(u.gekauft) d.gekaufteUpgrades.push_back(u.id);
        saveGame(d);
    }

    void starteKartenSpiel(){
        lvl2=std::make_unique<KartenHandScene>();
        lvl2->winStreak       = winStreak;
        lvl2->persistentMoney = persistentMoney;
        for(auto& u:upgrades){
            if(!u.gekauft) continue;
            if(u.id=="explosiv_boost")   lvl2->upgradeExplosivBoost=true;
            if(u.id=="start_elektronen") lvl2->upgradeStartElektronen=true;
            if(u.id=="gift_dot")         lvl2->upgradeGiftDot=true;
            if(u.id=="schild_start")     lvl2->upgradeSchildStart=true;
            if(u.id=="kettenbonus")      lvl2->upgradeKettenbonus=true;
            if(u.id=="katalysator_x3")   lvl2->upgradeKatalysatorX3=true;
            if(u.id=="magnet_2karten")   lvl2->upgradeMagnet2=true;
            if(u.id=="hp_boost")         lvl2->upgradeHpBoost=true;
        }
        if(naechsterBot==BotTyp::BOSS)     lvl2->botTyp=1;
        else if(naechsterBot==BotTyp::AGGRESSIV) lvl2->botTyp=2;
        else if(naechsterBot==BotTyp::DEFENSIV)  lvl2->botTyp=3;
        else lvl2->botTyp=0;
        lvl2->starteSpiel();
        // ── Gekaufte Karten aus dem Shop ins Deck mischen ──
        for(auto& [elemIdx, anzahl] : gekaufteKarten){
            for(int k=0;k<anzahl;++k){
                // Ans Ende des Decks hängen, dann nochmal shufflen
                lvl2->deck.push_back(elemIdx);
            }
        }
        if(!gekaufteKarten.empty())
            std::shuffle(lvl2->deck.begin(), lvl2->deck.end(), shopRng);

        // ── Passive Fähigkeiten anwenden ──
        for(auto& p : passives){
            if(p.level <= 0) continue;
            if(p.name == "Ausdauer"){
                lvl2->spielerHP = std::min(lvl2->spielerHP + p.level * 5.f, 150.f);
            } else if(p.name == "Schueler" && p.level >= 1){
                // Gratis-Startkarte: zufälliges mittleres Element
                std::vector<int> mid;
                for(int i=0;i<(int)elemWert.size();++i)
                    if(elemWert[i]>5.f && elemWert[i]<14.f) mid.push_back(i);
                if(!mid.empty()){
                    std::uniform_int_distribution<int> ri(0,(int)mid.size()-1);
                    int idx=mid[ri(shopRng)];
                    lvl2->deck.push_back(idx);
                }
            }
        }
    }

    void events(){
        while(const std::optional ev=fenster.pollEvent()){
            if(ev->is<sf::Event::Closed>()){ speichereSpielstand(); fenster.close(); }
            else if(ev->is<sf::Event::Resized>()) aktualisiereView();
            else if(const auto* k=ev->getIf<sf::Event::KeyPressed>()){
                // DEBUG: Zeige welche Taste gedrückt wird
                // std::cout << "Key pressed: " << (int)k->code << " | Zustand: " << zustand << std::endl;
                
                if(Controls::isBack(*k)){
                    if(zustand==SHOP){
                        zustand=LVLWAHL; lvlWahl->reset();
                    }
                    else if(zustand==SPIELEN){
                        if(lvl2&&lvl2->zeigeEndscreen) continue;
                        zustand=LVLWAHL;lvlWahl->reset();
                    }
                    else if(zustand==LVLWAHL){
                        zustand=START; startScreen->reset();
                    }
                    else if(zustand==SETTINGS){
                        // Zurück zur vorherigen Scene
                        zustand=START; startScreen->reset();
                    }
                }
                else if(Controls::isConfirm(*k)){
                    if(zustand==START){
                        int opt = startScreen->getOpt();
                        std::cout << "START: opt=" << opt << std::endl;
                        if(opt == 0){
                            // Play
                            zustand=LVLWAHL;
                            lvlWahl->reset();
                        }
                        else if(opt == 1){
                            // Settings
                            zustand=SETTINGS;
                        }
                        else if(opt >= 2){
                            zustand=BEENDEN;
                        }
                    }
                    else if(zustand==LVLWAHL){
                        // Level starten oder Settings
                        int lvl = lvlWahl->getLvl();
                        std::cout << "LVLWAHL: lvl=" << lvl << std::endl;
                        if(lvl == -1){
                            // Settings
                            zustand=SETTINGS;
                        }
                        else if(lvl > 0){
                            aktivLvl = lvl;
                            if(lvl == 1){
                                lvl1 = std::make_unique<PeriodensystemScene>();
                                zustand = SPIELEN;
                            } else if(lvl == 2 || lvl == 3){
                                // Level 2 und 3 sind dieselbe Spielmode
                                starteKartenSpiel();
                                zustand = SPIELEN;
                            }
                        }
                    }
                }
                else if(Controls::isDown(*k)){
                    if(zustand==START){
                        startScreen->navigateDown();
                    }
                    else if(zustand==LVLWAHL){
                        lvlWahl->navigateDown();
                    }
                    else if(zustand==SETTINGS){
                        settings->adjustVolume(-5);
                    }
                }
                else if(Controls::isUp(*k)){
                    if(zustand==START){
                        startScreen->navigateUp();
                    }
                    else if(zustand==LVLWAHL){
                        lvlWahl->navigateUp();
                    }
                    else if(zustand==SETTINGS){
                        settings->adjustVolume(5);
                    }
                }
                else if(Controls::isLeft(*k)){
                    if(zustand==START){
                        startScreen->navigateLeft();
                    }
                    else if(zustand==LVLWAHL){
                        lvlWahl->navigateLeft();
                    }
                    else if(zustand==SETTINGS){
                        settings->navigateLeft();
                    }
                }
                else if(Controls::isRight(*k)){
                    if(zustand==START){
                        startScreen->navigateRight();
                    }
                    else if(zustand==LVLWAHL){
                        lvlWahl->navigateRight();
                    }
                    else if(zustand==SETTINGS){
                        settings->navigateRight();
                    }
                }
            }
            else if(const auto* mm=ev->getIf<sf::Event::MouseMoved>()){
                auto mp=mapMaus(mm->position);
                float x=mp.x,y=mp.y;
                if(zustand==START)startScreen->mausMove(x,y);
                else if(zustand==LVLWAHL)lvlWahl->mausMove(x,y);
                else if(zustand==SHOP) shopMausMove(x,y);
                else if(zustand==SPIELEN&&aktivLvl==1&&lvl1)lvl1->mausMove(x,y);
                else if(zustand==SPIELEN&&aktivLvl==2&&lvl2)lvl2->mausMove(x,y);
            }
            else if(const auto* mb=ev->getIf<sf::Event::MouseButtonPressed>()){
                if(mb->button==sf::Mouse::Button::Right){
                    auto mp=mapMaus(mb->position);
                    if(zustand==SPIELEN&&aktivLvl==2&&lvl2) lvl2->rechtsPress(mp.x,mp.y);
                }
                if(mb->button==sf::Mouse::Button::Left){
                    auto mp=mapMaus(mb->position);
                    float x=mp.x,y=mp.y;
                    if(zustand==START){
                        if(startScreen->mausKlick(x,y)){
                            int opt=startScreen->getOpt();
                            if(opt==0){zustand=LVLWAHL;lvlWahl->reset();}
                            else if(opt==1){zustand=SETTINGS;}
                            else if(opt==2){ /* Info */ }
                            else if(opt==3){zustand=BEENDEN;}
                        }
                    }
                    else if(zustand==LVLWAHL){
                        lvlWahl->mausKlick(x,y);
                        aktivLvl=lvlWahl->getLvl();
                        if(aktivLvl==1){lvl1=std::make_unique<PeriodensystemScene>();zustand=SPIELEN;}
                        else if(aktivLvl==2){starteKartenSpiel();zustand=SPIELEN;}
                        else if(aktivLvl!=-1)zustand=SPIELEN;
                    }
                    else if(zustand==SHOP) shopMausKlick(x,y);
                    else if(zustand==SPIELEN&&aktivLvl==1&&lvl1)lvl1->mausKlick(x,y);
                    else if(zustand==SPIELEN&&aktivLvl==2&&lvl2)lvl2->mausPress(x,y);
                }
            }
            else if(const auto* mu=ev->getIf<sf::Event::MouseButtonReleased>()){
                if(mu->button==sf::Mouse::Button::Left&&zustand==SPIELEN&&aktivLvl==2&&lvl2){
                    auto mp=mapMaus(mu->position);
                    lvl2->mausRelease(mp.x,mp.y);
                }
            }
        }
    }

    std::mt19937 rng{std::random_device{}()};

    void pruefeAchievements(){
        if(!lvl2) return;
        auto unlock=[&](const std::string& id){
            for(auto& a:achievements){
                if(a.id==id && !a.freigeschaltet){
                    a.freigeschaltet=true;
                    neueAchievements.push_back(a.name);
                    achievementTimer=3.f;
                }
            }
        };
        if(winStreak>=5) unlock("streak5");
        if(lvl2->spielerGewann && naechsterBot==BotTyp::BOSS) unlock("boss_besiegt");
        if(elektronenBenutzt>=10) unlock("elektronen10");
    }

    void update(float dt){
        if(achievementTimer>0.f) achievementTimer-=dt;
        if(zustand==SHOP) return;
        if(zustand==START && startScreen) startScreen->update(dt);
        if(zustand==LVLWAHL && lvlWahl) lvlWahl->update(dt);
        if(zustand==SPIELEN&&aktivLvl==1&&lvl1)lvl1->update(dt);
        if(zustand==SPIELEN&&aktivLvl==2&&lvl2){
            lvl2->update(dt);

            if(lvl2->willWeiter || lvl2->willLeave){
                if(lvl2->spielerGewann){
                    winStreak++;
                } else {
                    winStreak=0;
                }
                pruefeAchievements();

                if(lvl2->willLeave){
                    persistentMoney = lvl2->persistentMoney;
                    elektronenBenutzt = 0;
                    speichereSpielstand();  // ── NEU: speichern beim Verlassen
                    zustand=LVLWAHL;
                    lvlWahl->reset();
                    lvl2.reset();
                } else if(lvl2->spielerGewann){
                    persistentMoney = lvl2->persistentMoney;
                    matchCount++;
                    bossCountdown--;
                    if(bossCountdown<=0){
                        naechsterBot=BotTyp::BOSS;
                        bossCountdown=3;
                    } else {
                        std::uniform_int_distribution<int> ri(0,2);
                        int r=ri(rng);
                        naechsterBot=(r==0)?BotTyp::AGGRESSIV:(r==1)?BotTyp::DEFENSIV:BotTyp::NORMAL;
                    }
                    speichereSpielstand();
                    shopHovIdx=-1; shopHovBack=false;
                    shopTab=ShopTab::KARTEN; deckBuilderHovIdx=-1;
                    aktualisierePassives();
                    erneuereShopAngebote();
                    sfx().play("shop");
                    zustand=SHOP;
                    lvl2.reset();
                } else {
                    persistentMoney = lvl2->persistentMoney;
                    naechsterBot=BotTyp::NORMAL;
                    aktivLvl=2;
                    starteKartenSpiel();
                }
            }
        }
    }

    // ─── Hilfsfunktion: Shop-Upgrade-Karte zeichnen ───────────────
    // KW=200, KH=320 — große Karten wie im Spiel
    static constexpr float SHOP_KW = 200.f;
    static constexpr float SHOP_KH = 320.f;

    void drawUpgradeKarte(sf::RenderWindow& win, const sf::Font& fnt,
                          const Upgrade& u, sf::Vector2f pos, bool hov, bool kannKaufen)
    {
        float kw = SHOP_KW, kh = SHOP_KH;
        float hovOff = hov ? -10.f : 0.f;
        pos.y += hovOff;

        // ── Schatten ──
        sf::RectangleShape shadow({kw, kh});
        shadow.setPosition({pos.x+5.f, pos.y+7.f});
        shadow.setFillColor(sf::Color{0,0,0,100});
        win.draw(shadow);

        // ── Karten-Hintergrund ──
        sf::Color bgCol = u.gekauft  ? sf::Color{10,28,10}
                        : !kannKaufen? sf::Color{20,12,12}
                        : hov        ? sf::Color{28,20,50}
                                     : sf::Color{14,10,30};
        sf::RectangleShape card({kw, kh});
        card.setPosition(pos);
        card.setFillColor(bgCol);
        sf::Color rimCol = u.gekauft    ? sf::Color{40,180,40}
                         : !kannKaufen  ? sf::Color{60,40,40}
                                        : u.farbe;
        card.setOutlineColor(rimCol);
        card.setOutlineThickness(hov ? 3.f : 2.f);
        win.draw(card);

        // ── Farbiger Header-Streifen ──
        float headerH = kh * 0.18f;
        sf::RectangleShape hdr({kw - 4.f, headerH});
        hdr.setPosition({pos.x + 2.f, pos.y + 2.f});
        hdr.setFillColor(u.gekauft ? sf::Color{20,80,20} : (kannKaufen ? u.farbe : sf::Color{60,40,40}));
        win.draw(hdr);

        // ── Upgrade-Symbol (großes Icon aus dem Namen) ──
        // Erster Buchstabe groß als zentrales Symbol
        std::string icon = u.name.empty() ? "?" : std::string(1, u.name[0]);
        sf::Text iconTxt{fnt, icon, 52};
        iconTxt.setFillColor(u.gekauft ? sf::Color{40,200,40,160} : sf::Color{255,255,255,210});
        sf::FloatRect ib = iconTxt.getLocalBounds();
        float iconCX = pos.x + kw/2.f - ib.size.x/2.f;
        float iconCY = pos.y + headerH + (kh*0.35f) - ib.size.y/2.f;
        iconTxt.setPosition({iconCX, iconCY});
        win.draw(iconTxt);

        // ── Leuchtkreis hinter Icon ──
        float glowR = 38.f;
        sf::CircleShape glow(glowR);
        glow.setOrigin({glowR, glowR});
        glow.setPosition({pos.x + kw/2.f, pos.y + headerH + kh*0.35f});
        sf::Color gc = u.gekauft ? sf::Color{40,180,40,40} : sf::Color(u.farbe.r, u.farbe.g, u.farbe.b, 40);
        glow.setFillColor(gc);
        glow.setOutlineColor(sf::Color(u.farbe.r, u.farbe.g, u.farbe.b, 80));
        glow.setOutlineThickness(2.f);
        win.draw(glow);
        win.draw(iconTxt); // nochmal drüber

        // ── Upgrade-Name ──
        sf::Text nmTxt{fnt, u.name, 14};
        nmTxt.setFillColor(u.gekauft ? sf::Color{80,220,80} : sf::Color::White);
        sf::FloatRect nb = nmTxt.getLocalBounds();
        nmTxt.setPosition({pos.x + kw/2.f - nb.size.x/2.f, pos.y + kh*0.65f});
        win.draw(nmTxt);

        // ── Beschreibung (zeilenweise umbrechen bei ~20 Zeichen) ──
        std::string desc = u.beschreibung;
        float descY = pos.y + kh * 0.73f;
        // Einfache Umbruchlogik
        std::vector<std::string> zeilen;
        std::string wort, zeile;
        for(char c : desc + ' '){
            if(c==' '){
                if(!zeile.empty() && zeile.size()+wort.size()>22){ zeilen.push_back(zeile); zeile=wort; }
                else { if(!zeile.empty()) zeile+=' '; zeile+=wort; }
                wort.clear();
            } else wort+=c;
        }
        if(!zeile.empty()) zeilen.push_back(zeile);
        for(auto& z : zeilen){
            sf::Text dTxt{fnt, z, 9};
            dTxt.setFillColor(sf::Color{160,160,190});
            sf::FloatRect db = dTxt.getLocalBounds();
            dTxt.setPosition({pos.x + kw/2.f - db.size.x/2.f, descY});
            win.draw(dTxt);
            descY += 13.f;
        }

        // ── Preis-Badge unten ──
        float badgeY = pos.y + kh - 38.f;
        sf::RectangleShape badge({kw - 20.f, 28.f});
        badge.setPosition({pos.x + 10.f, badgeY});
        if(u.gekauft){
            badge.setFillColor(sf::Color{20,60,20});
            badge.setOutlineColor(sf::Color{40,180,40});
        } else if(kannKaufen){
            badge.setFillColor(sf::Color{30,25,0});
            badge.setOutlineColor(sf::Color{255,215,0});
        } else {
            badge.setFillColor(sf::Color{40,10,10});
            badge.setOutlineColor(sf::Color{160,50,50});
        }
        badge.setOutlineThickness(1.5f);
        win.draw(badge);

        std::string preisStr = u.gekauft ? "GEKAUFT"
                             : kannKaufen ? std::to_string(u.preis) + " $"
                                          : std::to_string(u.preis) + " $ – zu wenig";
        sf::Color preisCol = u.gekauft ? sf::Color{40,200,40}
                           : kannKaufen ? sf::Color{255,215,0}
                                        : sf::Color{180,80,80};
        sf::Text pTxt{fnt, preisStr, 11};
        pTxt.setFillColor(preisCol);
        sf::FloatRect pb = pTxt.getLocalBounds();
        pTxt.setPosition({pos.x + kw/2.f - pb.size.x/2.f, badgeY + 6.f});
        win.draw(pTxt);
    }

    // ─── shopKartenPositionen: 3 Karten zentriert ────────────────
    sf::Vector2f shopKartenPos(int slot) const {
        // 3 Karten, zentriert bei x=700, mit Abstand 40px
        float totalW = 3.f * SHOP_KW + 2.f * 40.f;
        float startX = 700.f - totalW / 2.f;
        return {startX + slot * (SHOP_KW + 40.f), 170.f};
    }

    void drawShop(sf::RenderWindow& win){
        const sf::Font& fnt=startScreen->fnt;
        win.clear(sf::Color{5,3,15});

        // ── Hintergrund ──
        for(int i=0;i<28;++i){
            sf::RectangleShape line({1400.f,1.f}); line.setPosition({0.f,(float)i*35.f});
            line.setFillColor(sf::Color{255,255,255,5}); win.draw(line);
        }

        // ── Kompakter Header ──
        std::string titelStr = istUpgradeShop ? "[U] UPGRADE SHOP" : "[K] KARTEN SHOP";
        sf::Text titel{fnt,titelStr,26};
        titel.setFillColor(sf::Color{255,215,0});
        titel.setPosition({20.f,12.f}); win.draw(titel);

        sf::Text bank{fnt,std::to_string((int)persistentMoney)+" $",22};
        bank.setFillColor(sf::Color{255,215,0});
        sf::FloatRect bb2=bank.getLocalBounds();
        bank.setPosition({700.f-bb2.size.x/2.f,14.f}); win.draw(bank);

        // ── Boss-Countdown / Next Bot (rechts) ──
        if(naechsterBot==BotTyp::BOSS){
            sf::Text bw{fnt,"!! BOSS",16}; bw.setFillColor(sf::Color{255,60,60});
            bw.setPosition({1100.f,14.f}); win.draw(bw);
        } else {
            // Pip-Countdown
            for(int p=0;p<3;++p){
                bool voll = p < (3-bossCountdown);
                sf::CircleShape pip(6.f); pip.setOrigin({6.f,6.f});
                pip.setPosition({1100.f+p*18.f,22.f});
                pip.setFillColor(voll?sf::Color{220,50,50}:sf::Color{50,30,30});
                pip.setOutlineColor(sf::Color{140,40,40}); pip.setOutlineThickness(1.5f);
                win.draw(pip);
            }
            sf::Text pl{fnt,"boss",8}; pl.setFillColor(sf::Color{100,60,60});
            pl.setPosition({1056.f,16.f}); win.draw(pl);
            std::string nb2s=(naechsterBot==BotTyp::AGGRESSIV)?"AGG":(naechsterBot==BotTyp::DEFENSIV)?"DEF":"NRM";
            sf::Text nb2{fnt,nb2s,11}; nb2.setFillColor(sf::Color{120,120,140});
            nb2.setPosition({1160.f,14.f}); win.draw(nb2);
        }

        // ── Tab-Leiste ──
        struct Tab { std::string lbl; ShopTab tab; float x; };
        std::vector<Tab> tabs = {{"Karten",ShopTab::KARTEN,20.f},{"Deck",ShopTab::DECK_BUILDER,130.f}};
        for(auto& t : tabs){
            bool active=(shopTab==t.tab);
            sf::Color bg=active?sf::Color{40,30,70}:sf::Color{15,10,30};
            sf::Color rim=active?sf::Color{180,140,255}:sf::Color{60,50,90};
            zeichneRundeRect(win,{t.x,48.f},{100.f,22.f},bg,rim,active?2.f:1.f,5.f);
            sf::Text tl{fnt,t.lbl,11}; tl.setFillColor(active?sf::Color{220,200,255}:sf::Color{120,110,150});
            sf::FloatRect tlb=tl.getLocalBounds();
            tl.setPosition({t.x+50.f-tlb.size.x/2.f,51.f}); win.draw(tl);
        }

        // ── Passive-Panel (rechts oben, kompakt) ──
        {
            float ppX=1250.f, ppY=48.f, ppW=130.f, ppH=22.f*passives.size()+8.f;
            zeichneRundeRect(win,{ppX,ppY},{ppW,ppH},sf::Color{8,5,20,200},sf::Color{50,40,80},1.f,6.f);
            sf::Text pptit{fnt,"Passiv",8}; pptit.setFillColor(sf::Color{120,100,160});
            pptit.setPosition({ppX+4.f,ppY+2.f}); win.draw(pptit);
            float py2=ppY+14.f;
            for(auto& p:passives){
                sf::Color pc=p.level>0?sf::Color{180,160,255}:sf::Color{70,60,100};
                std::string bar="";
                for(int i=0;i<p.maxLevel;++i) bar+=(i<p.level?"*":"o");
                sf::Text pt{fnt,p.name+" "+bar,8}; pt.setFillColor(pc);
                pt.setPosition({ppX+4.f,py2}); win.draw(pt);
                // Fortschrittsanzeige
                if(p.level<p.maxLevel && p.rundenGespielt>0){
                    float prog=(float)p.rundenGespielt/p.schwelle;
                    sf::RectangleShape pb({(ppW-8.f)*prog,3.f}); pb.setPosition({ppX+4.f,py2+11.f});
                    pb.setFillColor(sf::Color{120,100,200}); win.draw(pb);
                }
                py2+=22.f;
            }
        }

        sf::RectangleShape trenn({1380.f,1.f}); trenn.setPosition({10.f,76.f});
        trenn.setFillColor(sf::Color{50,40,80}); win.draw(trenn);

        if(shopTab == ShopTab::DECK_BUILDER){
            // ════ DECK-BUILDER ════
            sf::Text dbtit{fnt,"— Karten aus Deck entfernen (Refund 50%) —",13};
            dbtit.setFillColor(sf::Color{160,140,220});
            sf::FloatRect dtb3=dbtit.getLocalBounds();
            dbtit.setPosition({700.f-dtb3.size.x/2.f,88.f}); win.draw(dbtit);

            if(gekaufteKarten.empty()){
                sf::Text leer{fnt,"Noch keine Extra-Karten im Deck",16};
                leer.setFillColor(sf::Color{80,70,120});
                sf::FloatRect lb=leer.getLocalBounds();
                leer.setPosition({700.f-lb.size.x/2.f,380.f}); win.draw(leer);
            } else {
                constexpr float DBW=100.f, DBH=140.f, DBGAP=24.f;
                int n=(int)gekaufteKarten.size();
                float totalDBW=n*(DBW+DBGAP)-DBGAP;
                float dbStartX=std::max(20.f,700.f-totalDBW/2.f);
                float dbY=110.f;
                int slot2=0;
                for(auto& [idx,anz]:gekaufteKarten){
                    if(anz<=0){slot2++;continue;}
                    float cx3=dbStartX+slot2*(DBW+DBGAP);
                    bool hov2=(deckBuilderHovIdx==slot2);
                    sf::Vector2f dp{cx3,dbY+(hov2?-6.f:0.f)};
                    static std::vector<Elektron> ne2;
                    if(idx>=0) zeichneKarteRund(win,fnt,elemente[idx],dp,DBW,DBH,hov2,false,ne2);
                    else zeichneSpezialKarte(win,fnt,idx,dp,DBW,DBH,hov2);
                    // Anzahl-Badge
                    sf::Text ab{fnt,"x"+std::to_string(anz),10}; ab.setFillColor(sf::Color::White);
                    zeichneRundeRect(win,{dp.x+DBW-22.f,dp.y+DBH-20.f},{22.f,18.f},
                        sf::Color{0,0,0,180},sf::Color{180,180,180},1.f,4.f);
                    sf::FloatRect abb=ab.getLocalBounds();
                    ab.setPosition({dp.x+DBW-11.f-abb.size.x/2.f,dp.y+DBH-18.f}); win.draw(ab);
                    // Entfernen-Button
                    int refund=std::max(5,(int)(getWert(idx)*1.5f));
                    std::string rbStr=hov2?"-1 (+"+std::to_string(refund)+"$)":"entfernen";
                    sf::Color rbCol=hov2?sf::Color{255,120,120}:sf::Color{140,60,60};
                    sf::Text rb{fnt,rbStr,8}; rb.setFillColor(rbCol);
                    sf::FloatRect rbb=rb.getLocalBounds();
                    zeichneRundeRect(win,{dp.x,dp.y+DBH+4.f},{DBW,18.f},sf::Color{30,8,8},rbCol,1.f,4.f);
                    rb.setPosition({dp.x+DBW/2.f-rbb.size.x/2.f,dp.y+DBH+6.f}); win.draw(rb);
                    slot2++;
                }
            }
        } else if(istUpgradeShop){
            // ════ UPGRADE-SHOP ════
            sf::Text angebotLabel{fnt,"— Spezielle Upgrades —",14};
            angebotLabel.setFillColor(sf::Color{200,150,60});
            sf::FloatRect alb=angebotLabel.getLocalBounds();
            angebotLabel.setPosition({700.f-alb.size.x/2.f,135.f}); win.draw(angebotLabel);

            if(shopAngebote.empty()){
                sf::Text leer{fnt,"Alle Upgrades bereits gekauft!",20};
                leer.setFillColor(sf::Color{100,200,100});
                sf::FloatRect lb=leer.getLocalBounds();
                leer.setPosition({700.f-lb.size.x/2.f,380.f}); win.draw(leer);
            } else {
                for(int slot=0;slot<(int)shopAngebote.size();++slot){
                    int ui=shopAngebote[slot];
                    auto& u=upgrades[ui];
                    bool hov=(shopHovIdx==slot);
                    bool kannKaufen=(persistentMoney>=u.preis);
                    drawUpgradeKarte(win,fnt,u,shopKartenPos(slot),hov,kannKaufen);
                }
            }
        } else {
            // ════ KARTEN-SHOP ════
            sf::Text angebotLabel{fnt,"— Karten kaufen (werden dauerhaft ins Deck gemischt) —",13};
            angebotLabel.setFillColor(sf::Color{140,180,220});
            sf::FloatRect alb=angebotLabel.getLocalBounds();
            angebotLabel.setPosition({700.f-alb.size.x/2.f,135.f}); win.draw(angebotLabel);

            // Karten-Positionen: 3 Karten, etwas größer als Handkarten
            constexpr float CKW=110.f, CKH=155.f, CGAP=60.f;
            float totalCW = 3.f*CKW + 2.f*CGAP;
            float cStartX = 700.f - totalCW/2.f;
            float cY      = 175.f;

            for(int slot=0;slot<(int)kartenAngebote.size();++slot){
                auto& ka = kartenAngebote[slot];
                sf::Vector2f cpos{cStartX + slot*(CKW+CGAP), cY};
                bool hov = (shopHovIdx==slot);
                bool kannKaufen = (!ka.gekauft && persistentMoney>=ka.preis);
                float hovOff = hov ? -8.f : 0.f;
                sf::Vector2f drawPos = {cpos.x, cpos.y + hovOff};

                // Schatten
                sf::RectangleShape shadow({CKW,CKH});
                shadow.setPosition({drawPos.x+4.f, drawPos.y+5.f});
                shadow.setFillColor(sf::Color{0,0,0,90}); win.draw(shadow);

                if(ka.gekauft){
                    sf::RectangleShape dim({CKW,CKH}); dim.setPosition(drawPos);
                    dim.setFillColor(sf::Color{20,35,20}); dim.setOutlineColor(sf::Color{40,140,40});
                    dim.setOutlineThickness(2.f); win.draw(dim);
                    sf::Text ok{fnt,"ok",28}; ok.setFillColor(sf::Color{40,200,40});
                    sf::FloatRect ob=ok.getLocalBounds();
                    ok.setPosition({drawPos.x+CKW/2.f-ob.size.x/2.f, drawPos.y+CKH/2.f-ob.size.y/2.f});
                    win.draw(ok);
                } else if(ka.elemIdx>=0){
                    static std::vector<Elektron> noEleks;
                    zeichneKarteRund(win,fnt,elemente[ka.elemIdx],drawPos,CKW,CKH,hov,false,noEleks);
                    if(!kannKaufen){
                        sf::RectangleShape dim({CKW,CKH}); dim.setPosition(drawPos);
                        dim.setFillColor(sf::Color{0,0,0,110}); win.draw(dim);
                    }
                } else {
                    zeichneSpezialKarte(win,fnt,ka.elemIdx,drawPos,CKW,CKH,hov);
                    if(!kannKaufen){
                        sf::RectangleShape dim({CKW,CKH}); dim.setPosition(drawPos);
                        dim.setFillColor(sf::Color{0,0,0,110}); win.draw(dim);
                    }
                }

                // Preis-Badge
                float badgeY = drawPos.y + CKH + 6.f;
                sf::RectangleShape badge({CKW, 24.f}); badge.setPosition({drawPos.x, badgeY});
                sf::Color badgeBg  = ka.gekauft ? sf::Color{15,40,15} : kannKaufen ? sf::Color{30,25,0} : sf::Color{35,10,10};
                sf::Color badgeRim = ka.gekauft ? sf::Color{40,160,40} : kannKaufen ? sf::Color{255,215,0} : sf::Color{130,50,50};
                badge.setFillColor(badgeBg); badge.setOutlineColor(badgeRim);
                badge.setOutlineThickness(1.5f); win.draw(badge);
                std::string preisStr = ka.gekauft ? "ok" : std::to_string(ka.preis)+"$";
                sf::Color preisCol = ka.gekauft ? sf::Color{60,200,60} : kannKaufen ? sf::Color{255,215,0} : sf::Color{160,70,70};
                sf::Text pTxt{fnt,preisStr,10}; pTxt.setFillColor(preisCol);
                sf::FloatRect pb=pTxt.getLocalBounds();
                pTxt.setPosition({drawPos.x+CKW/2.f-pb.size.x/2.f, badgeY+4.f}); win.draw(pTxt);

                // Rarity-Badge
                if(!ka.gekauft){
                    Rarity rar = kartenRarity(ka.elemIdx);
                    if(rar != Rarity::NORMAL){
                        sf::Color rc = rarityFarbe(rar);
                        sf::Text rtxt{fnt,rarityName(rar),7}; rtxt.setFillColor(rc);
                        sf::FloatRect rb=rtxt.getLocalBounds();
                        zeichneRundeRect(win,{drawPos.x,drawPos.y-14.f},{rb.size.x+8.f,13.f},
                            sf::Color{0,0,0,180},sf::Color(rc.r,rc.g,rc.b,200),1.f,3.f);
                        rtxt.setPosition({drawPos.x+4.f, drawPos.y-13.f}); win.draw(rtxt);
                    }
                }
            }

            // ── Tooltips NACH allen Karten rendern (damit sie vorne sind) ──
            for(int slot=0;slot<(int)kartenAngebote.size();++slot){
                auto& ka = kartenAngebote[slot];
                if(shopHovIdx!=slot || ka.gekauft || ka.elemIdx<0) continue;
                sf::Vector2f cpos{cStartX + slot*(CKW+CGAP), cY - 8.f};
                float ttX = cpos.x + CKW + 10.f;
                float ttY = cpos.y + 10.f;
                if(ttX + 170.f > 1400.f) ttX = cpos.x - 178.f;
                std::string hint  = elemReaktionHint(ka.elemIdx);
                std::string vStr  = "Valenz: "+std::to_string(elemente[ka.elemIdx].valenz);
                std::string wStr  = "Wert: ~"+std::to_string((int)getWert(ka.elemIdx))+"$";
                float ttH = hint.empty() ? 56.f : 72.f;
                zeichneRundeRect(win,{ttX,ttY},{170.f,ttH},
                    sf::Color{8,6,22,245},sf::Color{120,90,200},2.f,8.f);
                float ty2=ttY+7.f;
                // Name fett oben
                sf::Text tn2{fnt,elemente[ka.elemIdx].name,11};
                tn2.setFillColor(sf::Color::White);
                tn2.setPosition({ttX+8.f,ty2}); win.draw(tn2); ty2+=16.f;
                for(auto& s : {vStr,wStr,hint}){
                    if(s.empty()) continue;
                    sf::Text tt{fnt,s,9}; tt.setFillColor(sf::Color{180,180,210});
                    tt.setPosition({ttX+8.f,ty2}); win.draw(tt); ty2+=14.f;
                }
            }

            // ── Deck-Vorschau rechts im Shop ──
            {
                float dvX=1060.f, dvY=175.f, dvW=280.f, dvH=310.f;
                zeichneRundeRect(win,{dvX,dvY},{dvW,dvH},
                    sf::Color{8,6,22,220},sf::Color{60,50,100},1.5f,8.f);
                sf::Text dvTit{fnt,"Dein Deck ("+std::to_string(gekaufteKarten.size())+" Extras)",11};
                dvTit.setFillColor(sf::Color{160,130,220});
                sf::FloatRect dtb2=dvTit.getLocalBounds();
                dvTit.setPosition({dvX+dvW/2.f-dtb2.size.x/2.f,dvY+6.f}); win.draw(dvTit);

                float cx2=dvX+8.f, cy2=dvY+26.f;
                float cw2=52.f, ch2=20.f;
                int col2=0;
                // Zeige die gekauften Extra-Karten
                bool hatExtras=false;
                for(auto& [idx,anz] : gekaufteKarten){
                    if(anz<=0) continue; hatExtras=true;
                    sf::Color kc = idx>=0 ? elemente[idx].farbe : sf::Color{0,180,255};
                    zeichneRundeRect(win,{cx2,cy2},{cw2,ch2},sf::Color{15,12,30},kc,1.5f,3.f);
                    std::string lbl = idx>=0 ? elemente[idx].sym : "e-";
                    if(anz>1) lbl+=" x"+std::to_string(anz);
                    sf::Text kt{fnt,lbl,8}; kt.setFillColor(sf::Color::White);
                    sf::FloatRect kb=kt.getLocalBounds();
                    kt.setPosition({cx2+cw2/2.f-kb.size.x/2.f, cy2+ch2/2.f-kb.size.y/2.f-1.f});
                    win.draw(kt);
                    cx2+=cw2+4.f; col2++;
                    if(col2>=4){ col2=0; cx2=dvX+8.f; cy2+=ch2+4.f; }
                    if(cy2+ch2>dvY+dvH-8.f) break;
                }
                if(!hatExtras){
                    sf::Text leer2{fnt,"Noch keine Extras",9};
                    leer2.setFillColor(sf::Color{70,60,100});
                    sf::FloatRect lb2=leer2.getLocalBounds();
                    leer2.setPosition({dvX+dvW/2.f-lb2.size.x/2.f,dvY+dvH/2.f}); win.draw(leer2);
                }
            }

            // Hinweis wann der nächste Upgrade-Shop kommt
            // shopBesuchZaehler wurde schon inkrementiert, Upgrade bei % 3 == 0
            int rest = shopBesuchZaehler % 3;          // 1→noch 2, 2→noch 1, 0→gerade jetzt (sollte nicht hier sein)
            int bisUpgrade = (rest == 0) ? 3 : (3 - rest);
            std::string hintStr = "Upgrade-Shop in "+std::to_string(bisUpgrade)+" Runde(n)";
            sf::Text hint{fnt,hintStr,11};
            hint.setFillColor(sf::Color{120,100,160});
            sf::FloatRect hb=hint.getLocalBounds();
            hint.setPosition({700.f-hb.size.x/2.f,500.f}); win.draw(hint);
        }

        // ── Trennlinie ──
        sf::RectangleShape trenn2({1200.f,1.f}); trenn2.setPosition({100.f,510.f});
        trenn2.setFillColor(sf::Color{60,60,80}); win.draw(trenn2);

        // ── Achievements ──
        sf::Text achtit{fnt,"Achievements",15};
        achtit.setFillColor(sf::Color{200,200,100});
        achtit.setPosition({80.f,525.f}); win.draw(achtit);

        float ax=80.f, ay=548.f;
        for(auto& a:achievements){
            sf::Color ac=a.freigeschaltet?sf::Color{255,215,0}:sf::Color{70,70,70};
            sf::Text at{fnt,(a.freigeschaltet?"* ":"o ")+a.name,11};
            at.setFillColor(ac); at.setPosition({ax,ay}); win.draw(at);
            sf::Text ad{fnt,a.beschreibung,8};
            ad.setFillColor(sf::Color{90,90,100}); ad.setPosition({ax+4.f,ay+15.f}); win.draw(ad);
            ax+=310.f;
            if(ax>1200.f){ ax=80.f; ay+=38.f; }
        }

        // ── Stats ──
        sf::Text statsLine{fnt,"Win-Streak: "+std::to_string(winStreak)
            +"   Matches gespielt: "+std::to_string(matchCount), 11};
        statsLine.setFillColor(sf::Color{100,100,120});
        statsLine.setPosition({80.f,740.f}); win.draw(statsLine);

        // ── WEITER-Button ──
        float btnX=700.f-140.f, btnY=775.f, btnW=280.f, btnH=55.f;
        bool bhov=shopHovBack;
        sf::Color bbg=bhov?sf::Color{0,130,55}:sf::Color{0,85,38};
        sf::RectangleShape bb({btnW,btnH}); bb.setPosition({btnX,btnY});
        bb.setFillColor(bbg); bb.setOutlineColor(sf::Color{0,210,85}); bb.setOutlineThickness(2.5f);
        win.draw(bb);
        sf::Text bt{fnt,">> WEITER SPIELEN",17}; bt.setFillColor(sf::Color::White);
        sf::FloatRect btb=bt.getLocalBounds();
        bt.setPosition({btnX+(btnW-btb.size.x)/2.f,btnY+(btnH-btb.size.y)/2.f-2.f}); win.draw(bt);

        // ── Achievement-Popup ──
        if(achievementTimer>0.f && !neueAchievements.empty()){
            float alpha=std::min(1.f,achievementTimer)*255.f;
            sf::RectangleShape pop({420.f,52.f}); pop.setPosition({490.f,840.f});
            pop.setFillColor(sf::Color{30,25,5,(uint8_t)(alpha*0.9f)});
            pop.setOutlineColor(sf::Color{255,215,0,(uint8_t)alpha}); pop.setOutlineThickness(2.f);
            win.draw(pop);
            sf::Text pt{fnt,"* Achievement: "+neueAchievements.back(),13};
            pt.setFillColor(sf::Color{255,215,0,(uint8_t)alpha});
            sf::FloatRect ptb=pt.getLocalBounds();
            pt.setPosition({700.f-ptb.size.x/2.f,854.f}); win.draw(pt);
        }
    }

    void shopMausMove(float x, float y){
        shopHovIdx=-1; shopHovBack=false; deckBuilderHovIdx=-1;
        if(sf::FloatRect{{20.f,48.f},{100.f,22.f}}.contains({x,y})) return;
        if(sf::FloatRect{{130.f,48.f},{100.f,22.f}}.contains({x,y})) return;
        if(shopTab==ShopTab::DECK_BUILDER){
            constexpr float DBW=100.f, DBH=140.f, DBGAP=24.f;
            int n2=(int)gekaufteKarten.size();
            float totalDBW=n2*(DBW+DBGAP)-DBGAP;
            float dbStartX=std::max(20.f,700.f-totalDBW/2.f);
            int slot2=0;
            for(auto& [idx2,anz2]:gekaufteKarten){
                if(anz2>0){
                    float cx3=dbStartX+slot2*(DBW+DBGAP);
                    if(sf::FloatRect{{cx3,110.f},{DBW,DBH+22.f}}.contains({x,y})){
                        deckBuilderHovIdx=slot2; return;
                    }
                }
                slot2++;
            }
        } else if(istUpgradeShop){
            for(int slot=0;slot<(int)shopAngebote.size();++slot){
                sf::Vector2f p=shopKartenPos(slot);
                if(sf::FloatRect{p,{SHOP_KW,SHOP_KH}}.contains({x,y})){
                    shopHovIdx=slot; return;
                }
            }
        } else {
            constexpr float CKW=110.f, CKH=155.f, CGAP=60.f;
            float cStartX=700.f-(3.f*CKW+2.f*CGAP)/2.f;
            for(int slot=0;slot<(int)kartenAngebote.size();++slot){
                if(sf::FloatRect{{cStartX+slot*(CKW+CGAP),175.f},{CKW,CKH+30.f}}.contains({x,y})){
                    shopHovIdx=slot; return;
                }
            }
        }
        if(sf::FloatRect{{560.f,775.f},{280.f,55.f}}.contains({x,y})) shopHovBack=true;
    }

    void shopMausKlick(float x, float y){
        if(sf::FloatRect{{20.f,48.f},{100.f,22.f}}.contains({x,y})){
            shopTab=ShopTab::KARTEN; shopHovIdx=-1; deckBuilderHovIdx=-1; return;
        }
        if(sf::FloatRect{{130.f,48.f},{100.f,22.f}}.contains({x,y})){
            shopTab=ShopTab::DECK_BUILDER; shopHovIdx=-1; deckBuilderHovIdx=-1; return;
        }
        if(shopTab==ShopTab::DECK_BUILDER){
            constexpr float DBW=100.f, DBH=140.f, DBGAP=24.f;
            int n2=(int)gekaufteKarten.size();
            float totalDBW=n2*(DBW+DBGAP)-DBGAP;
            float dbStartX=std::max(20.f,700.f-totalDBW/2.f);
            int slot2=0;
            for(auto& [idx2,anz2]:gekaufteKarten){
                if(anz2>0){
                    float cx3=dbStartX+slot2*(DBW+DBGAP);
                    if(sf::FloatRect{{cx3,110.f},{DBW,DBH+22.f}}.contains({x,y})){
                        int refund=std::max(5,(int)(getWert(idx2)*1.5f));
                        persistentMoney += refund;
                        gekaufteKarten[idx2]--;
                        if(gekaufteKarten[idx2] <= 0){
                            auto it = gekaufteKarten.find(idx2);
                            if(it != gekaufteKarten.end()) gekaufteKarten.erase(it);
                        }
                        sfx().play("karte_zurueck");
                        speichereSpielstand();
                        deckBuilderHovIdx=-1;
                        return;
                    }
                }
                slot2++;
            }
            return;
        }
        if(istUpgradeShop){
            for(int slot=0; slot<(int)shopAngebote.size(); ++slot){
                sf::Vector2f p = shopKartenPos(slot);
                if(sf::FloatRect{p,{SHOP_KW,SHOP_KH}}.contains({x,y})){
                    int ui = shopAngebote[slot];
                    auto& u = upgrades[ui];
                    if(!u.gekauft && persistentMoney >= u.preis){
                        persistentMoney -= u.preis;
                        u.gekauft = true;
                        sfx().play("kauf");
                        speichereSpielstand();
                        shopAngebote.erase(shopAngebote.begin()+slot);
                        std::vector<int> verf;
                        for(int i=0; i<(int)upgrades.size(); ++i){
                            if(!upgrades[i].gekauft){
                                bool schon = false;
                                for(int s : shopAngebote) if(s == i){ schon = true; break; }
                                if(!schon) verf.push_back(i);
                            }
                        }
                        if(!verf.empty()){
                            std::uniform_int_distribution<int> ri(0, (int)verf.size()-1);
                            shopAngebote.insert(shopAngebote.begin()+slot, verf[ri(shopRng)]);
                        }
                    }
                    return;
                }
            }
            return;
        }
        {
            constexpr float CKW=110.f, CKH=155.f, CGAP=60.f;
            float cStartX = 700.f - (3.f*CKW + 2.f*CGAP) / 2.f;
            for(int slot=0; slot<(int)kartenAngebote.size(); ++slot){
                if(sf::FloatRect{{cStartX + slot*(CKW+CGAP),175.f},{CKW,CKH+30.f}}.contains({x,y})){
                    auto& ka = kartenAngebote[slot];
                    if(!ka.gekauft && persistentMoney >= ka.preis){
                        persistentMoney -= ka.preis;
                        ka.gekauft = true;
                        sfx().play("kauf");
                        gekaufteKarten[ka.elemIdx]++;
                        speichereSpielstand();
                    }
                    return;
                }
            }
        }
        if(sf::FloatRect{{560.f,775.f},{280.f,55.f}}.contains({x,y})){
            aktivLvl=2; starteKartenSpiel(); zustand=SPIELEN;
        }
    }


    void render(){
        fenster.clear(sf::Color{8,8,18});
        fenster.setView(gameView);
        if(zustand==START)startScreen->draw(fenster);
        else if(zustand==LVLWAHL)lvlWahl->draw(fenster);
        else if(zustand==SETTINGS)settings->draw(fenster, 1400, 800);
        else if(zustand==SHOP){ drawShop(fenster); fenster.display(); return; }
        else if(zustand==SPIELEN){
            if(aktivLvl==1&&lvl1)lvl1->draw(fenster);
            else if((aktivLvl==2||aktivLvl==3)&&lvl2)lvl2->draw(fenster);
            else{
                sf::Text t{startScreen->fnt,"Level "+std::to_string(aktivLvl)+" - kommt bald!",40};
                t.setFillColor(sf::Color::White);t.setPosition({400.f,430.f});fenster.draw(t);
            }
            if(!(lvl2&&lvl2->zeigeEndscreen)){
                sf::Text hint{startScreen->fnt,"esc = zurueck",14};
                hint.setFillColor(sf::Color{80,80,80});hint.setPosition({8.f,882.f});fenster.draw(hint);
            }
        }
        fenster.display();
    }
};

int main(){
    Spiel s;
    s.run();
    return 0;
}
 