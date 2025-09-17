#include "JoueurUi.h"
#include <QWidget>
#include <string>
#include "Carte.h"
#include "CustomWidget.h"
#include "QT_7Wapp.h"
#include <vector>  
#include "PlateauUi.h"


JoueurUi::JoueurUi(QWidget* parent,int id) : QWidget(parent),id(id)
{
    ui.setupUi(this);
    ui.label_Joueur->setText(QString::fromStdString("Joueur " + std::to_string(id)));
  


}

JoueurUi::~JoueurUi()
{}

void JoueurUi::setMerveilles(Carte** merveillesList) {
    // affiche les 4 merveilles
    for (int i =0; i <4; i ++){
        Carte* m = merveillesList[i];
        listBoutonMerveilles.push_back(new buttonCarteVisu("", this, m, i, "..\\..\\QT_app_7wonders\\Images\\Cartes\\Merveilles\\" + m->getNom() + ".jpg"));
        ui.glayout_Merveilles->addWidget(listBoutonMerveilles[i], i / 2, i % 2);
        //listBoutonMerveilles[i]->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
    }

}
void  JoueurUi::miseAJourInfo() {
    Joueur* j = Controleur::getInstance().getJoueur(id);
    setPiece(j->getPieces());
    setPV(j->get_pdv());
}

void  JoueurUi::construireJetons() {
    Joueur* j = Controleur::getInstance().getJoueur(id);
    std::vector<JetonsProgres*> listJetons = j->getJetons();
    //vider layout
    viderLayout(ui.hlayout_Jetons);

    //construire les boutons cartes
    for (int i = 0; i < listJetons.size(); i++) {
        listBoutonJetons.push_back(new JetonsProgresButton( this, listJetons[i]));
        ui.hlayout_Jetons->addWidget(listBoutonJetons.back());
    }


}


void JoueurUi::construireCite() {
    Joueur* j = Controleur::getInstance().getJoueur(id);
    Carte** cite = j->getCite();
    int nbCartes = j->getNbCartes();

    // vider un layout
    viderLayout(ui.glayout_Cite);

    listBoutonCartes.clear();
    //construire les boutons cartes
    for (int i = 0; i < nbCartes; i++) {
        listBoutonCartes.push_back(new buttonCarteVisu("", this, cite[i], i, "..\\..\\QT_app_7wonders\\Images\\Cartes\\Age\\" + cite[i]->getNom() + ".jpg"));
        ui.glayout_Cite->addWidget(listBoutonCartes.back(), i / 10, i % 10);
    }

   
}