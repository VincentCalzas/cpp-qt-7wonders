#pragma once
#include "effet.h"
#include "joueur.h"
#include <typeinfo>
#include "Controleur.h"
#include "Carte.h"
#include "Plateau.h"
#include "main.h"



//Cite en attribut private donc marche pas pour compterCarteJoueur

//int indice_ressource(Ressource const& r) {
//	if (r == Ressource::Bois) {
//		return 0;
//	}
//	else if (r == Ressource::Argile) {
//		return 1;
//	}
//	else if (r == Ressource::Pierre) {
//		return 2;
//	}
//	else if (r == Ressource::Verre) {
//		return 3;
//	}
//	else if (r == Ressource::Papyrus) {
//		return 4;
//	}
//	else {
//		return -1;
//	}
//}
//
//int indice_symbole_s(const string nom) {
//	if (nom == "globe") {
//		return 0;
//	}
//	else if (nom == "balance") {
//		return 1;
//	}
//	else if (nom == "cadran") {
//		return 2;
//	}
//	else if (nom == "mortier") {
//		return 3;
//	}
//	else if (nom == "charpente") {
//		return 4;
//	}
//	else if (nom == "plume") {
//		return 5;
//	}
//	else if (nom == "roue") {
//		return 6;
//	}
//	else {
//		return -1;
//	}
//}

string nom_jeton(size_t index) {
	switch (index) {
	case 0:
		return "Agriculture";
	case 1:
		return "Architecture";
	case 2:
		return "Economie";
	case 3:
		return "Loi";
	case 4:
		return "Maconnerie";
	case 5:
		return "Mathematiques";
	case 6:
		return "Philosophie";
	case 7:
		return "Strategie";
	case 8:
		return "Theologie";
	case 9:
		return "Urbanisme";
	default:
		return "Out range";
	}
}


//void JetonsProgres::apply(Joueur& joueur) {
//	for (size_t i = 0; i < nbEffet; i++) {
//		effets[i]->apply(joueur);
//	}
//}

//void Carte::apply(Joueur& joueur) {
//	for (size_t i = 0; i < nbEffet; i++) {
//		effets[i]->apply(joueur);
//	}
//}

int compterCarteJoueur(Joueur &j, Couleur batiment) {
    if (batiment == Couleur::MarronETGrise) {
        return compterCarteJoueur(j, Couleur::Grise) + compterCarteJoueur(j, Couleur::Marron);
    }
    if (batiment == Couleur::Jeton) return j.getNbJeton(); // pas implementee dans class joueur
    if (batiment == Couleur::Piece) return j.getPieces();

    else {
        int compteur = 0;
        for (size_t i = 0; i < j.getNbCartes(); i++) {
            if (j.getCite()[i]->getCouleur() == batiment) compteur++;

        }
        return compteur;
    }

    throw("Erreur Comptage Carte Joueur");
    return -1;

}



void ReductionNbRessourceConstruction::apply(Joueur& joueur) {

    if (carte == Couleur::Merveille) joueur.SetReducMerveille(true); // Il faut rajouter l'attribut dans la classe joueur
    else {
        if (carte == Couleur::Bleu) joueur.SetReducBatBleu(true); // Il faut rajouter l'attribut dans la classe joueur
        else throw("Erreur lors de l'activation de l'effet reduction cout construction");
    }
    return;
}


void RecupereCommerce::apply(Joueur& joueur) {
    // Pour cette fonction on va enfaite chercher le joueur ennemi de celui qui construit la classe, et lui
    // donner l'attribut "DonneCommerce". Cela permet d'implementer le don de ressource au niveau du joueur
    // ennemi.
    Joueur* joueurEnnemi = Controleur::getInstance().getJoueurInactif();

    joueurEnnemi->SetDonneCommerce(true); // Il faut rajouter l'attribut dans la classe joueur

    return;

}

