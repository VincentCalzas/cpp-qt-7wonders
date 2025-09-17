#pragma once
#include <vector>
#include <cstdlib>
#include <ctime>
#include <random>
#include <queue>
#include <iostream> 
#include <algorithm> 
#include "Plateau.h"
#include "joueur.h"
#include "Controleur.h"
#include "Carte.h"
#include <ostream>


////////////////////////////
// PLATEAU CONFLIT
////////////////////////////

    // negatif = vers joueur 1, positif = vers joueur 2, mené
void PlateauConflit::avancer_PionJ2(size_t val) {
    // avancer pour J2, cad vers J1
    for (size_t i = 0; i < val; i++) {
        position -= 1;
        if ((position <= -1) && (memoirePositionJ1[0] == 0)) {
            // le joueur J1 perd 2 pièces 
            Controleur::getInstance().getJoueur2()->add_pvd(2);
            memoirePositionJ1[0] = 1;

        }
        else if ((position <= -3) && (memoirePositionJ1[1] == 0)) {
            // le joueur J1 perd 2 pièces 
            Joueur* joueur = Controleur::getInstance().getJoueur1();
            joueur->setPieces(std::max(joueur->getPieces() - 2, 0));
            Controleur::getInstance().getJoueur2()->add_pvd(5);
            memoirePositionJ1[1] = 1;

        }
        else if ((position <= -6) && (memoirePositionJ1[2] == 0)) {
            // le joueur J1 perd 5 pièces 
            Joueur* joueur = Controleur::getInstance().getJoueur1();
            joueur->setPieces(std::max(joueur->getPieces() - 5, 0));
            Controleur::getInstance().getJoueur2()->add_pvd(10);
            memoirePositionJ1[2] = 1;

        }
    }
}

void PlateauConflit::avancer_PionJ1(size_t val) {
    //avancer pour J1 cad vers J2
    for (size_t i = 0; i < val; i++) {
        position += 1;

        if ((position >= 3) && (memoirePositionJ2[0] == 0)) {
            Controleur::getInstance().getJoueur1()->add_pvd(2);

            memoirePositionJ2[0] = 1;
        }
        else if ((position >= 3) && (memoirePositionJ2[1] == 0)) {
            // le joueur J1 perd 2 pièces 
            Joueur* joueur = Controleur::getInstance().getJoueur2();
            joueur->setPieces(std::max(joueur->getPieces() - 2, 0));
            Controleur::getInstance().getJoueur1()->add_pvd(5);

            memoirePositionJ2[1] = 1;

        }
        else if ((position >= 6) && (memoirePositionJ2[2] == 0)) {
            // le joueur J1 perd 5 pièces 
            Joueur* joueur = Controleur::getInstance().getJoueur2();
            joueur->setPieces(std::max(joueur->getPieces() - 5, 0));
            Controleur::getInstance().getJoueur1()->add_pvd(10);
            memoirePositionJ2[2] = 1;

        }
    }
}

//////////////////////////
// DEFAUSSE
/////////////////////////

void Defausse::ajout_carte_defausse(Carte* c) {
    list_carteDefausse.push_back(c);

}

void Defausse::ajout_jetonsProgres_defausse(JetonsProgres* j) {
    list_jetonDefausse.push_back(j);
}


Carte* Defausse::suppression_carte_defausse(string nom) {
    int i = 0;
    for (auto carte = list_carteDefausse.begin(); carte != list_carteDefausse.end(); ++carte)
    {
        if ((*carte)->getNom() == nom) {
            list_carteDefausse.at(i) = *(list_carteDefausse.end()-1); 
            // point to list_cartDefausse[n]
            // The end() function points to the theoretical element that comes after the final element of the vector.
            list_carteDefausse.pop_back();
        }
        i++;
        return *carte;
    }
}


/////////////////////
// SCIENTIFIQUE
////////////////////

