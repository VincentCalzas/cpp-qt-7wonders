#include <string>
#include <iostream>
#include "Affichage.h"
#include "Carte.h"
#include "Plateau.h"
#include "joueur.h"
#include "effet.h"
#include "Controleur.h"
#include "main.h"

using namespace std;

//void Joueur::achatRessource() {};

int Joueur::compterCarteJoueur(Couleur batiment) const {
    unsigned int res = 0;
    for (unsigned int i = 0; i < nbCartesCite; i++) {
        if (cite[i] != nullptr) {
            if (cite[i]->getCouleur() == batiment) res++;
        }
    }
    return res;
}

int Joueur::getNbCartesJaunes() const {
    unsigned int nbCartesJaunes = 0;
    for (unsigned int i = 0; i < nbCartesCite; i++) {
        if (cite[i] != nullptr) {
            if (cite[i]->getCouleur() == Couleur::Jaune) nbCartesJaunes++;
        }
    }
    return nbCartesJaunes;
}




void Joueur::ajout_carte_cite(Carte& c) {
    Carte** newCite = new Carte * [nbCartesCite + 1];
    for (unsigned int i = 0; i < nbCartesCite; i++) {
        newCite[i] = cite[i];
    }
    newCite[nbCartesCite] = &c;
    delete[] cite;
    cite = newCite;
    nbCartesCite++;
}

void Joueur::enlever_carte_cite(Carte* c) {
    for (int i = 0; i < nbCartesCite; i++) {
        if (cite[i] == c) cite[i] = cite[nbCartesCite - 1]; nbCartesCite--; return;

    }
}

void Joueur::ajout_carte_cite_venant_de_defausse(Carte& c) {
    ajout_carte_cite(c);
    c.apply(*this);
}

void Joueur::defausserCarte(Carte& c) {
    pieces += 2 + getNbCartesJaunes();
    Controleur::getInstance().getEspaceDeJeu()->getDefausse().ajout_carte_defausse(&c);
    //enlever carte de la cite joueur
    
    //c.supprimerCarteArbre();
};

/*int Joueur::pickCarte(Carte& c, Joueur& j2) { //cette methode verifie que j'ai le droit de choisir une carte c (en fonction de son cout) ; je l'ai transformee en int et j'ai ajoute j2 en paramètre
	int autoriser = 0;
	//cas 1 : chainage : comment le verifier ? si chainage => carte gratuite => autoriser = 1

	//cas 2 : grâce à mes ressources, je peux choisir cette carte
	int coutTotal = calculCoutCommerce(c, j2);
	coutTotal += c.getPrix(); //prise en compte du prix en pièces de la carte
	if (coutTotal <= pieces) autoriser = 1;
	return autoriser;
}
*/

int Joueur::compterSymbolesScient() const {
    unsigned int nbSymbolesScient = 0;
    for (unsigned int i = 0; i < sizeSymboles; i++) {
        if (symbolesScient[i] != 0) nbSymbolesScient++;
    }
    return nbSymbolesScient;
}

bool Joueur::verif_nb_symbole_scient() const {//verifie si le joueur a un symbole scientifique de chaque=> gagne
    for (size_t i=0; i < sizeSymboles; i++){
        if (symbolesScient[i] == 0) return false;
    }
    return true;
}

void Joueur::addSymboleScient(std::string nom) {
	int index_symbole = indice_symbole_s(nom); 
	symbolesScient[index_symbole] += 1;
}


bool Joueur::verif_tirage_jeton() const { //verifie si le joueur a deux fois le mm symbole (si c'est le cas il peut tirer un jeton)
    for (size_t i = 0; i < sizeSymboles; i++) {
        if (symbolesScient[i] == 2) {
            symbolesScient[i] == 3; //on passe à 3 pour eviter qu'il puisse choisir un jeton pour le même sybmole
            return true;
        }
    }
    return false;
}

void Joueur::choixMerveilleParJoueur(Carte& c) { //fonction que le controleur devra appeler 8 fois à chaque choix de merveilles durant l'age 0
    merveilles[nbMerveilles] = &c;
    nbMerveilles++;
}