void AjoutRegleComptagePV::apply(Joueur& joueur) {

    // Selon la carte on change l'attribut correspondant chez le joueur actif
    //  pour changer la règle de fin de jeu

    if (carte == Couleur::Merveille) joueur.SetReglePVMerveille(true);
    if (carte == Couleur::Jeton) joueur.SetReglePVJeton(true);
    if (carte == Couleur::Piece) joueur.SetReglePVPiece(true);
    if (carte == Couleur::MarronETGrise) joueur.SetReglePVMarronETGrise(true);
    if (carte == Couleur::Bleu) joueur.SetReglePVBleu(true);
    if (carte == Couleur::Jaune) joueur.SetReglePVJaune(true);
    if (carte == Couleur::Rouge) joueur.SetReglePVRouge(true);
    if (carte == Couleur::Vert) joueur.SetReglePVVert(true);
    //else throw("Erreur Effet changement regle comptage PV");

}

void AjoutBouclierStrategie::apply(Joueur& joueur) {

    joueur.SetStrategie(1); // Ajout d'attribut dans joueur

    return;
}

//vecteur..
void AjoutRejouerMerveilles::apply(Joueur& joueur) {

    Rejouer test = Rejouer();
    Rejouer* pointeurTest = &test;

    for (size_t i = 0; i < joueur.getnbMerveilles(); i++) {
        Carte** merveilles = joueur.getMerveilles();
        bool boolean = true;
        Carte* merveille = merveilles[i];
        //for (size_t j = 0; j < 5; j++) { // j<5 on considère qu'une carte a au max 5 effets. Depende de taille tableau
        //    if (merveille->getEffets()[j] != NULL and typeid(merveille->getEffets()[j]) == typeid(pointeurTest))  boolean = false; //Il Faut passer merveilles en Friend de AJoutRejouerMerveille //Pas sur que ça marche //à modifier

        //}
        //vérifier que la merveille n'a pas déjà l'effet rejouer
        for (size_t j = 0; j < merveille->getNbEffets(); j++) {
            Effet* effet = merveille->getEffets()[j];
            if (effet->getNom() == "Rejouer") {
                boolean = false;
            }
        }
        if (boolean) {
            merveille->addEffect(new Rejouer()); 

        }

    }
    return;
}

void AjoutUrbanisme::apply(Joueur& joueur) {

    joueur.SetUrbanisme(true); // Ajout d'attribut dans joueur
    return;

}


void AjoutRessourceComplexe::apply(Joueur& joueur) {

    if (nomRessource == Ressource::Bois) {
        joueur.SetRessources(0, 1, 1);
        joueur.SetRessources(1, 1, 1);
        joueur.SetRessources(2, 1, 1);

    }
    if (nomRessource == Ressource::Verre) {
        joueur.SetRessources(3, 1, 1);
        joueur.SetRessources(4, 1, 1);
    }
    return;
}

void AjoutPieceParBatimentJoueurActif::apply(Joueur& joueur) {

    // Valide que pour merveille, grise, marron, jaune, rouge
    if ((nomBatiment == Couleur::Merveille) or (nomBatiment == Couleur::Grise) or (nomBatiment == Couleur::Marron) or (nomBatiment == Couleur::Jaune) or (nomBatiment == Couleur::Rouge)) {
        joueur.setPieces(joueur.getPieces() + (nbpiece * compterCarteJoueur(joueur, nomBatiment))); //Pas la bonne syntaxe ET Je comprends pas pourquoi la fonction marche pas
    }

    else throw("Erreur Effet ajout piece par batiment du joueur actif");
    return;
}