void PlateauScientifique::ajout_jetonsProgres(JetonsProgres* j) {
    list_jetonsProgres[nb_jetonsProgres] = j;
    nb_jetonsProgres++;
}
void PlateauScientifique::suppression_jetonsProgres(JetonsProgres* j) {
    for (int i = 0; i < nb_jetonsProgres; i++) {
        JetonsProgres* jeton = list_jetonsProgres[i];
        if (jeton == j) {
            list_jetonsProgres[i] = list_jetonsProgres[nb_jetonsProgres];
            list_jetonsProgres[nb_jetonsProgres] = nullptr;
            nb_jetonsProgres--;
            break;
        }
    }

}

void PlateauScientifique::init_jetonsProgres() {

    JetonsProgres** listJetons = InitialisationJetonProgres();
    //choose 5 randoms chips
    int n_max = 10;
    for (int i = 0; i < 5; i++) {
        //chooses a random integer
        int n = rand() % n_max;
        JetonsProgres* jetons = listJetons[n];
        listJetons[n] = listJetons[n_max - 1];
        listJetons[n_max - 1] = nullptr;
        n_max--;

        // place the chip on the scientific board
        ajout_jetonsProgres(jetons);


    }

    // the remaining chips are placed in the discard
    for (int i = 0; i < n_max; i++) {
        Controleur::getInstance().getEspaceDeJeu()->getDefausse().ajout_jetonsProgres_defausse(listJetons[i]);
        listJetons[i] = nullptr;
    }


}





//////////////////////////
// CARTE
/////////////////////////

// CONSTRUIRE /////////////


void PlateauCartes::construire_ageI() {
    Carte** list_ageI = Controleur::getInstance().getListBatimentAge1(); // récupère la liste de l'âge 1
    int i = 0;
    std::queue<Arbre*> file;
    std::vector<Carte*> last_cartes;


    racine11 = new Arbre(list_ageI[i++]);
    racine12 = new Arbre(list_ageI[i++]);
    racine11->setfrere_droit(racine12);

    file.push(racine11);
    file.push(racine12);

    int niveau = 1;
    int carte = 1;
    int compteur = 1;

    while (!file.empty() && carte < 15) {
        Arbre* parent = file.front();
        file.pop();

        if (compteur == 1) {
            Carte* gauche = list_ageI[i++];
            parent->setfils_gauche(new Arbre(gauche, nullptr, nullptr, parent->getprofondeur() + 1));
            file.push(parent->getfils_gauche());

          

            Carte* droit = list_ageI[i++];
            parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
            file.push(parent->getfils_droit());
            parent->getfils_gauche()->setfrere_droit(parent->getfils_droit());

            
        }
        else {
            parent->setfils_gauche(file.back());

            Carte* droit = list_ageI[i++];
            parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
            file.push(parent->getfils_droit());
            parent->getfils_gauche()->setfrere_droit(parent->getfils_droit());

        }

        if (niveau == 1 || niveau == 3 || niveau == 5) {
            Carte* c = parent->getCarte();
            c->setVisible();
        }
        //std::cout << carte << parent->getCarte()->getNom() << "[" << parent->getfils_gauche()->getCarte()->getNom() << "," << parent->getfils_droit()->getCarte()->getNom() << "]" << "         ";
        //compteur = (carte % nb_carte_row[niveau]);

        if (niveau == 4) {
            Arbre* a = parent->getfils_gauche();
            Carte* c = a->getCarte();
            c->setVisible();
            c->setAccessible();
            a->setfils_gauche(nullptr);
            a->setfils_droit(nullptr);

            if (carte == 14) {
                Arbre* a = parent->getfils_droit();
                Carte* c = parent->getfils_droit()->getCarte();
                c->setVisible();
                c->setAccessible();
                a->setfils_gauche(nullptr);
                a->setfils_droit(nullptr);
            }
        }
        carte++;
        if (carte == 3 || carte == 6 || carte == 10 || carte == 15) {
            /*std::cout << std::endl;
            std::cout << "    " << std::endl;*/
            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }
    }
}


