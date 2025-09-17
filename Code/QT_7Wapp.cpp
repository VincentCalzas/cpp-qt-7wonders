#include "QT_7Wapp.h"
#include "JoueurUi.h"
#include "Controleur.h"
#include "Carte.h"
#include "Plateau.h"
#include "PyramideAge.h"
#include "CustomWidget.h"
#include "PlateauUi.h"
#include "main.h"
#include "effet.h"
#include "EffetUi.h"
#include <QScrollArea>
#include <QMessageBox>
#include <QApplication>
#include "Qt_Cartes.h"


void QT_7Wapp::setInstruction(std::string text) {
    ui.label_instruction->setText(QString::fromStdString(text));
}

void QT_7Wapp::setInstructionTour(std::string text) {
    ui.label_tour->setText(QString::fromStdString(text));

}


QT_7Wapp::QT_7Wapp(QWidget *parent)
        : QMainWindow(parent)
{
    ui.setupUi(this);

    UiJ1 = new JoueurUi(parent, 1);
    UiJ2 = new JoueurUi(parent , 2);
    
    DebutJeuDialog();

    plateauScientifiqueUi = new PlateauScientifiqueUi(this);
    plateauConflitUi = new PlateauConflitUi(this);

    UiJ1->setName("");
    UiJ2->setName("");

    ui.layout_J1->addWidget(UiJ1);
    ui.layout_J2->addWidget(UiJ2);

    ui.layout_plateauScientifique->addWidget(plateauScientifiqueUi);
    ui.layout_plateauConflit->addWidget(plateauConflitUi);

    // create scroll area pour les pyramides
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    // Create a container widget for the pyramides
    container = new QWidget();
    scrollArea->setWidget(container);
    containerLayout = new QVBoxLayout(container);
    //containerLayout contient les Pyramides


    setInstruction("Le Choix des Merveilles Débute ! Le joueur 1 commence : ");



    // Controleur::getInstance().setAge(2);
    // Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_age();
    // Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().afficher_age();

    // pyramide = createPyramide_age2();
    // containerLayout->addWidget(pyramide);

    // delete pyramide;

    // Controleur::getInstance().setAge(3);
    // Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_age();
    // Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().afficher_age();

    // pyramide = createPyramide_age3();
    // containerLayout->addWidget(pyramide);

    // // Set the container widget as the scroll area widget
    // scrollArea->setWidget(container);

    // // Add the scroll area to the layout
    // ui.verticalLayout_9->addWidget(scrollArea);

    //delete pyramide;


}

void QT_7Wapp::construireCarte() {
    Carte* nouvelleCarte = new Carte("Nouvelle Carte", Couleur::Rouge, 3, Age::Age1);
    joueur->construire2(nouvelleCarte); //  je capte pas ici ça marche

    updateCite();
}

void QT_7Wapp::updateCite() {
    //citeWidget->addCarte(joueur); // soit on update via joueur soit on garde en memoire la carte
    // soit ptet creation d'une file ptet plus simple que juste s'embter avec ça
}

QT_7Wapp::~QT_7Wapp()
{
    delete UiJ1;
    delete UiJ2;

    delete plateauScientifiqueUi;
    delete plateauConflitUi;

    delete construireButton;
    delete joueur;

    // scroll Area Pyramide
    delete scrollArea;
    // Create a container widget for the pyramides
    delete container;
    delete containerLayout;
}


void QT_7Wapp::lancerChoixMerveille() {
    choixMerveilles = new WidgetChoixMerveille(this);
    ui.verticalLayout_9->addWidget(choixMerveilles);
}

void viderLayout(QLayout* layout) {
    QLayoutItem* wItem;
    /* if (!ui->widget->layout())
         ui->widget->setLayout(new QVBoxLayout());*/
    while ((wItem = layout->takeAt(0)) != 0)
    {
        if (wItem->widget())
            wItem->widget()->setParent(NULL);
        delete wItem;
    }
}

void QT_7Wapp::finChoixMerveille(){

    viderLayout(ui.verticalLayout_9);

    lancerAgeI();

}

void QT_7Wapp::choixMerveillesTour(Carte * m_carte) {
    if (winMerveilles == nullptr) {
        winMerveilles = new choixConstruireMerveillesWindow(this,m_carte);
        connect(winMerveilles, &choixConstruireMerveillesWindow::construireMerveille, this, &QT_7Wapp::MerveilleChoisieTour);

    }
    else {   winMerveilles->updateLayout( m_carte);   }

    winMerveilles->show();

}