void AjoutPVParBatimentJoueurCiteMax::apply(Joueur& joueur) {

    // Valide que pour  griseETmarron, jaune, bleu, rouge, vert
    if ((nomBatiment == Couleur::MarronETGrise) or (nomBatiment == Couleur::Jaune) or (nomBatiment == Couleur::Bleu) or (nomBatiment == Couleur::Vert) or (nomBatiment == Couleur::Rouge)) {
        Joueur* joueur1 = Controleur::getInstance().getJoueur1();
        Joueur* joueur2 = Controleur::getInstance().getJoueur2();


        int nbjoueur1 = 0, nbjoueur2 = 0;
        nbjoueur1 = compterCarteJoueur(*joueur1, nomBatiment); //Pas la bonne methode pour obtenir les joueurs

        nbjoueur2 = compterCarteJoueur(*joueur2, nomBatiment);

        if (nbjoueur1 < nbjoueur2) {
            joueur.add_pvd(nbPV * nbjoueur2);
            return;
        }
        else joueur.add_pvd(nbPV * nbjoueur1);
        return;
    }

    throw("Erreur Effet Ajout Piece Batiment Cite Max");
    return;
   
}

void AjoutPVParBatimentJoueurRicheMax::apply(Joueur& joueur) {
    // Valide que pour  griseETmarron, jaune, bleu, rouge, vert
        Joueur* joueur1 = Controleur::getInstance().getJoueur1();
        Joueur* joueur2 = Controleur::getInstance().getJoueur2();


        int nbjoueur1 = 0, nbjoueur2 = 0;
        nbjoueur1 = joueur1->getPieces();
        nbjoueur2 = joueur2->getPieces();

        if (nbjoueur1 < nbjoueur2) {
            joueur.add_pvd((joueur.getPieces() / 3) * nbPV);
            return;
        }
        else joueur.add_pvd((joueur.getPieces() / 3) * nbPV);
        return;
    

}

void AjoutPVparJetons::apply(Joueur& joueur) {

    joueur.add_pvd(joueur.getNbJeton() * nbPV);
}


void AjoutPieceParBatimentCiteMax::apply(Joueur& joueur) {
    // Valide que pour  griseETmarron, jaune, bleu, rouge, vert
    if ((nomBatiment == Couleur::MarronETGrise) or (nomBatiment == Couleur::Jaune) or (nomBatiment == Couleur::Bleu) or (nomBatiment == Couleur::Vert) or (nomBatiment == Couleur::Rouge)) {
        Joueur *joueur1 = Controleur::getInstance().getJoueur1();
        Joueur *joueur2 = Controleur::getInstance().getJoueur2();


        int nbjoueur1 = 0, nbjoueur2 = 0;
        nbjoueur1 = compterCarteJoueur(*joueur1, nomBatiment); //Pas la bonne methode pour obtenir les joueurs

        nbjoueur2 = compterCarteJoueur(*joueur2, nomBatiment);

        if (nbjoueur1 < nbjoueur2) {
            joueur.setPieces(joueur.getPieces() + (nbpiece * nbjoueur2));
            return;
        }
        else joueur.setPieces(joueur.getPieces() + (nbpiece * nbjoueur1));
        return;
    }

    throw("Erreur Effet Ajout Piece Batiment Cite Max");
    return;


}




void AjoutRessource::apply(Joueur& joueur) {
    int index_ressource = indice_ressource(nom);
    //joueur.get_ressource()[index_ressource][0] += quantite;
    joueur.SetRessources(index_ressource, 0, quantite);
}

void AjoutVictoire::apply(Joueur& joueur) {
    joueur.set_pdv(point_de_victoire);
}

void AjoutSymboleScientifique::apply(Joueur& joueur) {
    //int index_symbole = indice_symbole_s(nom_symbole);
    joueur.addSymboleScient(nom_symbole);
    if (joueur.verif_nb_symbole_scient()) {
        cout << "Victoire scientifique du joueur " << joueur.getNumero() << "\n";
        //TODO : fin du jeu ==> qui appeler ?
        return;
    }
    if (joueur.verif_tirage_jeton()) {
        cout << "Vous avez 2 fois le même symbole scientifique ! Choisissez un jeton progrès !\n";
        joueur.choisirJetonProgres();
        return;
    }
    return;
}

