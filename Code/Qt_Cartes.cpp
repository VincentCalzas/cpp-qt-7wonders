#include "Qt_Cartes.h"
#include <sstream>
#include <iostream>
#include "main.h"
#include "Controleur.h"
#include "Plateau.h"
#include "PyramideAge.h"
#include "joueur.h"
#include "QT_7Wapp.h"
#include "Carte.h"
#include "CustomWidget.h"
#include "EffetUi.h"
#include "effet.h"

void buttonMerveilles::triggeredHandler(bool checked) {
    emit triggeredCarte(checked, carte);

}

buttonMerveilles::buttonMerveilles(const QString& text , QWidget* parent, Carte* c) : QPushButton(text, parent), carte(c) {
    std::string path = "..\\..\\QT_app_7wonders\\Images\\Cartes\\Merveilles\\" + carte->getNom() + ".jpg";
    int r = 10;
    QSize size = QSize(20 * r, 13 * r);
    QIcon icon = QIcon(QString::fromStdString(path));
    this->setIcon(icon);
    this->setIconSize(size);
    this->setFixedSize(size);
    connect(this, SIGNAL(clicked(bool)), this, SLOT(triggeredHandler(bool)));
};



void choixConstruireMerveilles::updateLayout(Carte * c) {

    batiment = c;
    viderLayout(layout);

    Joueur* j = Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur());
    Carte** merveilles = j->getMerveilles();
    int nbMerveilles = j->getnbMerveilles();

    for (int i = 0; i < nbMerveilles; i++) {
        buttonMerveilles* button = new buttonMerveilles("", nullptr, merveilles[i]);
        connect(button, &buttonMerveilles::triggeredCarte, this, &choixConstruireMerveilles::construireMerveilleHandler);
        layout->addWidget(button);
    }

}

choixConstruireMerveilles::~choixConstruireMerveilles() {

    viderLayout(layout);

    delete layout;

}

void choixConstruireMerveilles::construireMerveilleHandler(bool ch, Carte* c) {
    emit construireMerveille(c, batiment);
}

void choixConstruireMerveillesWindow::construireMerveilleHandler(Carte* c, Carte* b) {
    emit construireMerveille(c, b);
}

choixConstruireMerveillesWindow::choixConstruireMerveillesWindow(QWidget* parent, Carte* m_carte) : QMainWindow(parent) {
    centralWidget = new choixConstruireMerveilles(parent,  m_carte);
    setCentralWidget(centralWidget);
    connect(centralWidget, &choixConstruireMerveilles::construireMerveille, this,&choixConstruireMerveillesWindow::construireMerveilleHandler);
    
}


//=================================== Carte Batiment


CardWidget::CardWidget(Carte* carte, int width, int height, QT_7Wapp* parent)
        : QWidget(parent), m_carte(carte) ,parent(parent){
    setupUI(width, height);
}

void CardWidget::finChoixCarte(std::string action) {
    parent->finTour();
}

void CardWidget::choixMerveille(Carte* m_carte) {
    parent->choixMerveillesTour( m_carte);
}


void CardWidget::setupUI(int width, int height) {
    m_layout = new QVBoxLayout(this);

    m_imageLabel = new QLabel();
    std::stringstream imagePathStream;
    std::string imagePathStr;

    if (!m_carte->isVisible()) {
        imagePathStream << "../../QT_app_7wonders/Images/Cartes/Age"
                        << Controleur::getInstance().getAge() << "/DosAge" << Controleur::getInstance().getAge() << ".jpg";
        if (m_carte->getCouleur() == Couleur::Violette) {
            imagePathStream << "../../QT_app_7wonders/Images/Cartes/Guildes/DosGuildes.jpg";
        }
    } else if (m_carte->getCouleur() == Couleur::Violette) {
        imagePathStream << "../../QT_app_7wonders/Images/Cartes/Guildes/" << m_carte->getNom() << ".jpg";
    } else {
        imagePathStream << "../../QT_app_7wonders/Images/Cartes/Age"
                        << Controleur::getInstance().getAge() << "/" << m_carte->getNom() << ".jpg";
    }

    imagePathStr = imagePathStream.str();
    QString imagePath = QString::fromStdString(imagePathStr);
    QPixmap pixmap(imagePath);

    if (pixmap.isNull()) {
        std::cout << "Image non chargée: " << imagePath.toStdString() << std::endl;
        m_imageLabel->setText("Image pas trouvée ");
    } else {
        m_imageLabel->setPixmap(pixmap.scaled(width, height, Qt::KeepAspectRatio));
    }

    m_nomBouton = new QPushButton(QString::fromStdString(m_carte->getNom()));
    if (not m_carte->isAccessible()) m_nomBouton->setEnabled(false);


    connect(m_nomBouton, &QPushButton::clicked, this, &CardWidget::handleButtonClick);

    

    m_layout->addWidget(m_imageLabel);
    m_layout->addWidget(m_nomBouton);
}


