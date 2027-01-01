#include "NKWindow/NKMain.h"
#include "NKCanvas/App/NkCanvasGuiApp.h"
#include <chrono>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "Calculateur.h"
#include "Classe.h"
#include "Classement.h"
#include "Devoir.h"
#include "Interrogation.h"

#include <fstream>
#include "GestionFichier.h"

#include "NKEvent/NkMouseEvent.h"
#include "NKEvent/NkEventDispatcher.h"
using namespace nkentseu;
using namespace nkentseu::renderer;

static nkgui::NkColor Couleur(int r, int g, int b, int a = 255) {
    nkgui::NkColor c;
    c.r = static_cast<uint8>(r);
    c.g = static_cast<uint8>(g);
    c.b = static_cast<uint8>(b);
    c.a = static_cast<uint8>(a);
    return c;
}

static std::string Centiemes(long long c) {
    char tmp[24];
    std::snprintf(tmp, sizeof tmp, "%lld,%02lld", c / 100, c % 100);
    return tmp;
}

// Une ligne du tableau, préparée UNE fois (pas recalculée à chaque image).
struct LigneAffichee {
    std::string rang, nom, general;
    std::vector<std::string> matieres;
    std::optional<double> moyenne;
};

class EcranConseil : public NkCanvasGuiApp {
public:
    EcranConseil() : classe_("Tle D") {
        Config().title      = "Conseil de classe";
        Config().width      = 1100;
        Config().height     = 700;
        Config().clearColor = NkColor2D{20, 24, 31, 255};
        Config().imagesParSeconde = 0;
        if (!ChargerFichier()) {
            classe_ = Classe("Tle D");    // repartir d'une classe vide
            ChargerDemo();
        }
        CalculerClassement();
       
    }

protected:
    bool OnGuiInit() override {
        NkEvents().AddEventCallback<NkMouseButtonPressEvent>(
            [this](NkMouseButtonPressEvent *e) {
                const int mx = e->GetX(), my = e->GetY();
                if (my < 10 || my > 46) return;          // hors de la rangée d'onglets
                for (int i = 0; i < 5; ++i) {
                    const int x0 = 20 + i * 150;
                    if (mx >= x0 && mx <= x0 + 140) onglet_ = i;
                }
            });
        return true;
    }
    bool OnCloseRequested() override {
        GestionFichiers::sauvegarderClasse(classe_, CHEMIN);
        return true;                      // true = on ferme
    }

    void OnDraw(nkgui::NkGuiDrawList &dl) override {
        const auto debut = std::chrono::steady_clock::now();
        // Bande du haut + onglets
        dl.AddRectFilled(nkgui::NkRect{0.f, 0.f, 1100.f, 58.f}, Couleur(29, 35, 45), 0.f);
        static const char *noms[5] = {"Accueil", "Ma classe", "Saisie", "Conseil", "Statistique"};
        for (int i = 0; i < 5; ++i) {
            const nkgui::NkRect r{20.f + i * 150.f, 10.f, 140.f, 36.f};
            if (nkgui::Button(Gui(), noms[i], r)) onglet_ = i;
            if (i == onglet_)
                dl.AddRectFilled(nkgui::NkRect{r.x, 50.f, r.w, 4.f}, Couleur(79, 163, 255), 0.f);
        }

        switch (onglet_) {
            case 0: DessinerAccueil(dl); break;
            case 1: DessinerClasse(dl); break;
            case 2: DessinerSaisie(dl); break;
            case 3: DessinerConseil(dl); break;
            default: DessinerStatistique(dl); break;
        }
        const double ms = std::chrono::duration<double, std::milli>(
                              std::chrono::steady_clock::now() - debut).count();
        if (++nbImages_ > 60 && nbMesurees_ < 1000) {
            somme_ms_ += ms;
            if (ms > pire_ms_) pire_ms_ = ms;
            ++nbMesurees_;
        }
        if (nbMesurees_ == 1000 && !mesureEcrite_) {
            mesureEcrite_ = true;
            if (FILE *f = std::fopen("mesure_temps_image.txt", "w")) {
                std::fprintf(f, "images mesurees : %ld\nmoyenne : %.4f ms\npire cas : %.4f ms\n",
                             nbMesurees_, somme_ms_ / nbMesurees_, pire_ms_);
                std::fclose(f);
            }
        }
    }

private:
   
   double somme_ms_ = 0.0, pire_ms_ = 0.0;
          long nbImages_ = 0, nbMesurees_ = 0;
          bool mesureEcrite_ = false;
          