bool Joueur::deplacerMerveilleCite(Carte& m) { //construction d'une merveille
    /*on trouve la merveille dans notre liste de merveilles*/
    int indexASupp = -1;
    for (unsigned int i = 0; i < nbMerveilles; i++) {
        if (merveilles[i]->getNom() == m.getNom()) {
            indexASupp = i;
            break;
        }
    }

    /*on a trouve la merveille*/
    if (indexASupp != -1) {
        /*on ajoute la merveille à la cite*/ 
        /*Carte** newCite = new Carte * [nbCartesCite + 1];
        for (unsigned int i = 0; i < nbCartesCite; i++) {
            newCite[i] = cite[i];
        }
        newCite[nbCartesCite] = &m;
        delete[] cite;
        cite = newCite;*/

        ajout_carte_cite(m);
        /*on supprime la merveille de notre liste de merveilles*/
        for (int i = indexASupp; i < nbMerveilles - 1; i++) {
            merveilles[i] = merveilles[i + 1];
        }
        nbMerveilles--;
        return true;

    }
    else
    {
        // la merveille n'est pas dans le deck du joueur
        return false; 
    }
}

JetonsProgres* RecupJetonNom(string name, JetonsProgres** liste, int size) {
    for (size_t i = 0; i <size; i++) {
        if (liste[i]->getNom() == name) {
            return liste[i];
        }
    }
    return NULL;

}

void Joueur::choisirJetonProgres() {
    auto jetonsDispo = Controleur::getInstance().getEspaceDeJeu()->getPlateauScientifiquet().getListJetonsProgres();
    std::cout << "Voici la liste des jetons : \n";
    int taille = Controleur::getInstance().get_nb_jetons();
    if (taille < 1) {
        std::cout << "Il n y a plus de jetons dispos. \n";
        return;
    }
    for (int i = 0; i < taille; i++) {

        std::cout << jetonsDispo[i]->getNom() << std::endl;
    }
    
    
    string name;
    while (1) {
        std::cout << "Entrez le nom du jeton" << std::endl;
        if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
            if (Controleur::getInstance().getIaCompl() == 0) {
                name = jetonsDispo[rand() % taille]->getNom();
            }
        }
        else {
            cin >> name;
        }
        
        JetonsProgres* j = RecupJetonNom(name, jetonsDispo, taille);
        Controleur::getInstance().removeJetonsProgres(j);
        if (j != NULL) {
            activeJetonProgres(j);
            return;
        }
    }

}

void Joueur::activeJetonProgres(JetonsProgres* jetonChoisi) { //fonction qui ajoute un jeton progrès à la liste de jetons du joueur et applique ses effets ; à appeler quand le nb de symbole scient = 2 ; après l'appel de cette methode, faire attention à ne pas la rappeler pour le même symbole => repasser symbolesScient[i] à 1 ?

    /*à gerer en dehors de cette methode : choix du jeton dans la liste du plateau scientifique
    cout << "Entrez le nom du jeton choisi parmi ceux disponibles sur le plateau :"; //à remplacer par une boucle qui parcourt les jetons dispos sur le plateau et propose leurs noms
    cin >> nomJeton;
    //trouver le jeton à partir de son nom
    */

    /*on ajoute le jeton choisi à la liste de jetons du joueur*/
    /*JetonsProgres** newJetons = new JetonsProgres * [nbJetons + 1];
    for (unsigned int i = 0; i < nbJetons; i++) {
        newJetons[i] = jetons[i];
    }
    newJetons[nbJetons] = jetonChoisi;
    delete[] jetons;
    jetons = newJetons;*/
    jetons.push_back(jetonChoisi);
    nbJetons++;

    jetonChoisi->apply(*this);
}







void Joueur::majCommerce(Joueur& j2) { //le tableau est utilise lorsque le joueur n'a aucune unite de la ressource necessaire

    for (unsigned int i = 0; i < sizeRessources; i++) {
        if (commerce[i] != -1) {
            if (j2.ressources[i][0] == 0) { //l'adverse n'a pas cette ressource => on paie juste 2 pièces la ressource
                commerce[i] = 2;
            }
            else if (j2.ressources[i][0] != 0) {
                commerce[i] = 2 + j2.ressources[i][0];//l'adversaire a cette ressource => je paie la ressource 2 + la quantite de cette ressource qu'a mon adversaire
            }
        }
    }
}