int* choisirRessourcesAReduire_QT(Carte* carte) {
    int* coutDeConstruction = new int[5];
    std::vector<std::string> RessourceListe = { "bois", "argile", "pierre", "verre", "papyrus" };
    std::copy(carte->getCoutDeConstruction(), carte->getCoutDeConstruction() + 5, coutDeConstruction);

    std::cout << "Vous pouvez choisir 2 ressources a reduire pour la construction de " << carte->getNom() << "." << std::endl;

    for (int i = 0; i < 2; ++i) {

        std::string ressource;
        std::cout << "Choisissez la ressource à reduire (bois, argile, pierre, verre, papyrus): ";
        if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
            ressource = RessourceListe.at(rand() % RessourceListe.size());
        }
        else {
            std::cin >> ressource;
        }
        QMessageBox msgBox;
        msgBox.setText("Voici le choix de ressource a réduire");
        msgBox.setInformativeText("Choisissez une ressource a reduire:");
        QAbstractButton *BoisBoutton;
        QAbstractButton *ArgileBoutton ;
        QAbstractButton *VerreBoutton ;
        QAbstractButton *PapyrusBoutton ;
        QAbstractButton *PierreBoutton ;

        if (coutDeConstruction[0] >= 1) {
            BoisBoutton = msgBox.addButton("Bois", QMessageBox::YesRole);
        } if (coutDeConstruction[1] >= 1) {
            ArgileBoutton = msgBox.addButton("Argile", QMessageBox::YesRole);
        }if (coutDeConstruction[2] >= 1) {
            PierreBoutton = msgBox.addButton("Pierre", QMessageBox::YesRole);
        }if (coutDeConstruction[3] >= 1) {
            VerreBoutton = msgBox.addButton("Verre", QMessageBox::YesRole);
        }if (coutDeConstruction[4] >= 1) {
            PapyrusBoutton = msgBox.addButton("Papyrus", QMessageBox::YesRole);
        }

        msgBox.exec();
        
        if (coutDeConstruction[0] >= 1 && msgBox.clickedButton() == BoisBoutton ) {
            coutDeConstruction[0]--;
        } else if (coutDeConstruction[1] >= 1 && msgBox.clickedButton() == ArgileBoutton) {
            coutDeConstruction[1]--;
        } else if (coutDeConstruction[2] >= 1 && msgBox.clickedButton() == PierreBoutton) {
            coutDeConstruction[2]--;
        } else if (coutDeConstruction[3] >= 1 && msgBox.clickedButton() == VerreBoutton) {
            coutDeConstruction[3]--;
        } else if (coutDeConstruction[4] >= 1 && msgBox.clickedButton() == PapyrusBoutton) {
            coutDeConstruction[4]--;
        } else {
            std::cout << "Ressource invalide. Reessayez." << std::endl;
        }
        i--;
    }

    return coutDeConstruction;
}



