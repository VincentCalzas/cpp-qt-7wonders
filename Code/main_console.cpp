#include "Controleur.h"
#include "Carte.h"
#include "Plateau.h"
#pragma once
#include <iostream>
#include <ostream>
//////
int main() {

	Controleur::getInstance().init_game();
	
	return 0;
}

////partie Qt
//
/*#include <iostream>
#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QString>
#include <QPixmap>
#include <QSplitter>
#include <QGridLayout>
#include <QScrollArea>
#include <queue>
#include <string>
#include "Carte.h"
#include "Controleur.h"
#include "Plateau.h"*/

//
//QWidget* createCardWidget(Carte* carte, int width, int height) {
//    QWidget* cardWidget = new QWidget();
//    QVBoxLayout* layout = new QVBoxLayout(cardWidget);
//
//    QLabel* imageLabel = new QLabel();
//    QString imagePath = QString::fromStdString(
//            "/Users/mathis/CLionProjects/Qt_7wonders/QT_app_7wonders/Images/Cartes/Age1/" + carte->getNom() + ".jpg");
//    if (!carte->isVisible()) {
//        imagePath = QString::fromStdString(
//                "/Users/mathis/CLionProjects/Qt_7wonders/QT_app_7wonders/Images/Cartes/Age1/DosAge1.jpg");
//    }
//    QPixmap pixmap(imagePath);
//
//    if (pixmap.isNull()) {
//        std::cerr << "Failed to load image: " << imagePath.toStdString() << std::endl;
//        imageLabel->setText("Image not found");
//    } else {
//        imageLabel->setPixmap(pixmap.scaled(width, height, Qt::KeepAspectRatio));
//    }
//
//    QPushButton* nameButton = new QPushButton(QString::fromStdString(carte->getNom()));
//
//    layout->addWidget(imageLabel);
//    layout->addWidget(nameButton);
//
//    return cardWidget;
//}
//
//QWidget* createPyramide_age1() {
//    QWidget* pyramideWidget = new QWidget();
//    QGridLayout* gridLayout = new QGridLayout(pyramideWidget);
//    gridLayout->setSpacing(20); 
//    gridLayout->setContentsMargins(10, 10, 10, 10); 
//
//    Carte** liste_carte = Controleur::getInstance().getListBatimentAge1();
//    if (!liste_carte) {
//        std::cerr << "erreur" << std::endl;
//        return pyramideWidget;
//    }
//
//    Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_ageI();
//
//    std::queue<Arbre*> file;
//
//    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine11());
//    file.push(Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().get_racine12());
//
//    int niveau = 1;
//    int carte = 1;
//    int compteur = 1;
//    int collone = 6;
//
//
//    while (!file.empty() && carte < 21) {
//        Arbre* noeud = file.front();
//        file.pop();
//        QWidget* cardWidget = createCardWidget(noeud->getCarte(), 220, 350);
//
//        gridLayout->addWidget(cardWidget, niveau, collone);
//
//        if (compteur == 1) {
//            file.push(noeud->getfils_gauche());
//            file.push(noeud->getfils_droit());
//
//        }
//       else {
//            file.push(noeud->getfils_droit());
//        }
//
//        carte++;
//
//       if (carte == 3 || carte == 6 || carte == 10 || carte == 15) {
//            niveau++;
//            compteur = 1;
//            if (niveau==2){
//                collone = 5;
//            }
//           if (niveau==3){
//               collone = 4;
//           }
//           if (niveau==4){
//               collone = 3;
//           }
//           if (niveau==5){
//               collone = 2;
//           }
//
//       }
//       else {
//           collone= collone+2;
//           compteur++;
//       }
//    }
//
//    pyramideWidget->setLayout(gridLayout);
//    return pyramideWidget;
//}




//int main(int argc, char *argv[]) {
//    Controleur::getInstance().initCarte(); //marche que si initCarte et initMerveille sont modifie en public 
//    Controleur::getInstance().initMerveille();
//    Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_age();
//    Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().afficher_age();
//
//    QApplication app(argc, argv);
//    QWidget fenetre;
//    fenetre.setWindowTitle("Cité d'un joueur");
//    QVBoxLayout *mainLayout = new QVBoxLayout(&fenetre);
//
//    QWidget *pyramide = createPyramide_age1();
//    mainLayout->addWidget(pyramide);
//
//    fenetre.setLayout(mainLayout);
//    fenetre.setFixedSize(1200, 600); 
//    fenetre.show();
//
//    return app.exec();
//}