// AFFICHER //////////
/*
void afficher_parent(Arbre* parent) {
   
    if ((parent->getfils_gauche() != nullptr) && (parent->getfils_gauche()->getCarte() != nullptr)) {
        std::cout << " [g:" << parent->getfils_gauche()->getCarte()->getNom() << "]";

    }
    if ((parent->getfils_droit() != nullptr) && (parent->getfils_droit()->getCarte() != nullptr)) {
        std::cout << " [d:" << parent->getfils_droit()->getCarte()->getNom() << "]";

    }
}
*/


void PlateauCartes::afficher_ageI() {
    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !
    const size_t fixed_length = 18;
    Carte* carte_parent;
    std::queue<Arbre*> file;

    file.push(get_racine11());
    file.push(get_racine12());

    int niveau = 1;
    int carte = 1;
    int compteur = 1;

    while (!file.empty() && carte < 21) {
        Arbre* parent = file.front();

        file.pop();


        if (compteur == 1) {
            file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
        }
        else {
            file.push(parent->getfils_droit());
        }

        // si l'arbre parent est leaf
        // passé la carte en  accessible
        carte_parent = parent->getCarte();

        if (carte_parent == nullptr) {
            
            //si la carte n'a rien print vide
            string str = "vide";
            
            std::cout << std::string(fixed_length/2- str.length()/2,' ');
            std::cout << str;
            std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
            
            //afficher_parent(parent);
            //std::cout << "         ";
        }
        else {
            if (carte_parent->isAccessible()) {
                //std::cout <<"**" << carte << "**" << carte_parent->getNom() << "[" << parent->getfils_gauche()->getCarte()->getNom() << "," << parent->getfils_droit()->getCarte()->getNom() << "]" << "         ";
                string str = "**" + carte_parent->getNom() + "**";
                //std::cout << "**" << carte_parent->getNom() << "**" ;
                
                if (str.length() < fixed_length) {
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                    std::cout << str;
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                }
                else {
                    std::cout << str;
                }

                //afficher_parent(parent);
                Controleur::getInstance().setListe_accessible(carte_parent);

            }
            
            else if (carte_parent->getVisible() == true)
            {
                string str = carte_parent->getNom();
                if (str.length() < fixed_length) {
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                    std::cout << str;
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                }
                else {
                    std::cout << str;
                }
                
                //std::cout << carte_parent->getNom();
                //afficher_parent(parent);
                //std::cout << "         ";
            }
            else {
                string str = "cache";
                if (str.length() < fixed_length) {
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                    std::cout << str;
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                }
                else {
                    std::cout << str;
                }
            }
        }
        carte++;
        /*if (niveau == 4) {
            last_arbres.push_back(parent->getfils_gauche());
            if (carte == 15) {
                last_arbres.push_back(parent->getfils_droit());
            }
        }*/

        if (carte == 3 || carte == 6 || carte == 10 || carte == 15) {
            std::cout << std::endl;
            std::cout << "       " << std::endl;
            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }

    }
}


void PlateauCartes::afficher_ageII() {
    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !
    Carte* carte_parent;
    const size_t fixed_length = 14;
    std::queue<Arbre*> file;

    file.push(get_racine21());
    file.push(get_racine22());
    file.push(get_racine23());
    file.push(get_racine24());
    file.push(get_racine25());
    file.push(get_racine26());
   

    int compteur = 1;
    int niveau = 1;
    int carte = 1;
    int end = 0;      

    while (!file.empty() && carte < 21) {
        Arbre* parent = file.front();

        file.pop();

        if (compteur == 1) {
            file.push(parent->getfils_droit());
        }
        else if (end == 1) {
            //nothing to push
        }
        else {
            file.push(parent->getfils_droit());
        }

     


        // si l'arbre parent est leaf
        // passé la carte en  accessible
        carte_parent = parent->getCarte();

        if (carte_parent == nullptr) {
            //si la carte n'a rien print vide
            string str = "vide";

            std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
            std::cout << str;
            std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');

            //afficher_parent(parent);
            std::cout << "         ";
        }
        else {
            if (carte_parent->isAccessible()) {
                
                string str = "**" + carte_parent->getNom() + "**";
                //std::cout << "**" << carte_parent->getNom() << "**" ;

                if (str.length() < fixed_length) {
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                    std::cout << str;
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                }
                else {
                    std::cout << str;
                }
                
                
                Controleur::getInstance().setListe_accessible(carte_parent);

            }
            else if (carte_parent->getVisible() == true)
            {
                string str = carte_parent->getNom();
                if (str.length() < fixed_length) {
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                    std::cout << str;
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                }
                else {
                    std::cout << str;
                }
            }
            else
            {
                string str = "cache";
                if (str.length() < fixed_length) {
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                    std::cout << str;
                    std::cout << std::string(fixed_length / 2 - str.length() / 2, ' ');
                }
                else {
                    std::cout << str;
                }
            }
        }

        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 7 || carte == 12 || carte == 16 || carte == 19) {
            std::cout << std::endl;
            std::cout << "    " << std::endl;
            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }
    }
}

