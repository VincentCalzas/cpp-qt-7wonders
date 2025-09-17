#pragma once
#include <QWidget>
#include <string>
#include "Controleur.h"
#include "joueur.h"
#include <QPushButton>
#include <QGridLayout>
#include <vector>
#include <QHBoxLayout>
#include "Plateau.h"
#include <QLabel>
#include <QString>
#include <QPixmap>
#include <Qdialog>


extern class QT_7Wapp;
extern class PlateauConflit;
extern class PlateauScientifique;



class JetonsProgresButton : public QPushButton {

    Q_OBJECT

public:
    JetonsProgresButton(QWidget* parent = nullptr, JetonsProgres* jeton=nullptr) : QPushButton(parent), jeton(jeton) {
        // desactiver le bouton, a activer quand un choix est a faire
        //QPushButton::setEnabled(false);

        std::string path = "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\" + jeton->getNom() + ".png";
        int r = 3;
        QSize size = QSize(20 * r, 20 * r);
        QIcon icon = QIcon(QString::fromStdString(path));
        this->setIcon(icon);
        this->setIconSize(size);
        this->setFixedSize(size);
        this->setStyleSheet("background-color: rgba(255, 255, 55, 0);");

    };

    void setActive(bool enable) {
        QPushButton::setEnabled(enable);
    }

    JetonsProgres* getJeton() { return jeton; }


private:
    JetonsProgres* jeton;
};


class PlateauScientifiqueUi : public QWidget {
    Q_OBJECT

public:
    PlateauScientifiqueUi(QWidget* parent = nullptr) : QWidget(parent) {
        listJetonsProgres = Controleur::getInstance().getListJetonsProgres();
        plateau = &Controleur::getInstance().getEspaceDeJeu()->getPlateauScientifiquet();
        layout = new QGridLayout();
        nbJetons = plateau->getNbJetons();

        for (int i = 0; i < 5; i++) {
            // mise en place des jetons
            listJetonsBoutons.push_back(new JetonsProgresButton(this, listJetonsProgres[i]));
            layout->addWidget(listJetonsBoutons[i],0,i);
                
        }
        this->setLayout(layout);
    }
    ~PlateauScientifiqueUi() {
        delete layout;
    };

    void actualiserPlateau();

    void choisirJetonProgres_QT();


    void removeJeton(JetonsProgres* j ) {
        for (int i = 0; i < listJetonsBoutons.size(); i++) {
            if (listJetonsBoutons[i]->getJeton() == j) {
                layout->removeWidget(listJetonsBoutons[i]);
                break;
            }
        }
    }
private:
    PlateauScientifique* plateau = nullptr;
    std::vector< JetonsProgresButton*> listJetonsBoutons;
    JetonsProgres** listJetonsProgres;
    QGridLayout* layout;
    size_t nbJetons;
};


QPushButton* createIMG(QWidget* parent, std::string pathpre, std::string nom, int height, int w,bool trans = true); 

class ChoixJetonDialog : public QDialog {
Q_OBJECT

public:
    ChoixJetonDialog(JetonsProgres** jetonsDispo, int taille, QWidget* parent = nullptr);

signals:
    void jetonChoisi(JetonsProgres* jeton);
};




class PlateauConflitUi : public QWidget
{
    Q_OBJECT

public:
    PlateauConflitUi(QWidget* parent = nullptr) : QWidget(parent) {
        plateau = &Controleur::getInstance().getEspaceDeJeu()->getPlateauConflit();
        layout = new QGridLayout(this);
        layout->setSpacing(0);
        layout->setHorizontalSpacing(0);


        /*img2PvJ1 = new QPushButton(this);
        std::string path2 = "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\plateauconflitpv.png";
        QSize size2 = QSize(5 * r, 2 * r);
        QIcon icon2 = QIcon(QString::fromStdString(path2));
        img2PvJ1->setIcon(icon2);
        img2PvJ1->setIconSize(this->size() * 5);*/
        //img2PvJ1->setFixedSize(size);
        //img2PvJ1->setStyleSheet("background-color: rgba(255, 255, 55, 0);");

        for (int c = 0; c < 19; c++) {
            listCases.push_back(createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\", "case.jpg", 2 * r, 2 * r));
            layout->addWidget(listCases.back(), 0, c);

        }

        int i = 0;
        for (auto p : pos) {
            listPV.push_back(createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\",std::to_string(nbPV[i]) + "PV.jpg", 2 * r, 2 * r));
            layout->addWidget(listPV.back(), 0, p);
            i++;
        }

        //layout->addWidget(img2PvJ1, 0, 0, 0, 20);


        pion = createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\","pionConflit.png", 5 * r, 2 * r);
        layout->addWidget(pion,0, currentPosition);

        imgVictoire = createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\","Laurier.jpg", 2 * r, 2 * r);
        layout->addWidget(imgVictoire, 0, 0);

        imgVictoire2 = createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\", "Laurier.jpg", 2 * r, 2 * r);
        layout->addWidget(imgVictoire2, 0, 18);

        Combat2J1 = createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\", "JetonMilitaire2.jpg", 2 * r, 5 * r);
        layout->addWidget(Combat2J1, 0, 12);

        Combat5J1 = createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\", "JetonMilitaire5.jpg", 2 * r, 5 * r);
        layout->addWidget(Combat5J1, 0, 16);

        Combat2J2 = createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\", "JetonMilitaire2.jpg", 2 * r, 5 * r);
        layout->addWidget(Combat2J2, 0, 6);

        Combat5J2 = createIMG(this, "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\", "JetonMilitaire5.jpg", 2 * r, 5 * r);
        layout->addWidget(Combat5J2, 0, 2);

        /*img2PvJ1 = createIMG(this,"..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\","plateauconflitpv.png", this->geometry().width(), this->geometry().width());
        layout->addWidget(img2PvJ1, 0, 0,1,20);*/

        


        //this->setStyleSheet("QFram {border-image: url(:../../QT_app_7wonders/ Images / Plateau, Jetons militaires et scientifiques / plateauconflitpv.png)  0 0 0 0 stretch stretch;}");
        this->setLayout(layout);


    };
    ~PlateauConflitUi() {   
        delete layout;
        delete pion;
        delete imgVictoire;
        delete imgVictoire2;
        delete Combat2J1;
        delete Combat5J1;
        delete Combat2J2;
        delete Combat5J2;
        delete img2PvJ1;
    };

    void actualiserPlateau();
   

private:
    PlateauConflit* plateau;
    int currentPosition = 9;
    int r = 10;

    int memoirePositionJ1[3] = { 0, 0,0 };
    int memoirePositionJ2[3] = { 0, 0,0 };


    QGridLayout* layout;
    QPushButton* pion;
    QPushButton* imgVictoire;
    QPushButton* imgVictoire2;
    QPushButton* Combat2J1;
    QPushButton* Combat5J1;
    QPushButton* Combat2J2;
    QPushButton* Combat5J2;
    QPushButton* img2PvJ1;
    std::vector< QPushButton*> listCases;
    std::vector< QPushButton*> listPV;
    std::vector< int> pos = { 2,6,8,10,12,16 };
    std::vector< int> nbPV = { 10,5,2,2,5,10 };




    
};