size_t est_dans(std::vector<int> tab, int val) {
    for (int i = 0; i < tab.size(); i++) {
        if (tab[i] == val) return 1;
    }
    return 0;
}

void TirageJetonSpecial::apply(Joueur& joueur) {
    std::vector<JetonsProgres*> liste_jeton_defauss = Controleur::getInstance().getDefausseJetonsProgres();//tableau de 5 jeton (ceux mis de cote)
    size_t res;
    int r;
    int index_sauv = 0;

    std::vector<int> index_aleatoire;
    int nb_jetonsDispo = liste_jeton_defauss.size();
    int max_jetonsTirage = std::min(3, nb_jetonsDispo);

    // si il y a encore des jetons de disponibles
    if (nb_jetonsDispo != 0){

        std::cout << "Voici la liste des jetons disponibles :\n";
        while (index_sauv < max_jetonsTirage) {
            r = rand() % (nb_jetonsDispo -1);
            if (!est_dans(index_aleatoire, r)) {
                index_aleatoire.push_back(r);
                std::cout << r << ". " << liste_jeton_defauss[r]->getNom() << "\n";
                index_sauv++;
            }
        }
        do {
            std::cout << "Veuillez indiquer le numero du jeton que vous voulez prendre : ";
            if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
                if (Controleur::getInstance().getIaCompl() == 0) {
                    res = index_aleatoire[rand() % index_aleatoire.size()];
                }
            }
            else {
                std::cin >> res;
                // Vider le buffer d'entrée
                if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
                    // Vider le buffer d'entrée
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
            
        } while (!est_dans(index_aleatoire, res));

        //activer les effets du jetons et l'ajouter à la liste des jetons du joueur
        joueur.activeJetonProgres(liste_jeton_defauss[res]);//activer le jeton progrès => pas fait...

        //enlever le jetons progres choisis
        Controleur::getInstance().removeJetonsProgresDefausse(liste_jeton_defauss[res]);
    }
    else
    {
        std::cout << "Plus de jetons disponibles" << std::endl;
    }
}

void TirageCarteDefaussee::apply(Joueur& joueur) {
    std::vector<Carte*> liste_carte_defauss = Controleur::getInstance().getEspaceDeJeu()->getDefausse().getCartes();
    size_t res;

    // si il y a des cartes deffaussees
    if (liste_carte_defauss.size() != 0){
        std::cout << "Voici la liste des cartes supprimes : \n";
        for (size_t i = 0; i < liste_carte_defauss.size(); i++) {
            if (liste_carte_defauss[i] != nullptr) {//tableau de pointeur vers cartes de toutes les cartes
                std::cout << i << ". " << liste_carte_defauss[i]->getNom() << "\n";
            }
        }
        do {
            std::cout << "Veuillez indiquer le numero de la carte que vous voulez prendre : ";
            if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
                if (Controleur::getInstance().getIaCompl() == 0) {
                    res = rand() % liste_carte_defauss.size();
                }
            }
            else {
                std::cin >> res;
                // Vider le buffer d'entrée
                if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
                    // Vider le buffer d'entrée
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
        } while (liste_carte_defauss[res] != nullptr);
        // ajouter la carte à la cite du joueur gratuitement
        joueur.ajout_carte_cite_venant_de_defausse(*liste_carte_defauss[res]);

        //enlever la carte de la défausse
        Controleur::getInstance().getEspaceDeJeu()->getDefausse().suppression_carte_defausse(liste_carte_defauss[res]->getNom());


    }
    else {
        std::cout << "Il n'y a pas de cartes dans la defausse " << std::endl;
    }

}