void PlateauCartes::afficher_ageIII() {
    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !
    Carte* carte_parent;
    std::queue<Arbre*> file;

    file.push(get_racine31());
    file.push(get_racine32());


    int compteur = 1;
    int carte = 1;
    int end = 0;
    int etage = 1; // 1 = dessus
    int niveau = 1;


    while (!file.empty() && carte < 21) {

        Arbre* parent = file.front();
        file.pop();

        if (etage == 1) {
            if (compteur == 1) {
           
                file.push(parent->getfils_gauche());
                file.push(parent->getfils_droit());
            }
            else {
                file.push(parent->getfils_droit());
            }
        }
        else if (etage == 4) {
            if (end != 1) {
                file.push(parent->getfils_droit());
            }
        
        
        }
        else if (etage == 2)
        {
            switch (carte)
            {
            case 8:
            case 6: {
                file.push(parent->getfils_droit());
                break;
            }
         

            }
        }
        else if (etage == 3)
        {
            file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
            

        }

        carte_parent = parent->getCarte();

        if (carte_parent == nullptr) {
            //si la carte n'a rien print vide
            std::cout << "      Vide    ";
            //afficher_parent(parent);
            std::cout << "         ";
        }
        else {
            if (carte_parent->isAccessible()) {
                //std::cout <<"**" << carte << "**" << carte_parent->getNom() << "[" << parent->getfils_gauche()->getCarte()->getNom() << "," << parent->getfils_droit()->getCarte()->getNom() << "]" << "         ";
                std::cout << "**" << carte_parent->getNom() << "**";
                //afficher_parent(parent);
                std::cout << "         ";
                Controleur::getInstance().setListe_accessible(carte_parent);

            }
            else if (carte_parent->getVisible() == true)
            {
                std::cout << carte_parent->getNom();
                //afficher_parent(parent);
                std::cout << "         ";
            }
            else {
                std::cout << "cache";
            }
        }

        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 3 || carte == 6 || carte == 10 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
            std::cout << std::endl;
            std::cout << "    " << std::endl;

            if ((niveau == 3) || (niveau == 4) || (niveau == 5)) {
                etage++;
            }

        }
        else {
            compteur = 0;
        }

        }
   
}

/// ACTUALISER + AUTRE PARCOURS

bool PlateauCartes::isLeaf(Arbre* arbre) {
    if ((arbre->getfils_droit() == nullptr) && (arbre->getfils_gauche() == nullptr)) return true;
    if ((arbre->getfils_droit() == nullptr) && (arbre->getfils_gauche() != nullptr) && (arbre->getfils_gauche()->getCarte() == nullptr)) return true;
    if ((arbre->getfils_droit() != nullptr) && (arbre->getfils_droit()->getCarte() == nullptr) && (arbre->getfils_gauche() == nullptr) ) return true;

    if ((arbre->getfils_droit() != nullptr) && (arbre->getfils_droit()->getCarte() == nullptr) && (arbre->getfils_gauche() != nullptr) && (arbre->getfils_gauche()->getCarte() == nullptr)) return true;
    return false;
}