int* Joueur::choisirRessourcesAReduire(Carte* carte) {
    int* coutDeConstruction = new int[5];
    std::vector<std::string> RessourceListe = { "bois", "argile", "pierre", "verre", "papyrus" };
    std::copy(carte->getCoutDeConstruction(), carte->getCoutDeConstruction() + 5, coutDeConstruction);

    std::cout << "Vous pouvez choisir 2 ressources a reduire pour la construction de " << carte->getNom() << "." << std::endl;

    for (int i = 0; i < 2; ++i) {

        std::string ressource;
        std::cout << "Choisissez la ressource à reduire (bois, argile, pierre, verre, papyrus): ";
        if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
            if (Controleur::getInstance().getIaCompl() == 0) {
                ressource = RessourceListe.at(rand() % RessourceListe.size());
            }
        }
        else {
            std::cin >> ressource;
        }
        

        if (ressource == "bois") {
            coutDeConstruction[0]--;
        } else if (ressource == "argile") {
            coutDeConstruction[1]--;
        } else if (ressource == "pierre") {
            coutDeConstruction[2]--;
        } else if (ressource == "verre") {
            coutDeConstruction[3]--;
        } else if (ressource == "papyrus") {
            coutDeConstruction[4]--;
        } else {
            std::cout << "Ressource invalide. Reessayez." << std::endl;
            --i;
        }
    }

    return coutDeConstruction;
}




// Modifie
int Joueur::calculCoutCommerce(Carte& c) {
    unsigned int coutTotal = 0;
    int cJauneComplexeBoisArgilePierre = 0; //nb fois ou la ressource est utiliser
    int cJauneComplexeVerrePapyrus = 0;
    int cMerveilleComplexeBoisArgilePierre = 0;
    int cMerveilleComplexeVerrePapyrus = 0;

    // RESSOURCE
    // chercher le cout de construction de la carte, ie list des ressours
    int* coutDeConstruction = c.getCoutDeConstruction();

    // Si reduction la construction coute 2 ressources en moins pour une merveilles ou carte bleu
    if ((ReducMerveille && c.getCouleur() == Couleur::Merveille) || (ReducBatBleu && c.getCouleur() == Couleur::Bleu)) {
        coutDeConstruction = choisirRessourcesAReduire(&c);


    }

    for (unsigned int i = 0; i < sizeRessources; i++) {
        int coutRessource = (coutDeConstruction)[i];
        if (coutRessource > 0) {


            int nbRessourceJoueurSimple = ressources[i][0];

            /*cas où la ressource est gratuite, soit car on assez de ressource simple correspondante, soit car on a une ou des ressources complexes qui nous permettent d'acheter*/

            if (nbRessourceJoueurSimple >= coutRessource) { continue; } //gratuit car j'ai cette ressource en quantite suffisante

            /*cas où on n'a pas cette ressource en quantite suffisante mais on en a quand même => pas de surcout*/

            else if (nbRessourceJoueurSimple > 0 || ressources[i][1] != 0) { // le joueur a pas assez de ressource mais a une ressource complexe
                int difference = coutRessource - nbRessourceJoueurSimple; //nb de ressources manquantes

                /*prise en compte des ressources complexes*/
                if (i == 0 || i == 1 || i == 2) { //si la ressource que je veux acheter est bois ou argile ou pierre
                    // tant qu'il y a des ressources complexes correspondantes et que la différence n'est pas nulle, enlever la différence
                    while ((ressources[i][1] - cJauneComplexeBoisArgilePierre) > 0 && (difference != 0))
                    {
                        cJauneComplexeBoisArgilePierre++;
                        difference--;
                    }
           
                }
                //idem pour ressources 3 et 4
                else if (i == 3 || i == 4) { //si la ressource que je veux acheter est verre ou papyrus
                    while ((ressources[i][1] - cJauneComplexeVerrePapyrus) > 0 && (difference != 0))
                    {
                        cJauneComplexeVerrePapyrus++;
                        difference--;
                    }

                }

                if (commerce[i] == -1) coutTotal += difference; // règle de commerce, 1 unite la ressource
                else coutTotal += 2 * difference;//je paie 2 par ressource manquante et aucun surcoût, peu importe le jeu adverse car j'ai dejà au moins une ressource necessaire

                //else coutTotal += 2 * difference;//je paie 2 par ressource manquante et aucun surcoût, peu importe le jeu adverse car j'ai dejà au moins une ressource necessaire
            }

            /*cas où je n'ai aucune ressource necessaire, le surcoût s'applique, on utilise le commerce */

            else if (nbRessourceJoueurSimple == 0 && ressources[i][1] == 0) {
                if (commerce[i] == -1) coutTotal += coutRessource;
                else coutTotal += coutRessource * commerce[i];
            }
        }
    }

    //On donne les pièces à l'adversaire lorsque l'effet Economie et actif
    if (this->getDonneCommerce() == 1) {
        int JoueurAd = this->getNumero() % 2 + 1;
        Joueur* Jad = Controleur::getInstance().getJoueur(JoueurAd);
        Jad->addPieces(coutTotal);
    }

    return coutTotal + c.getPrix();
}