void Combat::apply(Joueur& joueur) {
    PlateauConflit& plateau = Controleur::getInstance().getEspaceDeJeu()->getPlateauConflit();
    if (joueur.getNumero() == 1) {
        plateau.avancer_PionJ1(bouclier + joueur.getStrategie());//dans la méthode (position = +/- val) coder les conséquences du déplacement (perte_piece,gain_pdv,check_victoire,suppression_jeton,memoire)
    }
    else if (joueur.getNumero() == 2) {
        plateau.avancer_PionJ2(bouclier + joueur.getStrategie());//dans la méthode (position = +/- val) coder les conséquences du déplacement (perte_piece,gain_pdv,check_victoire,suppression_jeton,memoire)
    }
    else {
        std::cout << "Joueur pas identifié\n";
    }
}

void Rejouer::apply(Joueur& joueur) {
    if (joueur.getNumero() == 1) {
        Controleur::getInstance().setDernierJoueur(2);//on simule que c'est l'autre qui a joue pour que ca repasse à notre tour ensuite
    }
    else {
        Controleur::getInstance().setDernierJoueur(1);
    }
}

void AjoutPiece::apply(Joueur& joueur) {
    joueur.addPieces(montant);
}

void ajoutPieceAdversaire::apply(Joueur& joueur) {
    size_t id_joueur = Controleur::getInstance().getDernierJoueur();
    if (id_joueur == 1) {
        Controleur::getInstance().getJoueur2()->addPieces(montant);
    }
    else {
        Controleur::getInstance().getJoueur1()->addPieces(montant);
    }
}

void Defausser_adversaire::apply(Joueur& joueurCourrant) {
    Joueur& joueur = *Controleur::getInstance().getJoueurInactif();

    std::vector<Carte*> liste_carte_defauss = Controleur::getInstance().getEspaceDeJeu()->getDefausse().getCartes();
    std::vector<int> res_poss;
    int res;
    int nb_carte = 0;
    for (size_t i = 0; i < joueur.getNbCartes(); i++) {
        if (joueur.getCite()[i]->getCouleur() == couleur) {
            std::cout << i << ". " << joueur.getCite()[i]->getNom() << "\n";
            res_poss.push_back(i);
            nb_carte++;
        }
    }

    // si le joueur adverse a des cartes de la bonne couleur:
    if (nb_carte != 0){
        do {
            std::cout << "Veuillez indiquer le numero de la carte que vous voulez prendre : ";
            if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
                if (Controleur::getInstance().getIaCompl() == 0) {
                    res = res_poss[rand() % res_poss.size()];
                }
            }
            else {
                std::cin >> res;
                // Vider le buffer d'entrée
                if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
                    // Vider le buffer d'entrée
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
        } while (joueur.getCite()[res]->getCouleur() != couleur);

        //suppression des ressources au joueur
        for (size_t i = 0; i < joueur.getCite()[res]->getNbEffets(); i++) {
            Effet* effet_i = joueur.getCite()[res]->getEffets()[i];
            if (AjoutRessource* ress = dynamic_cast<AjoutRessource*>(effet_i)) {
                int index_ressource = indice_ressource(ress->getRessource());
                joueur.get_ressource()[index_ressource][0] -= ress->getQuantite();
            }
        }

        //on place la cartes dans la defausse
        liste_carte_defauss.push_back(joueur.getCite()[res]);

        //on supprime la carte de la cite du joueur
        joueur.getCite()[res] = joueur.getCite()[joueur.getNbCartes() - 1];
        joueur.setNbCartes(-1);
    }
    else
    {
        std::cout << "Le joueur adverse n'a pas de cartes de cette couleur " << std::endl;
    }
}

void ModificationCommerce::apply(Joueur& joueur) {
    int index_ressource = indice_ressource(ressource);
    joueur.getCommerce()[index_ressource] = -1;
}



/////: EFFET CONSTANTS

void EffetStrategie::apply(Joueur& joueur) {

   // si la dernière carte construite est rouge
   // ajout d'un bouclier à la carte et au joueur

}