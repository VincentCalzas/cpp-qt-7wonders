#ifndef CARDWIDGET_H
#define CARDWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QMainWindow>
#include "Controleur.h"

extern class Carte;
extern class QT_7Wapp;
extern class buttonCarte;


//=================================== Merveilles
class buttonMerveilles : public QPushButton {
    Q_OBJECT

public:
    buttonMerveilles(const QString& text = "", QWidget* parent = nullptr, Carte* c = nullptr);
    ~buttonMerveilles() = default;

    void setCarte(Carte* c) { carte = c; }
    Carte* getCarte() { return carte; }
    


signals:
    void triggeredCarte(bool c, Carte* carte);

public slots:

    void triggeredHandler(bool checked);


private:
    Carte* carte;
    std::string path;


};



class choixConstruireMerveilles : public QWidget {

    Q_OBJECT

public:
    choixConstruireMerveilles(QWidget* parent=nullptr, Carte* m_carte=nullptr) : QWidget(parent),batiment(m_carte) {
        //setCentralWidget(widget);
        layout = new QHBoxLayout(this);
        this->setLayout(layout);

        updateLayout(batiment);
        
    }

    void updateLayout(Carte * c);    
    ~choixConstruireMerveilles();
 
signals:
    void construireMerveille(Carte* c, Carte* b);

public slots:
    void construireMerveilleHandler(bool ch, Carte* c);
    

private:
    QWidget* widget;
    QLabel* labelInstruction;
    QHBoxLayout* layout;
    Carte* batiment;

};


class choixConstruireMerveillesWindow : public QMainWindow {

    Q_OBJECT

public:
    choixConstruireMerveillesWindow(QWidget* parent = nullptr, Carte* m_carte=nullptr);
    ~choixConstruireMerveillesWindow() {
        delete centralWidget;
    }

    void updateLayout(Carte* c) {
        centralWidget->updateLayout(c);
    }


    
signals:
    void construireMerveille(Carte* c,Carte* b);

public slots:
    void construireMerveilleHandler(Carte* c, Carte* b);

private:
    choixConstruireMerveilles* centralWidget;
};







//===============================
class CardWidget : public QWidget {
Q_OBJECT

public:
    CardWidget(Carte* carte, int width, int height, QT_7Wapp* parent = nullptr);

private slots:
    void handleButtonClick();


    void finChoixCarte(std::string action);
    void choixMerveille(Carte *c );
   /* bool construireMerveille_Qt(Carte* carte);
    void apply_QT(Carte* carte, Joueur& joueur);*/
    
    bool construire_QT(Carte* carte);


private:
    QT_7Wapp* parent;
    Carte* m_carte;
    QLabel* m_imageLabel;
    QPushButton* m_nomBouton;
    QVBoxLayout* m_layout;
    void setupUI(int width, int height);
};

int* choisirRessourcesAReduire_QT(Carte* carte);
int calculCoutCommerce_QT(Carte& c);

#endif // CARDWIDGET_H
