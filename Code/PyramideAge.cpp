#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include "Carte.h"
#include "Controleur.h"
#include "Plateau.h"
#include "Qt_Cartes.h"
#include "QT_7Wapp.h"

QWidget* createCardWidget(Carte* carte, int width, int height, QT_7Wapp* parent=nullptr) {
    // parent est une pyramide QWidget
    return new CardWidget(carte, width, height, parent);
}

QWidget* createPyramide_age1(QT_7Wapp* parent = nullptr) {
    QWidget* pyramideWidget = new QWidget();
    QGridLayout* gridLayout = new QGridLayout(pyramideWidget);
    gridLayout->setSpacing(20);
    gridLayout->setContentsMargins(10, 10, 10, 10);
    int r = 10;
    Carte** liste_carte = Controleur::getInstance().getListBatimentAge1();
    if (!liste_carte) {
        std::cerr << "erreur" << std::endl;
        return pyramideWidget;
    }

    //Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_ageI();

    std::queue<Arbre*> file;

    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine11());
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine12());

    int niveau = 1;
    int carte = 1;
    int compteur = 1;
    int collone = 6;


    while (!file.empty() && carte < 21) {
        Arbre* noeud = file.front();
        file.pop();
        Carte* carteNoeud = noeud->getCarte();

        if (noeud->getCarte() != nullptr) {
            QWidget* cardWidget = createCardWidget(noeud->getCarte(), 220/r, 350/r, parent);
            gridLayout->addWidget(cardWidget, niveau, collone);
        }

        if (compteur == 1) {
            file.push(noeud->getfils_gauche());
            file.push(noeud->getfils_droit());

        }
        else {
            file.push(noeud->getfils_droit());
        }

        carte++;

        if (carte == 3 || carte == 6 || carte == 10 || carte == 15) {
            niveau++;
            compteur = 1;
            if (niveau == 2) {
                collone = 5;
            }
            if (niveau == 3) {
                collone = 4;
            }
            if (niveau == 4) {
                collone = 3;
            }
            if (niveau == 5) {
                collone = 2;
            }

        }
        else {
            collone = collone + 2;
            compteur++;
        }
    }

    pyramideWidget->setLayout(gridLayout);
    return pyramideWidget;
}


QWidget* createPyramide_age2(QT_7Wapp* parent = nullptr) {
    QWidget* pyramideWidget = new QWidget();
    QGridLayout* gridLayout = new QGridLayout(pyramideWidget);
    gridLayout->setSpacing(20);
    gridLayout->setContentsMargins(10, 10, 10, 10);
    int r = 10;


    Carte** liste_carte = Controleur::getInstance().getListBatimentAge2();
    if (!liste_carte) {
        std::cerr << "Erreur : liste_carte est null" << std::endl;
        return pyramideWidget;
    }

    //Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_ageII();

    std::queue<Arbre*> file;
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine21());
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine22());
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine23());
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine24());
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine25());
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine26());

    int niveau = 1;
    int carte = 1;
    int compteur = 1;
    int colonne = 1;

    while (!file.empty() && carte < 21) {
        Arbre* noeud = file.front();
        file.pop();

        Carte* carteNoeud = noeud->getCarte();

        if (noeud->getCarte() != nullptr) {
            QWidget* cardWidget = createCardWidget(noeud->getCarte(), 220/r, 350/r, parent);
            gridLayout->addWidget(cardWidget, niveau, colonne);
        }

        /*QWidget* cardWidget = createCardWidget(noeud->getCarte(), 220, 350, parent);
        gridLayout->addWidget(cardWidget, niveau, colonne);*/

        if (compteur == 1) {

        }
        else {

            file.push(noeud->getfils_gauche());

        }

        carte++;

        if (carte == 7 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
            colonne =  niveau;
        }
        else
        {
            colonne += 2;
            compteur++;
        }

    }

    pyramideWidget->setLayout(gridLayout);
    return pyramideWidget;
}


QWidget* createPyramide_age3(QT_7Wapp* parent = nullptr) {
    QWidget* pyramideWidget = new QWidget();
    QGridLayout* gridLayout = new QGridLayout(pyramideWidget);
    gridLayout->setSpacing(20);
    gridLayout->setContentsMargins(10, 10, 10, 10);
    int r = 10;


    Carte** liste_carte = Controleur::getInstance().getListBatimentAge3(); // récupère la liste de l'âge 3

    if (!liste_carte) {
        std::cerr << "Erreur : liste_carte est null" << std::endl;
        return pyramideWidget;
    }

    //Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_ageIII();

    std::queue<Arbre*> file;

    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine31());
    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine32());

    int niveau = 1;
    int compteur = 1;
    int carte = 1;
    int colonne = 3;
    while (!file.empty() && carte < 21) {

        Arbre* noeud = file.front();

        file.pop();

        if (noeud->getCarte() != nullptr) {
            QWidget* cardWidget = createCardWidget(noeud->getCarte(), 220/r, 350/r, parent);
            gridLayout->addWidget(cardWidget, niveau, colonne);
        }

        //QWidget* cardWidget = createCardWidget(noeud->getCarte(), 220, 350, parent);
        //gridLayout->addWidget(cardWidget, niveau, colonne);

        if (niveau <= 2) {
            if (compteur == 1) {
                file.push(noeud->getfils_gauche());
                file.push(noeud->getfils_droit());
            } else {
                file.push(noeud->getfils_droit());
            }
        } else if (niveau == 3) {
            if (compteur == 1) {
                file.push(noeud->getfils_droit());
            }
            else if (compteur == 3) {
                file.push(noeud->getfils_droit());

            }
            else if (compteur ==2 ){

            }
            else{

            }
        } else if (niveau == 4) {
            file.push(noeud->getfils_gauche());
            file.push(noeud->getfils_droit());
            colonne += 2;

        }
        else if (niveau == 5) {
            if (compteur != 1) {
                file.push(noeud->getfils_gauche());
            } else {
            }
        } else if (niveau == 6 ){
            if (compteur != 1) {
                file.push(noeud->getfils_gauche());
            } else{
            }
        } else {
        }


        carte++;
        colonne += 2;


        if (carte == 3 || carte == 6 || carte == 10 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
            colonne = 4 - niveau;
            if (carte == 10) {
                colonne = 2;
            }
            if (carte ==12 ) {
                colonne =  1;
            }
            if (carte ==16 ) {
                colonne =  2;
            }
            if (carte ==19 ) {
                colonne =  3;
            }
        } else {
            compteur++;
        }



    }

    pyramideWidget->setLayout(gridLayout);
    return pyramideWidget;
}