void PlateauCartes::actualiser(Arbre* parent) {
    if (isLeaf(parent)) {
        if (parent->getCarte() != nullptr) {
            parent->getCarte()->setAccessible();
            parent->getCarte()->setVisible();
        }
    }
}
void PlateauCartes::actualiser_ageI() {
    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !

    Carte* carte_parent;
    std::queue<Arbre*> file;

    file.push(get_racine11());
    file.push(get_racine12());

    int niveau = 1;
    int carte = 1;
    int compteur = 1;

    while (!file.empty() && carte < 21) {
        Arbre* parent = file.front();
        file.pop();
       

        if (compteur == 1) {
            file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
        }
        else {
            file.push(parent->getfils_droit());
        }

      
        actualiser(parent);
        
        carte++;
        if (carte == 3 || carte == 6 || carte == 10 || carte == 15) {

            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }

    }
}

void PlateauCartes::actualiser_ageII() {
    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !

    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !
    Carte* carte_parent;
    std::queue<Arbre*> file;

    file.push(get_racine21());
    file.push(get_racine22());
    file.push(get_racine23());
    file.push(get_racine24());
    file.push(get_racine25());
    file.push(get_racine26());


    int compteur = 1;
    int niveau = 1;
    int carte = 1;
    int end = 0;

    while (!file.empty() && carte < 21) {
        Arbre* parent = file.front();

        file.pop();

        if (compteur == 1) {
            file.push(parent->getfils_droit());
        }
        else if (end == 1) {
            //nothing to push
        }
        else {
            file.push(parent->getfils_droit());
        }


        actualiser(parent);


        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 7 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }
    }
}

void PlateauCartes::actualiser_ageIII() {
    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !

    Carte* carte_parent;
    std::queue<Arbre*> file;

    file.push(get_racine31());
    file.push(get_racine32());


    int compteur = 1;
    int carte = 1;
    int end = 0;
    int etage = 1; // 1 = dessus
    int niveau = 1;


    while (!file.empty() && carte < 21) {

        Arbre* parent = file.front();
        file.pop();

        if (etage == 1) {
            if (compteur == 1) {

                file.push(parent->getfils_gauche());
                file.push(parent->getfils_droit());
            }
            else {
                file.push(parent->getfils_droit());
            }
        }
        else if (etage == 4) {
            if (end != 1) {
                file.push(parent->getfils_droit());
            }
        }
        else if (etage == 2)
        {
            switch (carte)
            {
            case 8:
            case 6: {
                file.push(parent->getfils_droit());
                break;
            }
            }
        }
        else if (etage == 3)
        {
            file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
        }


        actualiser(parent);

        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 3 || carte == 6 || carte == 10 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
            if ((niveau == 3) || (niveau == 4) || (niveau == 5)) {
                etage++;
            }
        }
        else {
            compteur = 0;
        }
    }
}
std::vector<Carte*> PlateauCartes::parcoursArbre() {

    Carte** list_ageI = Controleur::getInstance().getListBatimentAge1(); // récupère la liste de l'âge 1
    Carte* carte_parent;

    std::queue<Arbre*> file;
    std::vector<Carte*> last_cartes;
    std::vector<Carte*> cartes_accessible;


    file.push(get_racine11());
    file.push(get_racine12());

    int niveau = 1;
    int carte = 1;
    int compteur = 1;

    while (!file.empty() && carte < 15) {
        Arbre* parent = file.front();
        file.pop();

        if (not isLeaf(parent)) {
            if (file.back() != parent->getfils_gauche()) file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
        }
       

        carte_parent = parent->getCarte();
        if (carte_parent != nullptr) {
            //std::cout << carte_parent->getNom() << std::endl;
            //if (carte_parent->isAccessible()) cartes_accessible.push_back(carte_parent);
        }


        carte++;
       
        if (carte == 3 || carte == 6 || carte == 10 || carte == 15) {

            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }
    }
    return cartes_accessible;
}



