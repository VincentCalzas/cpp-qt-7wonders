#include "PlateauUi.h"
#include "Controleur.h"
#include "Plateau.h"
#include "QT_7Wapp.h"

//QPush* createIMG(QWidget* parent, std::string pathpre, std::string nom, int height, int w) {
//    QLabel* labelIMG = new QLabel(parent);
//    std::string pathIMG = pathpre + nom;
//    QString imagePathIMG = QString::fromStdString(pathIMG);
//    QPixmap pixmapIMG(imagePathIMG);
//    labelIMG->setPixmap(pixmapIMG.scaled(height, w, Qt::KeepAspectRatio));
//    return labelIMG;
//}

void PlateauScientifiqueUi::actualiserPlateau() {
    if (nbJetons != plateau->getNbJetons()) {
        JetonsProgres** listjetons = plateau->getListJetonsProgres();
        nbJetons = plateau->getNbJetons();

        viderLayout(layout);
        listJetonsBoutons.clear();

        for (int i = 0; i < nbJetons; i++) {
            // mise en place des jetons
            listJetonsBoutons.push_back(new JetonsProgresButton(this, listJetonsProgres[i]));
            layout->addWidget(listJetonsBoutons[i], 0, i);

        }
    }
}

QPushButton* createIMG(QWidget* parent, std::string pathpre, std::string nom, int height, int w,bool trans) {
    QPushButton* labelIMG = new QPushButton(parent);

    std::string path = pathpre + nom;
    QSize size = QSize(height, w);
    QIcon icon2 = QIcon(QString::fromStdString(path));
    labelIMG->setIcon(icon2);
    labelIMG->setIconSize(size);
    //img2PvJ1->setFixedSize(size);
    if (trans) labelIMG->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
    labelIMG->setStyleSheet("background-color: rgba(255, 255, 255, 0);");

    return labelIMG;
}


ChoixJetonDialog::ChoixJetonDialog(JetonsProgres** jetonsDispo, int taille, QWidget* parent)
        : QDialog(parent) {
    setWindowTitle("Choisissez un jeton");
    QVBoxLayout* layout = new QVBoxLayout(this);

    for (int i = 0; i < taille; ++i) {
        QPushButton* button = new QPushButton(QString::fromStdString(jetonsDispo[i]->getNom()), this);
        connect(button, &QPushButton::clicked, this, [this, jetonsDispo, i]() {
            emit jetonChoisi(jetonsDispo[i]);
            accept();
        });
        layout->addWidget(button);
    }
}


void PlateauScientifiqueUi::choisirJetonProgres_QT() {
    JetonsProgres** jetonsDispo = Controleur::getInstance().getListJetonsProgres();
    int taille = Controleur::getInstance().get_nb_jetons();
    if (taille < 1) {
        QMessageBox::information(this, "Information", "Il n'y a plus de jetons disponibles.");
        return;
    }

    ChoixJetonDialog* dialog = new ChoixJetonDialog(jetonsDispo, taille, this);
    connect(dialog, &ChoixJetonDialog::jetonChoisi, this, [this](JetonsProgres* jeton) {
        Controleur::getInstance().removeJetonsProgres(jeton);
        Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->activeJetonProgres(jeton);
    });
    dialog->exec();
    delete dialog;
}


void PlateauConflitUi::actualiserPlateau() {
    int position = plateau->getPosition();
    // positionner le pion conflit

    if ((position + 9) != currentPosition) { // si la position niveau controleur est différente de la position de l'interface

        // update des cartes de perte de pieces

        if ((position <= -3) && (memoirePositionJ1[1] == 0)) {
            // enlever la carte montrant que le Joueur J1 perds 2 piece
            memoirePositionJ1[1] = 1;

        }
        else if ((position <= -6) && (memoirePositionJ1[2] == 0)) {
            memoirePositionJ1[2] = 1;

        }
        else if ((position >= 3) && (memoirePositionJ2[1] == 0)) {
            memoirePositionJ2[1] = 1;

        }
        else if ((position >= 6) && (memoirePositionJ2[2] == 0)) {
            memoirePositionJ2[2] = 1;

        }

        // update de la position du pion
        currentPosition = position + 9;

        // enlever tout le layout et repositionner uniquement les éléments adéquats
        viderLayout(layout);

        for (int c = 0; c < 19; c++) {
            layout->addWidget(listCases[c], 0, c);

        }

        int i = 0;
        for (auto p : pos) {
            layout->addWidget(listPV[i], 0, p);
            i++;
        }

        //layout->addWidget(img2PvJ1, 0, 0, 0, 20);
        layout->addWidget(imgVictoire, 0, 0);
        layout->addWidget(imgVictoire2, 0, 18);


        if (memoirePositionJ2[1] == 0) {
            layout->addWidget(Combat2J1, 0, 12);

        }
        if (memoirePositionJ2[2] == 0) {
            layout->addWidget(Combat5J1, 0, 16);

        }
        if (memoirePositionJ1[1] == 0) {
            layout->addWidget(Combat2J2, 0, 6);

        }
        if (memoirePositionJ1[2] == 0) {
            layout->addWidget(Combat5J2, 0, 2);

        }
        layout->addWidget(pion, 0, currentPosition);



    }
}