int calculCoutCommerce_QT(Carte& c) {
    unsigned int coutTotal = 0;
    int cJauneComplexeBoisArgilePierre = 0; //nb fois ou la ressource est utiliser
    int cJauneComplexeVerrePapyrus = 0;
    int cMerveilleComplexeBoisArgilePierre = 0;
    int cMerveilleComplexeVerrePapyrus = 0;

    // RESSOURCE
    // chercher le cout de construction de la carte, ie list des ressours
    int* coutDeConstruction = c.getCoutDeConstruction();

    // Si reduction la construction coute 2 ressources en moins pour une merveilles ou carte bleu
    if ((Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getReducMerveille() && c.getCouleur() == Couleur::Merveille) || (Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getReducBatBleu() && c.getCouleur() == Couleur::Bleu)) {
        coutDeConstruction = choisirRessourcesAReduire_QT(&c);


    }

    for (unsigned int i = 0; i < sizeRessources; i++) {
        int coutRessource = (coutDeConstruction)[i];
        if (coutRessource > 0) {


            int nbRessourceJoueurSimple =  Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->get_ressource()[i][0];

            /*cas où la ressource est gratuite, soit car on assez de ressource simple correspondante, soit car on a une ou des ressources complexes qui nous permettent d'acheter*/

            if (nbRessourceJoueurSimple >= coutRessource) { continue; } //gratuit car j'ai cette ressource en quantite suffisante

                /*cas où on n'a pas cette ressource en quantite suffisante mais on en a quand même => pas de surcout*/

            else if (nbRessourceJoueurSimple > 0 || Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->get_ressource()[i][1] != 0) { // le joueur a pas assez de ressource mais a une ressource complexe
                int difference = coutRessource - nbRessourceJoueurSimple; //nb de ressources manquantes

                /*prise en compte des ressources complexes*/
                if (i == 0 || i == 1 || i == 2) { //si la ressource que je veux acheter est bois ou argile ou pierre
                    // tant qu'il y a des ressources complexes correspondantes et que la différence n'est pas nulle, enlever la différence
                    while ((Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->get_ressource()[i][1] - cJauneComplexeBoisArgilePierre) > 0 && (difference != 0))
                    {
                        cJauneComplexeBoisArgilePierre++;
                        difference--;
                    }

                }
                    //idem pour ressources 3 et 4
                else if (i == 3 || i == 4) { //si la ressource que je veux acheter est verre ou papyrus
                    while ((Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->get_ressource()[i][1] - cJauneComplexeVerrePapyrus) > 0 && (difference != 0))
                    {
                        cJauneComplexeVerrePapyrus++;
                        difference--;
                    }

                }

                if (Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getCommerce()[i] == -1) coutTotal += difference; // règle de commerce, 1 unite la ressource
                else coutTotal += 2 * difference;//je paie 2 par ressource manquante et aucun surcoût, peu importe le jeu adverse car j'ai dejà au moins une ressource necessaire

                //else coutTotal += 2 * difference;//je paie 2 par ressource manquante et aucun surcoût, peu importe le jeu adverse car j'ai dejà au moins une ressource necessaire
            }

                /*cas où je n'ai aucune ressource necessaire, le surcoût s'applique, on utilise le commerce */

            else if (nbRessourceJoueurSimple == 0 && Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->get_ressource()[i][1] == 0) {
                if (Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getCommerce()[i] == -1) coutTotal += coutRessource;
                else coutTotal += coutRessource * Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getCommerce()[i];
            }
        }
    }

    //On donne les pièces à l'adversaire lorsque l'effet Economie et actif
    if (Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getDonneCommerce() == 1) {
        int JoueurAd = Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getNumero() % 2 + 1;
        Joueur* Jad = Controleur::getInstance().getJoueur(JoueurAd);
        Jad->addPieces(coutTotal);
    }

    return coutTotal + c.getPrix();
}

bool CardWidget::construire_QT(Carte* carte) {
    // mise a jour des regles du commerce
    Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->majCommerce(*Controleur::getInstance().getJoueurInactif());

    int cout_a_payer=0;
    if (not carte->scanChainage(*Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur()))) { // si il n'y a pas de chainage il faut calculer le cout, retourn true si chainage
        cout_a_payer = calculCoutCommerce_QT(*carte);
        std::cout << "Le cout que vous devez payer est de " << cout_a_payer << " pieces." << std::endl;
    }
    else { // si il y a un chainage et que le joueur a urbaniseme comme jetons, le joueur reçoit 4 pieces
        if (Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getUrbanisme()) {
            Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->addPieces(4);
        }
    }

    if (cout_a_payer > Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getPieces()) {
        cout << "Vous ne pouvez pas construire cette carte." << endl;
        return false;
    }

    Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->setPieces( Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getPieces() - cout_a_payer);

    //prise en compte du fait que Stratégie ne s'applique pas sur les merveilles
    size_t strategieInit = Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->getStrategie();
    if (carte->getCouleur() == Couleur::Merveille) {
        Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->SetStrategie(0);
    }

    QT_7Wapp::getInstance().apply_QT(carte,*Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur()) );
    Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->ajout_carte_cite(*carte);
    cout << "Carte " << carte->getNom() << " construite avec succes." << endl;
    Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur())->SetStrategie(strategieInit);
    return true;
}








