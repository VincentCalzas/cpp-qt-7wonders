#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QT_7Wapp.h"
#include "JoueurUi.h"
#include "PlateauUi.h"
#include <QScrollArea>
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <QLineEdit>
#include <QComboBox>

extern class choixConstruireMerveillesWindow;
extern class CardWidget;
extern class choixConstruireMerveillesWindow;
extern class DebutJeuDialog;

class QT_7Wapp : public QMainWindow
{
    Q_OBJECT

public:
    friend CardWidget;
    QT_7Wapp(QWidget *parent = nullptr);

    ~QT_7Wapp();

   /* void setlabelJ1(QString text) { ui.label_nomJoueur1->setText(text); }
    void setlabelJ2(QString text) { ui.label_nomJoueur2->setText(text); }*/
    JoueurUi* getUiJ(int i) {
        if (i == 1) return UiJ1;
        else return UiJ2;
    }
    Ui::QT_7WappClass getUi() { return ui; }

    void updatePhase(bool check) {
        enCours = check;
    }

    void setNomJ1(std::string s) { UiJ1->setName(s); }
    void setNomJ2(std::string s) { UiJ2->setName(s); }


    void construireCarte();
    void updateCite();

    void lancerParti();
    void lancerChoixMerveille();
    void finChoixMerveille();
    void lancerAgeI();
    void MiseAJourPyramide();
    void finTour();
    void finAge();
    void finPartie();
    void choixMerveillesTour(Carte* m_carte);
    void MerveilleChoisieTour(Carte* m_carte, Carte* b_carte);

    void apply_QT(Carte* carte, Joueur& joueur);
    bool construireMerveille_Qt(Carte* carte);

    void ChoixJoueur();
    void ChoixJoueurWin(int j);



    void setInstruction(std::string text);
    void setInstructionTour(std::string text);
    WidgetChoixMerveille* choixMerveilles;
    choixConstruireMerveillesWindow* winMerveilles = nullptr;
    DebutJeuDialog* diagDebut = nullptr;

    //void effetDefausseCarteWin(Couleur c);
    static QT_7Wapp& getInstance() {
        static QT_7Wapp instance;
        return instance;

    }

private:
    JoueurUi* UiJ1;
    JoueurUi* UiJ2;
    int dernierJoueur=1;

    PlateauScientifiqueUi* plateauScientifiqueUi;
    PlateauConflitUi * plateauConflitUi;
    Ui::QT_7WappClass ui;

    bool enCours = true;
    QPushButton* construireButton;
    Joueur* joueur;

    // scroll Area Pyramide
    QScrollArea* scrollArea;
    // Create a container widget for the pyramides
    QWidget* container;
    QVBoxLayout* containerLayout;

};

class DebutJeuDialog : public QDialog {
Q_OBJECT

public:
    DebutJeuDialog(QWidget *parent = nullptr);

private slots:
    void onConfirm();

private:
    QLineEdit *nameJoueur1;
    QLineEdit *nameJoueur2;
    QComboBox *iaComboBox;
    QComboBox *niveauIAComboBox;
    QComboBox *extensionComboBox;
    QPushButton *confirmButton;
};

void viderLayout(QLayout* layout);