void JetonsProgres::apply(Joueur& joueur) {
    for (size_t i = 0; i < nbEffet; i++) {
        effets[i]->apply(joueur);
    }
}

bool Joueur::construire2(Carte* carte) {
    // mise a jour des regles du commerce
    majCommerce(*Controleur::getInstance().getJoueurInactif());

    int cout_a_payer=0;
    if (not carte->scanChainage(*this)) { // si il n'y a pas de chainage il faut calculer le cout, retourn true si chainage
        cout_a_payer = calculCoutCommerce(*carte);
        std::cout << "Le cout que vous devez payer est de " << cout_a_payer << " pieces." << std::endl;
    }
    else { // si il y a un chainage et que le joueur a urbaniseme comme jetons, le joueur reçoit 4 pieces
            if (getUrbanisme()) {
                addPieces(4);
            }
    }
    
    if (cout_a_payer > pieces) {
        std::cout << "Vous ne pouvez pas construire cette carte." << endl;
        return false;
    }
    
    pieces -= cout_a_payer;

    //prise en compte du fait que Stratégie ne s'applique pas sur les merveilles
    size_t strategieInit = getStrategie();
    if (carte->getCouleur() == Couleur::Merveille) {
        SetStrategie(0);
    }

    carte->apply(*this);
    ajout_carte_cite(*carte);
    std::cout << "Carte " << carte->getNom() << " construite avec succes." << endl;
    SetStrategie(strategieInit);
    return true;
}


bool Joueur::construireSansApply(Carte* carte) {
    // mise a jour des regles du commerce
    majCommerce(*Controleur::getInstance().getJoueurInactif());

    int cout_a_payer = 0;
    if (not carte->scanChainage(*this)) { // si il n'y a pas de chainage il faut calculer le cout, retourn true si chainage
        cout_a_payer = calculCoutCommerce(*carte);
        std::cout << "Le cout que vous devez payer est de " << cout_a_payer << " pieces." << std::endl;
    }
    else { // si il y a un chainage et que le joueur a urbaniseme comme jetons, le joueur reçoit 4 pieces
        if (getUrbanisme()) {
            addPieces(4);
        }
    }

    if (cout_a_payer > pieces) {
        cout << "Vous ne pouvez pas construire cette carte." << endl;
        return false;
    }

    pieces -= cout_a_payer;

    //prise en compte du fait que Stratégie ne s'applique pas sur les merveilles
    size_t strategieInit = getStrategie();
    if (carte->getCouleur() == Couleur::Merveille) {
        SetStrategie(0);
    }

    //carte->apply(*this);
    ajout_carte_cite(*carte);
    cout << "Carte " << carte->getNom() << " construite avec succes." << endl;
    SetStrategie(strategieInit);
    return true;
}



bool Joueur::construireMerveille(Carte* carte) {
    // mise a jour des regles du commerce
    majCommerce(*Controleur::getInstance().getJoueurInactif());

    int cout_a_payer = 0;
    cout_a_payer = calculCoutCommerce(*carte);
    std::cout << "Le cout que vous devez payer est de " << cout_a_payer << " pieces." << std::endl;
    
    if (cout_a_payer > pieces) {
        std::cout << "Vous ne pouvez pas construire cette carte." << endl;
        return false;
    }

    pieces -= cout_a_payer;
    deplacerMerveilleCite(*carte);
    carte->apply(*this);
    std::cout << "Merveille " << carte->getNom() << " construite avec succes." << endl;
    return true;
}