void CardWidget::handleButtonClick() {
    QMessageBox msgBox;
    msgBox.setText("Que voulez-vous faire avec cette carte?");
    msgBox.setInformativeText("Choisissez une option:");
    QAbstractButton* constructButton = msgBox.addButton("Construire", QMessageBox::YesRole);
    QAbstractButton* cancel = msgBox.addButton("Annuler", QMessageBox::NoRole);
    QAbstractButton* discardButton = msgBox.addButton("Défausser", QMessageBox::ApplyRole);
    QAbstractButton* constructMButton = msgBox.addButton("Construire Merveille", QMessageBox::AcceptRole);

    msgBox.exec();

    Controleur& controleur = Controleur::getInstance();
    Joueur* joueur = controleur.getJoueur(controleur.getDernierJoueur());

    if (m_carte->isAccessible()){
        if (msgBox.clickedButton() == constructButton ) {
            QT_7Wapp::getInstance().setInstruction("Vous avez choisi de construire la carte: " + m_carte->getNom());

        std::cout << "Vous avez choisi de construire la carte: " << m_carte->getNom() << std::endl;

        if (m_carte->getCouleur() == Couleur::Vert) {
            if (joueur->construireSansApply(m_carte)) {
                //si la carte verte a été construire on peut appliquer tout ces effet suaf ajoutsymbole
                Effet** effets = m_carte->getEffets();
                for (int i = 0; i < m_carte->getNbEffets(); i++) {
                    if (effets[i]->getNom() != "AjoutSymboleScientifique") {
                        effets[i]->apply(*joueur);
                    }
                    else
                    {
                        AjoutSymboleScientifique* e = dynamic_cast<AjoutSymboleScientifique*>(effets[i]);
                        //int index_symbole = indice_symbole_s(nom_symbole);
                        joueur->addSymboleScient(e->getnomSymbol());
                        if (joueur->verif_nb_symbole_scient()) {
                            std::string text = "Victoire scientifique du joueur " + joueur->getNumero() ;
                            QT_7Wapp::getInstance().setInstruction(text);
                           
                        }
                        if (joueur->verif_tirage_jeton()) {
                            effetDefausseJetonsControleurWin();

                        }
                    }
                }
                QT_7Wapp::getInstance().setInstruction("Carte construite avec succès.");
            //std::cout << "Vous avez choisi de construire la carte: " << m_carte->getNom() << std::endl;
            //if (construire_QT(m_carte)) { // j'ai du mal a capter le soucis alors je laisse comme ça
            //    std::cout << "Carte construite avec succès." << std::endl;
            //    QT_7Wapp::getInstance().setInstruction("Carte construite avec succès.");
            //    // APPLIQUER EFFET DE CHOIX

                // chercher l'arbre de la carte choisis
                Arbre* arbre_carte_choisi = Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().getArbre((m_carte->getNom()));
                // actualiser la carte pour que l'arbre concerné n'est plus de carte
                arbre_carte_choisi->resetCarte();
                // actualiser l'arbre l'arbre actualiser
                Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().actualiser_age();
                
                finChoixCarte("construire");
            }
            else {
                QT_7Wapp::getInstance().setInstruction("Construction échouée.");

            }
        }
        else 
        if (joueur->construire2(m_carte)) { // j'ai du mal a capter le soucis alors je laisse comme ça
            std::cout << "Carte construite avec succès." << std::endl;
            QT_7Wapp::getInstance().setInstruction("Carte construite avec succès.");
            // APPLIQUER EFFET DE CHOIX
                
                // chercher l'arbre de la carte choisis
                Arbre* arbre_carte_choisi = Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().getArbre((m_carte->getNom()));
                // actualiser la carte pour que l'arbre concerné n'est plus de carte
                arbre_carte_choisi->resetCarte();
                // actualiser l'arbre l'arbre actualiser
                Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().actualiser_age();

                finChoixCarte("construire");



            }else {
                QT_7Wapp::getInstance().setInstruction("Construction échouée.");
                std::cout << "Construction échouée." << std::endl;
            }
        } else if (msgBox.clickedButton() == discardButton) {
            std::cout << "Vous avez choisi de défausser la carte: " << m_carte->getNom() << std::endl;
            QT_7Wapp::getInstance().setInstruction("Vous avez choisi de défausser la carte: " + m_carte->getNom());

            //joueur->defausserCarte(*m_carte); // pas la bonne fonction
            Controleur::getInstance().getEspaceDeJeu()->getDefausse().ajout_carte_defausse(m_carte);
            //gagne 2 pièces + 1 piece par carte jaune
            joueur->addPieces(2 + joueur->getNbCartesJaunes());
            // chercher l'arbre de la carte choisis
            Arbre* arbre_carte_choisi = Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().getArbre((m_carte->getNom()));
            // actualiser la carte pour que l'arbre concerné n'est plus de carte
            arbre_carte_choisi->resetCarte();
            // actualiser l'arbre l'arbre actualiser
            Controleur::getInstance().getEspaceDeJeu()->getPlateauCartes().actualiser_age();

            finChoixCarte("construire");

        }
        else if (msgBox.clickedButton() == constructMButton)
        {
            //test
            //effetDefausseCarteWin(Couleur::Marron);
            QT_7Wapp::getInstance().setInstruction("Construction merveilles choisie");
            choixMerveille(m_carte);


        }
    }


}




