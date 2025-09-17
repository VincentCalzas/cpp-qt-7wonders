#pragma once
#include <QWidget>
#include "ui_Joueur.h"
#include <string>

extern class Carte;
extern class buttonCarteVisu;
extern class JetonsProgresButton;


class JoueurUi : public QWidget
{
    Q_OBJECT

public:
    JoueurUi(QWidget* parent = nullptr, int id_Joueur=0);
    ~JoueurUi();

    void setName(std::string text) { ui.label_nom->setText(QString::fromStdString(text)); }
    void setMerveilles(Carte** merveillesList); 

    void setPiece(int nb) { ui.label_Piece->setText(QString::fromStdString(std::to_string(nb))); }
    void setPV(int nb) { ui.label_PV->setText(QString::fromStdString(std::to_string(nb))); }

    void construireCite(); // A UTILISER POUR AJOUTER UNE CARTE A LA CITE
    void miseAJourInfo();
    void construireJetons();


private:
    int id;
    Ui::Form ui;
    std::vector<buttonCarteVisu*> listBoutonMerveilles;
    std::vector<buttonCarteVisu*> listBoutonCartes;
    std::vector <JetonsProgresButton*>listBoutonJetons;
};

