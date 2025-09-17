#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QMainWindow>
#include <QObject>

extern class Carte;
extern class QT_7Wapp;
extern class buttonCarte;
extern enum class Couleur;
extern class JetonsProgres;

//
////std::vector<JetonsProgres*> defausseJetonsProgres;
////vector<Carte*> list_carteDefausse;
//// carte gris adversaire carte marron adversaire pour avoir std carte
//// faire les fonctions
////for (size_t i = 0; i < joueur.getNbCartes(); i++) {
////    if (joueur.getCite()[i]->getCouleur() == couleur) {
////        std::cout << i << ". " << joueur.getCite()[i]->getNom() << "\n";
////        res_poss.push_back(i);
////        nb_carte++;
////    }
////}
//
////fenetre: template type de vector
//// path image
//// le type d'object renvoyer par la fonction de choix
//


////=================================== Merveilles




//--------------------------- CARTE

class buttonSelection : public QPushButton {
    Q_OBJECT

public:
    buttonSelection(const QString& text = "", QWidget* parent = nullptr, Carte* c = nullptr, std::string path="", int h = 20, int w = 13);
    ~buttonSelection() = default;

    void setObjet(Carte* c) { objet = c; }
    Carte* getObjet() { return objet; }


signals:
    void triggered(bool c, Carte* t);

public slots:
    void triggeredHandler(bool checked) {
        emit triggered(checked, objet);
    }


private:
    Carte* objet;
    std::string path;
    int h;
    int w;


};




class buttonJetonSelection : public QPushButton {
    Q_OBJECT

public:
    buttonJetonSelection(const QString& text = "", QWidget* parent = nullptr, JetonsProgres* c = nullptr, std::string path = "", int h = 20, int w = 13);
    ~buttonJetonSelection() = default;

    void setObjet(JetonsProgres* c) { objet = c; }
    JetonsProgres* getObjet() { return objet; }


signals:
    void triggered(bool c, JetonsProgres* t);

public slots:
    void triggeredHandler(bool checked) {
        emit triggered(checked, objet);
    }


private:
    JetonsProgres* objet;
    std::string path;
    int h;
    int w;


};









class choixWindowBase : public QMainWindow {

    Q_OBJECT

public:
    choixWindowBase(QWidget* parent = nullptr,std::vector<Carte*> lo = std::vector<Carte*>());
    ~choixWindowBase() {
        delete centralWidget;
        delete labelInstruction;
        delete layout;
    };


signals:
    // marche pas
    void objetSelectionne(Carte* obj);

public slots:
    virtual void objectSelectionneHandler(bool checked, Carte* obj) = 0;
    

private:
    //QT_7Wapp* parent;
    QWidget* centralWidget;
    QLabel* labelInstruction;
    QHBoxLayout* layout;
    std::vector<Carte*> listobject;
};


// classe dérivées
// Defausse Carte Maron Grise adversaire

class choixWindow : public choixWindowBase {

    Q_OBJECT

public:
    choixWindow(QWidget* parent = nullptr, std::vector<Carte*> lo = std::vector<Carte*>()) :
        choixWindowBase(parent, lo) {};


public slots:
    void objectSelectionneHandler(bool checked, Carte* obj);


};



std::vector<Carte*> getJoueurInactifCarte(Couleur c);
void effetDefausseCarte(Carte* c);
void effetDefausseCarteWin(Couleur c);


// defausse de carte defausse

class choixWindowDefausse : public choixWindowBase {

    Q_OBJECT

public:
    choixWindowDefausse(QWidget* parent = nullptr, std::vector<Carte*> lo = std::vector<Carte*>()) :
        choixWindowBase(parent, lo) {};


public slots:
    void objectSelectionneHandler(bool checked, Carte* obj);


};

void effetDefausseCarteDefausseWin();
void effetDefausseCarteDefausse(Carte* c);



// DEFAUSSE JETONS CHOIX
class choixWindowJetonsBase : public QMainWindow {

    Q_OBJECT

public:
    choixWindowJetonsBase(QWidget* parent = nullptr, std::vector<JetonsProgres*> lo = std::vector<JetonsProgres*>());
    ~choixWindowJetonsBase() {
        delete centralWidget;
        delete labelInstruction;
        delete layout;
    };


signals:
    // marche pas
    void objetSelectionne(JetonsProgres* obj);

public slots:
    virtual void objectSelectionneHandler(bool checked, JetonsProgres* obj) = 0;


private:
    //QT_7Wapp* parent;
    QWidget* centralWidget;
    QLabel* labelInstruction;
    QHBoxLayout* layout;
    std::vector<JetonsProgres*> listobject;
};


class choixWindowJetons : public choixWindowJetonsBase {
    Q_OBJECT

public:
    choixWindowJetons(QWidget* parent = nullptr, std::vector<JetonsProgres*> lo = std::vector<JetonsProgres*>()) :
        choixWindowJetonsBase(parent, lo) {};




public slots:
    void objectSelectionneHandler(bool checked, JetonsProgres* obj);

};

void effetDefausseJetonsDefausseWin();
void effetDefausseJetons(JetonsProgres* j);





class choixWindowJetonsControleur : public choixWindowJetonsBase {
    Q_OBJECT

public:
    choixWindowJetonsControleur(QWidget* parent = nullptr, std::vector<JetonsProgres*> lo = std::vector<JetonsProgres*>()) :
        choixWindowJetonsBase(parent, lo) {};




public slots:
    void objectSelectionneHandler(bool checked, JetonsProgres* obj);

};

void effetDefausseJetonsControleurWin();
void effetControlleurJetons(JetonsProgres* j);