    void DessinerAccueil(nkgui::NkGuiDrawList &dl) {
        const nkgui::NkColor blanc = Couleur(232, 236, 242);
        const nkgui::NkColor gris  = Couleur(154, 166, 184);
        TextCentered(dl, FontTitle(), 550.f, 160.f, "Bienvenue", blanc);
        TextCentered(dl, FontBody(), 550.f, 230.f,
                     ("Professeur principal : " + professeur_).c_str(), blanc);
        TextCentered(dl, FontBody(), 550.f, 262.f,
                     ("Classe : " + classe_.nom()).c_str(), blanc);
        TextCentered(dl, FontSmall(), 550.f, 310.f,
                     (std::to_string(classe_.eleves().size()) + " eleves, " +
                      std::to_string(classe_.matieres().size()) + " matieres").c_str(), gris);
        TextCentered(dl, FontSmall(), 550.f, 340.f,
                     "Utilise les onglets en haut pour changer d'ecran.", gris);
    }

    void DessinerClasse(nkgui::NkGuiDrawList &dl) {
        const nkgui::NkColor blanc = Couleur(232, 236, 242);
        const nkgui::NkColor gris  = Couleur(154, 166, 184);
        float y = 80.f;
        Text(dl, FontTitle(), 20.f, y, "Ma classe", blanc);
        y += LineH(FontTitle(), 28.f) + 10.f;
        Text(dl, FontSmall(), 20.f, y, "Matieres et coefficients", gris);
        y += LineH(FontSmall(), 14.f) + 6.f;
        for (const auto &m : classe_.matieres()) {
            Text(dl, FontBody(), 40.f, y,
                 (m.matiere().nom() + "   coef " + std::to_string(m.coefficient())).c_str(), blanc);
            y += LineH(FontBody(), 18.f) + 4.f;
        }
        y += 12.f;
        Text(dl, FontSmall(), 20.f, y, "Eleves", gris);
        y += LineH(FontSmall(), 14.f) + 6.f;
        for (const auto &e : classe_.eleves()) {
            Text(dl, FontBody(), 40.f, y,
                 (std::to_string(e->num()) + ". " + e->nom() + " " + e->prenom()).c_str(), blanc);
            y += LineH(FontBody(), 18.f) + 4.f;
        }
    }

    void DessinerSaisie(nkgui::NkGuiDrawList &dl) {
        const nkgui::NkColor blanc = Couleur(232, 236, 242);
        const nkgui::NkColor gris  = Couleur(154, 166, 184);
        Text(dl, FontTitle(), 20.f, 80.f, "Saisie des notes", blanc);
        Text(dl, FontBody(), 20.f, 130.f,
             "A venir : formulaire (eleve, matiere, sequence, note, manquante) et tableau.", gris);
    }

    void DessinerConseil(nkgui::NkGuiDrawList &dl) {
        const nkgui::NkColor blanc = Couleur(232, 236, 242);
        const nkgui::NkColor gris  = Couleur(154, 166, 184);
        float y = 76.f;
        Text(dl, FontTitle(), 20.f, y,
             ("Conseil de classe : " + classe_.nom() + "  (trimestre 1)").c_str(), blanc);
        y += LineH(FontTitle(), 28.f) + 14.f;

        Text(dl, FontSmall(), 20.f, y, "Rang", gris);
        Text(dl, FontSmall(), 80.f, y, "Eleve", gris);
        float col = 360.f;
        for (const auto &m : classe_.matieres()) {
            TextRight(dl, FontSmall(), col, y, m.matiere().nom().c_str(), gris);
            col += 110.f;
        }
        const float colMoyenne = col;
        TextRight(dl, FontSmall(), colMoyenne, y, "Moyenne", gris);
        y += LineH(FontSmall(), 14.f) + 8.f;

        for (const auto &a : affichage_) {
            Text(dl, FontBody(), 20.f, y, a.rang.c_str(), blanc);
            Text(dl, FontBody(), 80.f, y, a.nom.c_str(), blanc);
            float c = 360.f;
            for (const auto &s : a.matieres) {
                TextRight(dl, FontBody(), c, y, s.c_str(), gris);
                c += 110.f;
            }
            TextRight(dl, FontBody(), colMoyenne, y, a.general.c_str(), blanc);

            const float largeurMax = 260.f;
            dl.AddRectFilled(nkgui::NkRect{colMoyenne + 30.f, y + 2.f, largeurMax, 14.f},
                             Couleur(38, 46, 59), 4.f);
            if (a.moyenne) {
                const float part = static_cast<float>(*a.moyenne / 20.0);
                dl.AddRectFilled(nkgui::NkRect{colMoyenne + 30.f, y + 2.f, largeurMax * part, 14.f},
                                 Couleur(79, 163, 255), 4.f);
            }
            y += LineH(FontBody(), 18.f) + 8.f;
        }
    }