bool QT_7Wapp::construireMerveille_Qt(Carte* carte) {
    // mise a jour des regles du commerce
    int numJoueur = Controleur::getInstance().getDernierJoueur();
    Controleur::getInstance().getJoueur(numJoueur)->majCommerce(*Controleur::getInstance().getJoueurInactif());

    int cout_a_payer = 0;
    cout_a_payer = calculCoutCommerce_QT(*carte);
    std::cout << "Le cout a payer est" << cout_a_payer << std::endl;

    if (cout_a_payer > Controleur::getInstance().getJoueur(numJoueur)->getPieces()) {
        cout << "Vous ne pouvez pas construire cette carte." << endl;
        return false;
    }

    int pieces = Controleur::getInstance().getJoueur(numJoueur)->getPieces() - cout_a_payer;
    Controleur::getInstance().getJoueur(numJoueur)->setPieces(pieces);
    Controleur::getInstance().getJoueur(numJoueur)->deplacerMerveilleCite(*carte);
    apply_QT(carte, *Controleur::getInstance().getJoueur(numJoueur));
    cout << "Merveille " << carte->getNom() << " construite avec succès." << endl;
    return true;
}

void QT_7Wapp::apply_QT(Carte* carte, Joueur& joueur) {
    //QT_7Wapp::getInstance().setInstructionTour("Trou merveille" + std::to_string(joueur.getNumero()));
    for (size_t i = 0; i < carte->getNbEffets(); i++) {
        if (carte->getEffets()[i]->getNom() == "defausseCircusMaximus") { //la defausse du circus
            //insertion des differents apply // carte grises !!!!
            effetDefausseCarteWin(Couleur::Grise);
            continue;
        }
        else if (carte->getEffets()[i]->getNom() == "TirageJetonLaGrandeBibliotheque") {
            effetDefausseJetonsDefausseWin();
            continue;
        }
        else if (carte->getEffets()[i]->getNom() == "TirageDefausseLeMausolee") {
            effetDefausseCarteDefausseWin();
            continue;
        }
        else if (carte->getEffets()[i]->getNom() == "defausseLaStatuedeZeus") { //defause zeus pourtant j'ai pas modife le nom mm que circus
            effetDefausseCarteWin(Couleur::Marron);
            continue; //passe a la prochaine iteration de la boucle //carte marron !
        }
        carte->getEffets()[i]->apply(joueur);
    }
}


DebutJeuDialog::DebutJeuDialog(QWidget *parent)
        : QDialog(parent) {
    setWindowTitle("Début du Jeu");

    // Form layout
    QFormLayout *formLayout = new QFormLayout;

    // Player names
    nameJoueur1 = new QLineEdit(this);
    nameJoueur2 = new QLineEdit(this);
    formLayout->addRow("Nom du Joueur 1:", nameJoueur1);
    formLayout->addRow("Nom du Joueur 2:", nameJoueur2);

    // IA selection
    iaComboBox = new QComboBox(this);
    iaComboBox->addItem("Non", 0);
    iaComboBox->addItem("Oui", 1);
    formLayout->addRow("Joueur 2 IA:", iaComboBox);

    // Niveau IA
    niveauIAComboBox = new QComboBox(this);
    niveauIAComboBox->addItem("Basique", 0);
    formLayout->addRow("Niveau de l'IA:", niveauIAComboBox);

    // Extensions
    extensionComboBox = new QComboBox(this);
    extensionComboBox->addItem("Pas d'extension", 0);
    formLayout->addRow("Extension:", extensionComboBox);

    // Confirm button
    confirmButton = new QPushButton("Confirmer", this);
    formLayout->addWidget(confirmButton);

    setLayout(formLayout);

    connect(confirmButton, &QPushButton::clicked, this, &DebutJeuDialog::onConfirm);
}


void DebutJeuDialog::onConfirm() {
    // Get values from the inputs
    QString name1 = nameJoueur1->text();
    QString name2 = nameJoueur2->text();
    int ia = iaComboBox->currentData().toInt();
    int niveauIA = niveauIAComboBox->currentData().toInt();
    int extension = extensionComboBox->currentData().toInt();

    Controleur::getInstance().setIa(ia);
    Controleur::getInstance().getJoueur(1)->setNom(name1.toStdString());
    Controleur::getInstance().getJoueur(2)->setNom(name2.toStdString());
    QT_7Wapp::getInstance().setNomJ1(name1.toStdString());
    QT_7Wapp::getInstance().setNomJ2(name2.toStdString());

    

    std::cout << "Nom Joueur 1: " << name1.toStdString() << std::endl;
    std::cout << "Nom Joueur 2: " << name2.toStdString() << std::endl;
    std::cout << "IA: " << ia << std::endl;
    std::cout << "Niveau IA: " << niveauIA << std::endl;
    std::cout << "Extension: " << extension << std::endl;

    accept();
}