/*
void Joueur::construire(std::string nom_carte) {
    Carte* carte = Controleur::getInstance().chercherCarte(nom_carte)->getCarte();
    if (carte == nullptr) {
        std::cout << "Carte " << nom_carte << " non trouvee." << std::endl;
        return;
    }
	//
    if (!carte->isAccessible()) {
        std::cout << "Carte " << nom_carte << " n'est pas accessible." << std::endl;
        return;
    }

    int coutCarte = getReduireCout(carte);

    if (coutCarte > this->getPieces()) {
        std::cout << "Carte " << nom_carte << " est trop chère." << std::endl;
        return;
    }

    int* coutDeConstruction = carte->getCoutDeConstruction();

    if ((ReducMerveille && carte->getCouleur() == Couleur::Merveille) ||
        (ReducBatBleu && carte->getCouleur() == Couleur::Bleu)) {
        coutDeConstruction = choisirRessourcesAReduire(carte);
    }

    if (!carte->scanChainage(*this) && !assez_ressource(coutDeConstruction)) {
        std::cout << "Joueur n'a pas assez de ressources pour construire " << nom_carte << "." << std::endl;
        delete[] coutDeConstruction;
        return;
    }

    carte->apply(*this);
    this->ajout_carte_cite(*carte, *this);
    carte->supprimerCarteArbre();

    delete[] coutDeConstruction;

    std::cout << "Carte " << nom_carte << " construite avec succès." << std::endl;
}
*/





JetonsProgres** InitialisationJetonProgres() {
    JetonsProgres** TableauJetons = new JetonsProgres* [10];

    JetonsProgres* Agriculture = new JetonsProgres("Agriculture", 2);
    AjoutPiece* ajout6pieces = new AjoutPiece(6);
    AjoutVictoire* ajout4pv = new AjoutVictoire(4);
    Agriculture->addEffect(ajout6pieces);
    Agriculture->addEffect(ajout4pv);
    TableauJetons[0] = Agriculture;

    JetonsProgres* Architecture = new JetonsProgres("Architecture", 1);
    ReductionNbRessourceConstruction* reducNbRes = new ReductionNbRessourceConstruction(Couleur::Merveille);
    Architecture->addEffect(reducNbRes);
    TableauJetons[1] = Architecture;

    JetonsProgres* Economie = new JetonsProgres("Economie", 1);
    RecupereCommerce* recupCom = new RecupereCommerce();
    Economie->addEffect(recupCom);
    TableauJetons[2] = Economie;

	JetonsProgres* Loi = new JetonsProgres("Loi", 1);
	AjoutSymboleScientifique* LoiSymboleScientifique = new AjoutSymboleScientifique("balance");
	Loi->addEffect(LoiSymboleScientifique);
	TableauJetons[3] = Loi;

    JetonsProgres* Maconnerie = new JetonsProgres("Maconnerie", 1);
    ReductionNbRessourceConstruction* reducMaconnerie = new ReductionNbRessourceConstruction(Couleur::Bleu);
    Maconnerie->addEffect(reducMaconnerie);
    TableauJetons[4] = Maconnerie;

    JetonsProgres* Mathematiques = new JetonsProgres("Mathematiques", 1);
    AjoutRegleComptagePV* ReglePVMathematiques = new AjoutRegleComptagePV(Couleur::Jeton, 3);
    Mathematiques->addEffect(ReglePVMathematiques);
    TableauJetons[5] = Mathematiques;

    JetonsProgres* Philosophie = new JetonsProgres("Philosophie", 1);
    AjoutVictoire* ajout7pv = new AjoutVictoire(7);
    Philosophie->addEffect(ajout7pv);
    TableauJetons[6] = Philosophie;

    JetonsProgres* Strategie = new JetonsProgres("Strategie", 1);
    AjoutBouclierStrategie* ajoutBouclier = new AjoutBouclierStrategie();
    Strategie->addEffect(ajoutBouclier);
    TableauJetons[7] = Strategie;

    JetonsProgres* Theologie = new JetonsProgres("Theologie", 1);
    AjoutRejouerMerveilles* rejouerMerveille = new AjoutRejouerMerveilles();
    Theologie->addEffect(rejouerMerveille);
    TableauJetons[8] = Theologie;

    JetonsProgres* Urbanisme = new JetonsProgres("Urbanisme", 2); //AjoutUrbanisme -> 4 pièces pas OK
    AjoutPiece* PieceUrbanisme = new AjoutPiece(6);
    AjoutUrbanisme * RegleUrbanisme = new AjoutUrbanisme();
    Urbanisme->addEffect(PieceUrbanisme);
    Urbanisme->addEffect(RegleUrbanisme);
    TableauJetons[9] = Urbanisme;

    return TableauJetons;



}