std::vector<Carte*> PlateauCartes::getAccessible_ageI() {
    Carte** list_ageI = Controleur::getInstance().getListBatimentAge1(); // récupère la liste de l'âge 1
    Carte* carte_parent;

    std::queue<Arbre*> file;
    std::vector<Carte*> last_cartes;
    std::vector<Carte*> cartes_accessible;


    file.push(get_racine11());
    file.push(get_racine12());

    int niveau = 1;
    int carte = 1;
    int compteur = 1;

    while (!file.empty() && carte < 20) {
        Arbre* parent = file.front();
        file.pop();

        if (not isLeaf(parent)) {
            if (file.back() != parent->getfils_gauche()) file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
        }


        carte_parent = parent->getCarte();
        if (carte_parent != nullptr) {
            std::cout << carte_parent->getNom() << std::endl;
            if (carte_parent->isAccessible()) cartes_accessible.push_back(carte_parent);
        }


        carte++;

        if (carte == 3 || carte == 6 || carte == 10 || carte == 15) {

            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }
    }
    return cartes_accessible;
}


// RECHERCHER ARBRE

Arbre* PlateauCartes::getArbre_ageI(std::string nom) {
    Carte** list_ageI = Controleur::getInstance().getListBatimentAge1(); // récupère la liste de l'âge 1
    Carte* carte_parent;

    Carte* carte_trouve = nullptr;

    std::queue<Arbre*> file;


    file.push(get_racine11());
    file.push(get_racine12());

       

    int niveau = 1;
    int carte = 1;
    int compteur = 1;
    while (!file.empty() && carte < 21) {
        Arbre* parent = file.front();
        file.pop();

        if (parent->getfils_gauche() != nullptr || parent->getfils_droit() != nullptr) {
            if (file.back() != parent->getfils_gauche()) file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
        }


        carte_parent = parent->getCarte();

        if (carte_parent != nullptr) {
            
           
            //std::cout << carte_parent->getNom() << std::endl;
            if (carte_parent->getNom() == nom) {
                return parent;
            }
                
        }
        if (carte_parent != nullptr) {
            std::cout << carte_parent->getNom() << "\n";
        }
        

        carte++;

 
    }
    
    return nullptr;
}

Arbre* PlateauCartes::getArbre_ageII(std::string nom) {
    Carte* carte_trouve = nullptr;

    // ! il faudra ajouter le fait que getCarte peut ne rien retourner !
    Carte* carte_parent;
    std::queue<Arbre*> file;

    file.push(get_racine21());
    file.push(get_racine22());
    file.push(get_racine23());
    file.push(get_racine24());
    file.push(get_racine25());
    file.push(get_racine26());


    int compteur = 1;
    int niveau = 1;
    int carte = 1;
    int end = 0;
    
    while (!file.empty() && carte < 21) {
        Arbre* parent = file.front();

        file.pop();

        if (compteur == 1) {
            file.push(parent->getfils_droit());
        }
        else if (end == 1) {
            //nothing to push
        }
        else {
            file.push(parent->getfils_droit());
        }


        carte_parent = parent->getCarte();
        if (carte_parent != nullptr) {
            if (carte_parent->getNom() == nom) return parent;
        }
        if (carte_parent != nullptr) {
            std::cout << carte_parent->getNom() << std::endl;
        }


        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 7 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }
    }
    


    return nullptr;
}

Arbre* PlateauCartes::getArbre_ageIII(std::string nom) {

    Carte* carte_trouve = nullptr;

    Carte* carte_parent;
    std::queue<Arbre*> file;

    file.push(get_racine31());
    file.push(get_racine32());


    int compteur = 1;
    int carte = 1;
    int end = 0;
    int etage = 1; // 1 = dessus
    int niveau = 1;


    while (!file.empty() && carte < 21) {

        Arbre* parent = file.front();
        file.pop();

        if (etage == 1) {
            if (compteur == 1) {

                file.push(parent->getfils_gauche());
                file.push(parent->getfils_droit());
            }
            else {
                file.push(parent->getfils_droit());
            }
        }
        else if (etage == 4) {
            if (end != 1) {
                file.push(parent->getfils_droit());
            }
        }
        else if (etage == 2)
        {
            switch (carte)
            {
            case 8:
            case 6: {
                file.push(parent->getfils_droit());
                break;
            }
            }
        }
        else if (etage == 3)
        {
            file.push(parent->getfils_gauche());
            file.push(parent->getfils_droit());
        }


        carte_parent = parent->getCarte();
        if (carte_parent != nullptr) {
            if (carte_parent->getNom() == nom) return parent;
        }


        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 3 || carte == 6 || carte == 10 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
            if ((niveau == 3) || (niveau == 4) || (niveau == 5)) {
                etage++;
            }
        }
        else {
            compteur = 0;
        }
    }
    return nullptr;
}