void QT_7Wapp::MerveilleChoisieTour(Carte * m_carte, Carte* b_carte) {
    Joueur* joueur = Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur());
    if (construireMerveille_Qt(m_carte)) { // j'ai du mal a capter le soucis alors je laisse comme ça
        std::cout << "Carte construite avec succès." << std::endl;

        // APPLIQUER EFFET DE CHOIX

        // chercher l'arbre de la carte choisis
        Arbre* arbre_carte_choisi = Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().getArbre((b_carte->getNom()));
        // actualiser la carte pour que l'arbre concerné n'est plus de carte
        arbre_carte_choisi->resetCarte();
        // actualiser l'arbre l'arbre actualiser
        Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().actualiser_age();
        finTour();

    }
    winMerveilles->hide();
}




void QT_7Wapp::finPartie() {
    std::string text = "   ";

    if (Controleur::getInstance().getAge() == 4) {

        int pdvJ1 = Controleur::getInstance().compterPointsJoueur(1);
        int pdvJ2 = Controleur::getInstance().compterPointsJoueur(2);

        if (pdvJ1 > pdvJ2) {
            text = "Le joueur " + Controleur::getInstance().getJoueur(1)->getNom() + "a gagne avec " + std::to_string(pdvJ1) + " points contre " + std::to_string(pdvJ2) + "points !";
        }
        else if (pdvJ2 > pdvJ1) {
            text = "Le joueur " + Controleur::getInstance().getJoueur(2)->getNom() + "a gagne avec " + std::to_string(pdvJ2) + " points contre " + std::to_string(pdvJ1) + "points !";
        }
        else {
            int pdvBleuJ1 = Controleur::getInstance().compterPointsJoueurBleu(1);
            int pdvBleuJ2 = Controleur::getInstance().compterPointsJoueurBleu(2);

            if (pdvBleuJ1 > pdvBleuJ2) {
                text = "Le joueur " + Controleur::getInstance().getJoueur(1)->getNom() + "a gagne grace aux cartes bleus " + std::to_string(pdvBleuJ1) + " points contre " + std::to_string(pdvBleuJ2) + "points !";
            }
            else if (pdvBleuJ2 > pdvBleuJ1) {
                text = "Le joueur " + Controleur::getInstance().getJoueur(2)->getNom() + "a gagne grace aux cartes bleus " + std::to_string(pdvBleuJ2) + " points contre " + std::to_string(pdvBleuJ1) + "points !";
            }
            else {
                text = "Egalite ! ";
            }



        }
    }
    else {
        int idJ = Controleur::getInstance().getDernierJoueur() % 2 + 1;
        bool fin = Controleur::getInstance().getEspaceDeJeu()->getPlateauConflit().check_victoireMilitaire();
        if (fin == true) {
            text = "Le joueur " + std::to_string(idJ)+ " " + Controleur::getInstance().getJoueur(idJ)->getNom() + "a gagne militairement";
        }

        else if (Controleur::getInstance().getJoueur(idJ)->getNbJeton() == 6) {
            text = "Le joueur " + std::to_string(idJ) + " " + Controleur::getInstance().getJoueur(idJ)->getNom() + "a gagne scientifiquement";

        }
    }

    QMessageBox msgBox;
    msgBox.setText(QString::fromStdString(text));
    msgBox.setInformativeText("Choisissez une option:");
    QAbstractButton* replayButton = msgBox.addButton("Recommencer une partie", QMessageBox::YesRole);
    QAbstractButton* quitButton = msgBox.addButton("Quitter le jeu", QMessageBox::NoRole);

    msgBox.exec();

    if (msgBox.clickedButton() == replayButton) {
        //clear 
        //
        // go recommencer 
        //quit(); // normalement ferme juste la fenetre fin jsuis pas sur
        
        //recommencerPartie(); // 
    } else if (msgBox.clickedButton() == quitButton) {
        // clear
        QApplication::quit();
    }
}






void QT_7Wapp::finTour() {
    //fin du tour
    // mettre a jour la pyramide
    // mettre a jour la cite de ui joueur
    // mettre a jour les info du joueur



    // update de la cite des joueurs et de leurs informations
    for (int ij = 1; ij < 3; ij++) {
        getUiJ(ij)->construireCite();
        getUiJ(ij)->miseAJourInfo();
        getUiJ(ij)->construireJetons();
    }
    Joueur* joueur = Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur());
          
    // mise a jour de l'id du dernier joueur et ajout +1 au nombre de carte jouées
    dernierJoueur = dernierJoueur % 2 + 1;
    setInstructionTour("C'est au joueur " + std::to_string(dernierJoueur) + " de jouer ! ");

    Controleur::getInstance().setDernierJoueur(dernierJoueur);
    Controleur::getInstance().add1NbCarteJouees();

    // mise a jour des plateaus
    plateauConflitUi->actualiserPlateau();
    plateauScientifiqueUi->actualiserPlateau();

    //mettre a jour la pyramide
    MiseAJourPyramide();



    // check fin de partie
    bool fin = Controleur::getInstance().checkFinPartie();

    if (fin) {
        //excecuter la fonction de fin
        finPartie();
    }
    else if (Controleur::getInstance().getNbCarteJouees()>=20)
    {
        // passer à l'age suivant
        finAge();

    }

}