    void DessinerStatistique(nkgui::NkGuiDrawList &dl) {
        const nkgui::NkColor blanc = Couleur(232, 236, 242);
        const nkgui::NkColor gris  = Couleur(154, 166, 184);
        Text(dl, FontTitle(), 20.f, 80.f, "Repartition des moyennes", blanc);

        static const char *tranches[7] = {"<8", "8-10", "10-12", "12-14", "14-16", "16-18", "18-20"};
        int maxi = 1;
        for (int i = 0; i < 7; ++i) maxi = std::max(maxi, tranches_[i]);

        const float baseY = 560.f, hauteurMax = 320.f, largeur = 80.f, ecart = 30.f;
        for (int i = 0; i < 7; ++i) {
            const float x = 60.f + i * (largeur + ecart);
            const float h = hauteurMax * static_cast<float>(tranches_[i]) / static_cast<float>(maxi);
            if (tranches_[i] > 0)
                dl.AddRectFilled(nkgui::NkRect{x, baseY - h, largeur, h}, Couleur(79, 163, 255), 4.f);
            TextCentered(dl, FontBody(), x + largeur / 2.f, baseY - h - 26.f,
                         std::to_string(tranches_[i]).c_str(), blanc);
            TextCentered(dl, FontSmall(), x + largeur / 2.f, baseY + 8.f, tranches[i], gris);
        }
        dl.AddRectFilled(nkgui::NkRect{40.f, baseY, 940.f, 2.f}, Couleur(60, 72, 90), 0.f);
    }

    // ---------- Calculs (appelés UNE fois) ----------
    void CalculerClassement() {
        std::vector<donneeclassement> donnees;
        for (const auto &e : classe_.eleves()) {
            donneeclassement d{e.get(), std::nullopt};
            const auto m = Calculateur::moyenneGeneraleTrimestre(*e, classe_, 1);
            if (m) d.moyenne = m->arrondiCentieme() / 100.0;
            donnees.push_back(d);
        }
        const auto lignes = Classement::calculer(donnees);

        affichage_.clear();
        for (int i = 0; i < 7; ++i) tranches_[i] = 0;
        for (const auto &l : lignes) {
            LigneAffichee a;
            a.rang    = l.rang ? std::to_string(*l.rang) : "--";
            a.nom     = l.eleve->nom() + " " + l.eleve->prenom();
            a.moyenne = l.moyenne;
            a.general = l.moyenne ? Centiemes(std::llround(*l.moyenne * 100.0)) : "--";
            for (const auto &m : classe_.matieres()) {
                const auto f = Calculateur::moyenneMatiereTrimestre(*l.eleve, m, 1);
                a.matieres.push_back(f ? Centiemes(f->arrondiCentieme()) : "--");
            }
            if (l.moyenne) {
                const double v = *l.moyenne;
                const int t = v < 8.0 ? 0 : std::min(6, static_cast<int>((v - 8.0) / 2.0) + 1);
                ++tranches_[t];
            }
            affichage_.push_back(a);
        }
    }

    // ---------- Données d'exemple (inventées) ----------
    void ChargerDemo() {
        classe_.ajoutermatiere(MatiereClasse(Matiere("Maths"), 3));
        classe_.ajoutermatiere(MatiereClasse(Matiere("Francais"), 3));
        AjouterEleve(1, "ABENA", "Paul",  Sexe::Masculin, 1425, 1300, 1200, 1100);
        AjouterEleve(2, "BILOA", "Marie", Sexe::Feminin,  1600, 1500, 1350, 1450);
        AjouterEleve(3, "FOTSO", "Karl",  Sexe::Masculin, 1100, 1250, 1000,   -1);
    }

    // Une valeur négative = note non enregistrée (aucun objet Note créé).
    void AjouterEleve(int num, const char *nom, const char *prenom, Sexe sexe,
                      int maths1, int maths2, int fr1, int fr2) {
        auto e = std::make_unique<Eleve>(num, nom, prenom, sexe,
                                         "01/01/2007", "Yaounde", "Tle D");
        if (maths1 >= 0) e->ajouterNote(std::make_unique<Devoir>(num, "Maths", 1, maths1));
        if (maths2 >= 0) e->ajouterNote(std::make_unique<Devoir>(num, "Maths", 2, maths2));
        if (fr1 >= 0)    e->ajouterNote(std::make_unique<Interrogation>(num, "Francais", 1, fr1));
        if (fr2 >= 0)    e->ajouterNote(std::make_unique<Interrogation>(num, "Francais", 2, fr2));
        classe_.ajoutereleve(std::move(e));
    }
    
    static constexpr const char *CHEMIN = "classe.txt";

    // false au premier lancement (pas de fichier) ou si le fichier est illisible
    bool ChargerFichier() {
        std::ifstream f(CHEMIN);
        if (!f.good()) return false;
        f.close();
        return GestionFichiers::chargerClasse(classe_, CHEMIN);
    }

    Classe classe_;
    std::string professeur_ = "M. Foka Steve";
    std::vector<LigneAffichee> affichage_;
    int tranches_[7] = {0, 0, 0, 0, 0, 0, 0};
    int onglet_ = 3;
};

int nkmain(const NkEntryState &state) {
    return NkCanvasApp::Run<EcranConseil>(state);
}