// FONCTION APPELS ////////




void PlateauCartes::construire_ageII() {
    Carte** list_ageII = Controleur::getInstance().getListBatimentAge2(); // récupère la liste de l'âge 2
    
    int i = 0;
    std::queue<Arbre*> file;

    racine21 = new Arbre(list_ageII[i++]);
    racine22 = new Arbre(list_ageII[i++]);
    racine23 = new Arbre(list_ageII[i++]);
    racine24 = new Arbre(list_ageII[i++]);
    racine25 = new Arbre(list_ageII[i++]);
    racine26 = new Arbre(list_ageII[i++]);

    file.push(racine21);
    file.push(racine22);
    file.push(racine23);
    file.push(racine24);
    file.push(racine25);
    file.push(racine26);

    int niveau = 1;
    int compteur = 1;
    int carte = 1;
    int end = 0;

    int last_card_2ndlastrow = 19;

    while (!file.empty() && carte < last_card_2ndlastrow) {
        Arbre* parent = file.front();
        std::cout << parent->getCarte()->getNom() << std::endl;

        file.pop();

        if (compteur == 1) {
            //Carte* gauche = list_ageII[i++];
            parent->setfils_gauche(nullptr);

            

            Carte* droit = list_ageII[i++];
            parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
            file.push(parent->getfils_droit());
        }
        else if ( end == 1) {
            parent->setfils_gauche(file.back());
            parent->setfils_droit(nullptr);

        }
        else {
            parent->setfils_gauche(file.back());
            Carte* droit = list_ageII[i++];
            parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
            file.push(parent->getfils_droit());
        }

        if (niveau %2 == 1) {
            Carte* c = parent->getCarte();
            c->setVisible();
        }

        if (niveau == 4) {
            Arbre* a = parent->getfils_gauche();
            if (a != nullptr)
            {
                Carte* c = a->getCarte();
                c->setVisible();
                c->setAccessible();
                a->setfils_gauche(nullptr);
                a->setfils_droit(nullptr);
            }
        }
        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 7 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;
        }
        else {
            compteur = 0;
        }
    }
}