void QT_7Wapp::ChoixJoueurWin(int j) {
    QMessageBox msgBox;
    std::string text = "C'est au joueur " + std::to_string(j) + " de choisir qui va jouer";
    msgBox.setText(QString::fromStdString(text));
    //msgBox.setInformativeText("Choisissez une option:");
    QAbstractButton* b1 = msgBox.addButton("1", QMessageBox::YesRole);
    QAbstractButton* b2 = msgBox.addButton("2", QMessageBox::NoRole);
    msgBox.exec();

    if (msgBox.clickedButton() == b1) { dernierJoueur = 1; Controleur::getInstance().setDernierJoueur(1); }

    else {
        dernierJoueur = 2; Controleur::getInstance().setDernierJoueur(2);
    }

}

void QT_7Wapp::ChoixJoueur() {

    int joueurMene = Controleur::getInstance().getEspaceDeJeu()->getPlateauConflit().getJoueurMene();
    if (joueurMene == 0) {

        // le pion conflit est au centre
        // le dernier joueur actif choisi le joueur qui débute
        int j = dernierJoueur % 2 + 1;
        setInstruction("C'est au joueur " + std::to_string(j) + " de choisir un joueur pour commencer ! ");
        setInstructionTour("C'est au joueur " + std::to_string(j) + " de choisir un joueur pour commencer ! ");


        ChoixJoueurWin(j); //INTERFACE indique le joueur qui doit choisir le joueur qui débute

    }
    else {
        // le joueur mené choisit
        setInstruction("C'est au joueur " + std::to_string(joueurMene) + " de choisir un joueur pour commencer ! ");
        setInstructionTour("C'est au joueur " + std::to_string(joueurMene) + " de choisir un joueur pour commencer ! ");

        ChoixJoueurWin(joueurMene); //INTERFACE indique le joueur qui doit choisir le joueur qui débute
    }


}

void QT_7Wapp::finAge() {
    // reset le nombre de carte jouées pendant le tour
    Controleur::getInstance().setNbCarteJouees(0);
    // passe à l'age suivant
    Controleur::getInstance().setnextAge();




    if (Controleur::getInstance().getAge() == 4) {
        // de la partie
        setInstruction("Fin de la partie ");

        finPartie();

    }
    else{

        setInstruction("Age suivant !");


        //construction de l'arbre de l'age
        Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_age();

        //mise a jour affichage pyramide
        MiseAJourPyramide();
        ChoixJoueur();

    }


}


void QT_7Wapp::MiseAJourPyramide() {
    // Mettre à jour l'affichage de la pyramide
    QWidget* pyramideWidget = nullptr;
    switch (Controleur::getInstance().getAge()) {
        case 1:
            pyramideWidget = createPyramide_age1(this);
            break;
        case 2:
            pyramideWidget = createPyramide_age2(this);
            break;
        case 3:
            pyramideWidget = createPyramide_age3(this);
            break;
        default:
            pyramideWidget = nullptr;
            break;
    }

    if (pyramideWidget) {
        QVBoxLayout* layout = containerLayout;
        if (layout) {
            QLayoutItem* oldItem = layout->takeAt(0); // Suppose que le widget pyramide est le premier élément
            if (oldItem) {
                QWidget* oldWidget = oldItem->widget();
                layout->removeWidget(oldWidget);
                delete oldWidget;
            }
            layout->addWidget(pyramideWidget);
        }
    }

}


void QT_7Wapp::lancerAgeI() {

    Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().construire_age();

    QWidget* pyramide = createPyramide_age1(this);


    //QScrollArea* scrollArea = new QScrollArea(this);
    //scrollArea->setWidgetResizable(true);
    //// Create a container widget for the pyramides
    //QWidget* container = new QWidget();
    //scrollArea->setWidget(container);
    //QVBoxLayout* containerLayout = new QVBoxLayout(container);
    containerLayout->addWidget(pyramide);

    // Add the scroll area to the layout
    ui.verticalLayout_9->addWidget(scrollArea);

}

void QT_7Wapp::lancerParti() {

    diagDebut = new DebutJeuDialog();
    diagDebut->exec();
    //setInstructionTour("C'est au joueur " + std::to_string(Controleur::getInstance().getDernierJoueur()) + " de jouer ! ");

    lancerChoixMerveille();
    //lancerAgeI();

}