void PlateauCartes::construire_ageIII() {
    Carte** list_ageIII = Controleur::getInstance().getListBatimentAge3(); // récupère la liste de l'âge 2

    int i = 0;
    std::queue<Arbre*> file;

    racine31 = new Arbre(list_ageIII[i]);
    racine32 = new Arbre(list_ageIII[i++]);

    file.push(racine31);
    file.push(racine32);

    int niveau = 1;
    int compteur = 1;
    int carte = 1;
    int end = 0;
    int etage = 1; // 1 = dessus

    int last_card_2ndlastrow = 19;

    while (!file.empty() && carte < last_card_2ndlastrow) {

        Arbre* parent = file.front();
        file.pop();

        if (etage == 1) {
            if (compteur == 1) {
                Carte* gauche = list_ageIII[i++];
                parent->setfils_gauche(new Arbre(gauche, nullptr, nullptr, parent->getprofondeur() + 1));
                file.push(parent->getfils_gauche());

                Carte* droit = list_ageIII[i++];
                parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
                file.push(parent->getfils_droit());
                parent->getfils_gauche()->setfrere_droit(parent->getfils_droit());

            }
            else {
                parent->setfils_gauche(file.back());
                Carte* droit = list_ageIII[i++];
                parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
                file.push(parent->getfils_droit());
                parent->getfils_gauche()->setfrere_droit(parent->getfils_droit());

            }
        }
        else if (etage == 4) {
            if (compteur == 1) {

                parent->setfils_gauche(nullptr);

                Carte* droit = list_ageIII[i++];
                parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
                file.push(parent->getfils_droit());

            }
            else if (end == 1) {
                parent->setfils_gauche(file.back());
                parent->setfils_droit(nullptr);

            }
            else {
                parent->setfils_gauche(file.back());
                Carte* droit = list_ageIII[i++];
                parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
                file.push(parent->getfils_droit());
            }
        }
        else if (etage == 2)
        {
            switch (carte)
            {
            case 8:
            case 6: {
                parent->setfils_gauche(nullptr);
                Carte* droit = list_ageIII[i++];
                parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
                file.push(parent->getfils_droit());
                break;
            }
            case 9:
            case 7: {
                parent->setfils_droit(file.back());
                parent->setfils_gauche(nullptr);
                break;
            }
            }
        }
        else if (etage == 3)
        {
            
            Carte* gauche = list_ageIII[i++];
            parent->setfils_gauche(new Arbre(gauche, nullptr, nullptr, parent->getprofondeur() + 1));
            file.push(parent->getfils_gauche());

            Carte* droit = list_ageIII[i++];
            parent->setfils_droit(new Arbre(droit, nullptr, nullptr, parent->getprofondeur() + 1));
            file.push(parent->getfils_droit());
                     
        }

        if (niveau % 2 == 1) {
            Carte* c = parent->getCarte();
            c->setVisible();
        }

        if (niveau == 6) {
            Arbre* a = parent->getfils_gauche();
            if (a != nullptr) {
                Carte* c = a->getCarte();
                c->setVisible();
                c->setAccessible();
                a->setfils_gauche(nullptr);
                a->setfils_droit(nullptr);
            }
            
           
        }

        carte++;

        if (carte == 6 || carte == 11 || carte == 15 || carte == 18) {
            end = 1;
        }
        else
        {
            end = 0;
        }

        if (carte == 3 || carte == 6 || carte == 10 || carte == 12 || carte == 16 || carte == 19) {
            niveau++;
            compteur = 1;

            if ((niveau == 3) || (niveau == 4) || (niveau == 5)) {
                etage++;
            }

        }
        else {
            compteur = 0;
        }
    }
}   


void PlateauCartes::construire_age() {
    int age = Controleur::getInstance().getAge();
    switch (age)
    {
    case 1: {
        construire_ageI();
        break;
    }
    case 2: {
        construire_ageII();
        break;
    }
    case 3: {
        construire_ageIII();
        break;
    }

    }
}

void PlateauCartes::afficher_age()
{
    int age = Controleur::getInstance().getAge();
    switch (age)
    {
    case 1: {
        afficher_ageI();
        break;
    }
    case 2: {
        afficher_ageII();
        break;
    }
    case 3: {
        afficher_ageIII();
        break;
    }

    }
}
void PlateauCartes::actualiser_age() {
    int age = Controleur::getInstance().getAge();
    switch (age)
    {
    case 1: {
        actualiser_ageI();
        break;
    }
    case 2: {
        actualiser_ageII();
        break;
    }
    case 3: {
        actualiser_ageIII();
        break;
    }

    }
}


std::vector<Carte*> PlateauCartes::getAccessible_age() {
    int age = Controleur::getInstance().getAge();
    std::vector<Carte*> accessibles;
    switch (age)
    {
    case 1: {
        accessibles = getAccessible_ageI();
        break;
    }
    case 2: {
        //construire_ageII();
        break;
    }
    case 3: {
        //construire_ageIII();
        break;
    }

    }
    return accessibles;
}

Arbre* PlateauCartes::getArbre(std::string nom_carte) {

    int age = Controleur::getInstance().getAge();
    Arbre* accessibles = nullptr;
    switch (age)
    {
    case 1: {
        accessibles = getArbre_ageI(nom_carte);
        break;
    }
    case 2: {
        accessibles = getArbre_ageII(nom_carte);
        break;
    }
    case 3: {
        accessibles = getArbre_ageIII(nom_carte);
        break;
    }
    }
    return accessibles;
}
