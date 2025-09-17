#pragma once
#include "Controleur.h"
#include "Carte.h"
#include "effet.h"
#include "Affichage.h"
#include "joueur.h"
#include "Plateau.h"
#include "main.h"

using namespace std;

//####################################
// Initialisation & Choix Merveilles
//####################################



Controleur::Controleur() :dernierJoueur(1),
currentAge(1),
listAge1(new Carte* [23]),
listAge2(new Carte* [23]),
listAge3(new Carte* [20]),
listGuilde(new Carte* [7]),
listMerveille(new Carte* [12]),
nb_Age1(23),
nb_Age2(23),
nb_Age3(20),
nb_Guilde(7),
nb_Merveille(12),
nb_Jetons(5)
{
	espaceDeJeu = new EspaceDeJeu();
	joueur1 = new Joueur(1);
	joueur2 = new Joueur(2);
	listJetonsProgres = new JetonsProgres * [5];
};





void Controleur::initCarte() {
	//listAge1 = InitialisationDeckCarteAge1();
	/*listAge2 = InitialisationDeckCarteAge2();
	listAge3 = InitialisationDeckCarteAge3();
	
	listGuilde = InitialisationDeckCarteGuilde();
	*/
	//creePaquetCarte();


	//ICI ON CREE TOUTES LES CARTES
	Carte** DeckMerveille = InitialisationDeckCarteMerveille();
	Carte** DeckAge1 = InitialisationDeckCarteAge1();
	Carte** DeckAge2 = InitialisationDeckCarteAge2();
	Carte** DeckAge3 = InitialisationDeckCarteAge3();
	Carte** DeckGuilde = InitialisationDeckCarteGuilde();
	InitialisationChainages(DeckAge1, DeckAge2, DeckAge3);

	//ICI ON MELANGE LES CARTES
	shuffle(DeckMerveille, 12);
	shuffle(DeckAge1, 23);
	shuffle(DeckAge2, 23);
	shuffle(DeckAge3, 20);
	shuffle(DeckGuilde, 7);

	// On ne garde que 8 cartes Merveilles Pour la partie
	for (size_t i = 0; i < 8; i++) { 
		listMerveille[i] = DeckMerveille[i];
	}

	// On détruit les effets et les cartes non utiles à la partie
	delete DeckMerveille[8]; 
	delete DeckMerveille[9];
	delete DeckMerveille[10];
	delete DeckMerveille[11];

	delete[] DeckMerveille;

	// On ne garde que 20 cartes Age1 Pour la partie
	for (size_t i = 0; i < 20; i++) { 
		listAge1[i] = DeckAge1[i];
	}

	// On ne garde que 20 cartes Age2 Pour la partie
	for (size_t i = 0; i < 20; i++) {
		listAge2[i] = DeckAge2[i];

		// Parmis les cartes de l'age 2 qu'on garde, on vérifie qu'elle n'ont pas comme chainage requis une carte de l'age 1 qu'on a retiré
		// Si c'est le cas, on supprime le pointeur vers la carte de l'age 1 avec un nullptr
		for (size_t j = 20; j < 23; j++) {
			if (DeckAge2[i]->getChainageRequis() != nullptr && DeckAge1[j]->getNom() == DeckAge2[i]->getChainageRequis()->getNom()) {
				DeckAge2[i]->setChainageRequis(nullptr); 
			}

		}
	}


	// On ne garde que 17 cartes Age3 Pour la partie
	for (size_t i = 0; i < 17; i++) { 
		listAge3[i] = DeckAge3[i];

		// Parmis les cartes de l'age 3 qu'on garde, on vérifie qu'elle n'ont pas comme chainage requis une carte de l'age 2 qu'on a retiré
		// Si c'est le cas, on supprime le pointeur vers la carte de l'age 2 avec un nullptr
		for (size_t j = 20; j < 23; j++) {
			if (DeckAge3[i]->getChainageRequis() != nullptr && DeckAge2[j]->getNom() == DeckAge3[i]->getChainageRequis()->getNom()) {
				DeckAge3[i]->setChainageRequis(nullptr);
			}

		}

	}

	// On ne garde que 3 cartes Guilde Pour la partie qu'on ajoute au paquet de l'age 3
	for (size_t i = 0; i < 3; i++) { 
		listAge3[17 + i] = DeckGuilde[i];
	}


	


	// On détruit les effets et les cartes non utiles à la partie
	delete DeckAge1[20]; 
	delete DeckAge1[21];
	delete DeckAge1[22];

	delete[] DeckAge1;

	delete DeckAge2[20]; 
	delete DeckAge2[21];
	delete DeckAge2[22];

	delete[] DeckAge2;

	delete DeckAge3[17]; 
	delete DeckAge3[18];
	delete DeckAge3[19];

	delete[] DeckAge3;


	// On Supprime les 4 autres cartes Guildes de la partie
	for (size_t i = 3; i < 7; i++) {
		delete DeckGuilde[i];
	}
	delete[] DeckGuilde;

	shuffle(listMerveille, 8);
	shuffle(listAge1, 20);
	shuffle(listAge2, 20);
	shuffle(listAge3, 20);

}

void Controleur::initJetonsProgres() {

	JetonsProgres** DeckJeton = InitialisationJetonProgres();
	shuffle(DeckJeton, 10);


	for (size_t i = 0; i < 5; i++) { // On ne garde que 5 Jetons Pour la partie
		listJetonsProgres[i] = DeckJeton[i];
		getEspaceDeJeu()->getPlateauScientifiquet().getListJetonsProgres()[i] = listJetonsProgres[i];
		//std::cout << listJetonsProgres[i]->getNom()<<std::endl;
	}

	for (size_t i = 5; i < 10; i++) { // On met les 5 autres dans la défausse du controlleur pour la fin de partie
		defausseJetonsProgres.push_back(DeckJeton[i]);
	}

	delete[] DeckJeton;


}


void shuffle(JetonsProgres** listJeton, size_t len){//Surcharge de shuffle pour que ça marche aussi avec une liste de JetonProgres
	for (int i = 0; i < 20; i++) {
		int n1 = rand() % (len-1);
		int n2 = rand() % (len - 1);
		JetonsProgres* aEchanger = listJeton[n1];
		listJeton[n1] = listJeton[n2];
		listJeton[n2] = aEchanger;

	}
}


void shuffle(Carte** listCarte,size_t len) {
	for (int i = 0; i < 20; i++) {
		int n1 = rand() % (len-1);
		int n2 = rand() % (len-1);
		Carte* aEchanger = listCarte[n1];
		listCarte[n1] = listCarte[n2];
		listCarte[n2] = aEchanger;

	}
}

void Controleur::creePaquetCarte() {

	int n_max = nb_Age1;
	for (int i = 0; i < 3; i++) {
		//chooses a random integer
		int n = rand() % n_max;
		//removes the n-th card and replaces it by the last card
		Carte* aExclure = listAge1[n];
		listAge1[n] = listAge1[n_max - 1];
		listAge1[n_max - 1] = nullptr;
		n_max--;
	
		delete aExclure;



	
	}
	
	// same for Age2 
	n_max = nb_Age2;
	for (int i = 0; i < 3; i++) {
		//chooses a random integer
		int n = rand() % n_max;
		//removes the n-th card and replaces it by the last card
		Carte* aExclure = listAge2[n];
		listAge2[n] = listAge2[n_max - 1];
		listAge2[n_max - 1] = nullptr;
		n_max--;
	
		delete aExclure;
	
	}
	
	// same for Age3 
	n_max = nb_Age3;
	for (int i = 0; i < 3; i++) {
		//chooses a random integer
		int n = rand() % n_max;
		//removes the n-th card and replaces it by the last card
		Carte* aExclure = listAge3[n];
		listAge3[n] = listAge3[n_max - 1];
		//listAge2[n_max - 1] = nullptr;
		n_max--;
	
		delete aExclure;
	}
	
	int n_max_guilde = nb_Guilde;
	for (int i = 0; i < 3; i++) {
		//chooses a random integer
		int n_guilde = rand() % n_max_guilde;
		//removes the n-th card and replaces it by the last card
		//Carte* aExclureGuilde = listGuilde[n_guilde];
		listAge3[n_max-1] = listGuilde[n_guilde];
		listGuilde[n_guilde] = listGuilde[n_max_guilde - 1];
		listGuilde[n_max_guilde - 1] = nullptr;
		n_max++;
		n_max_guilde--;
	
		//delete aExclureGuilde;
	
	}
	
	//n_max = nb_Age3;
	//int n_max_guilde = nb_Guilde;
	//for (int i = 0; i < 3; i++) {
	//	//chooses a random integer
	//	int n = rand() % n_max;
	//	int n_guilde = rand() % n_max_guilde;
	//	//removes the n-th card and replaces it by the last card
	//	Carte* aExclure = listAge3[n];
	//	Carte* aExclureGuilde = listGuilde[n_guilde];
	//	listAge3[n] = listGuilde[n_guilde];
	//	listGuilde[n_guilde] = listGuilde[n_max_guilde - 1];
	//	listGuilde[n_max_guilde - 1] = nullptr;
	//	listAge3[n_max - 1] = nullptr;
	//	n_max--;
	//	n_max_guilde--;
	
	//	delete aExclure;
	//	delete aExclureGuilde;
	
	//}
	
	// delete all remaining Guild Carde
	for (int i = 0; i < n_max_guilde; i++) {
		delete listGuilde[i];
	}
	delete listGuilde;
	
	//shuffle the card set
	
	shuffle(listAge1, nb_Age1-3);
	shuffle(listAge2, nb_Age2-3);
	shuffle(listAge3, nb_Age3-3);

}

void Controleur::initMerveille() {
	listMerveille = InitialisationDeckCarteMerveille();

}

Carte* getCarte(Carte** listCarte, size_t len, string nomCarte) {
	int index = 0;
	for (int i = 0; i < len; i++) {
		Carte* carte = listCarte[i];
		if (carte->getNom() == nomCarte) return carte;

	}
}

void enleverCarteListe(Carte** listCarte, size_t len, Carte* carte) {
	// remove a card from a list of pointers to cards 
	for (int i = 0; i < len; i++) {
		// comparatison of the adresse
		if (listCarte[i] == carte) {
			// replace the removed card by the last card of the list
			if (i != len - 1)  listCarte[i] = listCarte[len - 1];
			listCarte[len - 1] = nullptr;
			//delete carte;
			break;
		}
	}
}

Carte** Controleur::choisi4Merveilles(int nb_Merveille) {
	// chooses 4 random Merveilles
	Carte** listMerveillesChoisies = new Carte * [4];
	int n_max = nb_Merveille;
	for (int i = 0; i < 4; i++) {
		//chooses a random integer
		int n = rand() % (n_max-1);
		listMerveillesChoisies[i] = listMerveille[n];
		listMerveille[n] = listMerveille[n_max - 1];
		listMerveille[n_max - 1] = nullptr;
		n_max--;

	}
	return listMerveillesChoisies;

}

void Controleur::choixMerveilleTour(int id_premierJoueur, int nb_MerveilleRestante) {
	// Distribution de 4 merveilles parmis les joueurs
	//choix premier joueur
	
	dernierJoueur = id_premierJoueur;
	Joueur* premierJoueur = getJoueur(id_premierJoueur);
	int idsecond = id_premierJoueur % 2 + 1;
	Joueur* deuxiemeJoueur = getJoueur(idsecond);
	Carte** listMerveillesChoisies = choisi4Merveilles(nb_MerveilleRestante);

	// display of the cards
	annonceTour(id_premierJoueur);
	affichage_Merveilles(listMerveillesChoisies, 4); //INTERFACE afficher4Merveilles
	//allow the player to choose a card
	int nb_carte_merveille = affichage_getMerveilleChoisie(4); //INTERFACE choix d'une merveille
	Carte* merveille1 = listMerveillesChoisies[nb_carte_merveille];
	premierJoueur->choixMerveilleParJoueur(*merveille1);
	enleverCarteListe(listMerveillesChoisies, 4, merveille1);
	cout << std::endl;
	affichage_Merveilles(listMerveillesChoisies, 3);

	// the second player can select 2 cards
	annonceTour(idsecond);
	dernierJoueur = dernierJoueur % 2 + 1;
	int nb_carte_merveille2 = affichage_getMerveilleChoisie(3);
	Carte* merveille2 = listMerveillesChoisies[nb_carte_merveille2]; //INTERFACE choix d'une merveille
	enleverCarteListe(listMerveillesChoisies, 3, merveille2);
	affichage_Merveilles(listMerveillesChoisies, 2);
	deuxiemeJoueur->choixMerveilleParJoueur(*merveille2);


	annonceTour(idsecond);
	int nb_carte_merveille3 = affichage_getMerveilleChoisie(2);
	Carte* merveille3 = listMerveillesChoisies[nb_carte_merveille3]; //INTERFACE choix d'une merveille
	enleverCarteListe(listMerveillesChoisies, 2, merveille3);
	affichage_Merveilles(listMerveillesChoisies, 1);
	deuxiemeJoueur->choixMerveilleParJoueur(*merveille3);

	// the first player get the remaining card
	dernierJoueur = dernierJoueur % 2 + 1;
	annonceTour(id_premierJoueur);
	std::cout << "La derniere carte est automatiquement attribuee" << std::endl;
	premierJoueur->choixMerveilleParJoueur(*listMerveillesChoisies[0]);
	dernierJoueur = id_premierJoueur;
	affichage_Merveilles(listMerveillesChoisies, 0);

};

void Controleur::choixMerveille(int id_premierJoueur) {

	choixMerveilleTour(id_premierJoueur, nb_Merveille);
	choixMerveilleTour(id_premierJoueur % 2 + 1, nb_Merveille - 4);

}



//####################################
// TOUR
//####################################

int Controleur::choixDuJoueur(int id_joueur) {

	int joueurDebutant = 1;
	int joueurMene = espaceDeJeu->getPlateauConflit().getJoueurMene();
	if (joueurMene == 0) {
		// le pion conflit est au centre
		// le dernier joueur actif choisi le joueur qui débute
		joueurDebutant = affichage_ChoixJoueur(dernierJoueur); //INTERFACE indique le joueur qui doit choisir le joueur qui débute
	}
	else {
		// le joueur mené choisit
		joueurDebutant = affichage_ChoixJoueur(joueurMene); //INTERFACE indique le joueur qui doit choisir le joueur qui débute
	}
	
	return joueurDebutant;


};

Carte* Controleur::affichageChoixMerveillesJoueur(Joueur* j) {
	// affichage et choix de la merveille à construire
	Carte** listMerveillesJoueur = j->getMerveilles();
	int nbMerveillesJoueur = j->getnbMerveilles();
	Carte* MerveilleChoisie = nullptr;
	
	affichage_Merveilles(listMerveillesJoueur, nbMerveillesJoueur);
	int nbMerveilleChoisie = affichage_getMerveilleChoisie(nbMerveillesJoueur);

	

	if (nbMerveilleChoisie < nbMerveillesJoueur) {
		MerveilleChoisie = listMerveillesJoueur[nbMerveilleChoisie];
	}
	return MerveilleChoisie;
}

//void Controleur::tourJoueur(Joueur& j)
//{
// 
//}
size_t Controleur::actionJoueur(int nbjoueur, Carte* carte_choisie) {
	size_t action_realise = 0;
	int action = affichage_getAction(nbjoueur);
	Joueur* j = getJoueur(nbjoueur);

	switch (action)
	{
	case 1:
	{
		getEspaceDeJeu()->getDefausse().ajout_carte_defausse(carte_choisie);
		//gagne 2 pièces + 1 piece par carte jaune
		getJoueur(nbjoueur)->addPieces(2 + getJoueur(nbjoueur)->getNbCartesJaunes());
		action_realise = 1;
		break;
	}
	case 2:
	{
		int autreJoueur = nbjoueur % 2 + 1;
		if (j->construire2(carte_choisie)) action_realise = 2;
		else action_realise = 0;
		//ask question again if cannot be built
		//affichage_listCartes(getJoueur(nbjoueur)->getCite(), getJoueur(nbjoueur)->getNbCartes());

		break;
	}

	case 3:
	{
		// vérifier si il n'y a pas déjà 7 merveilles construites
		if (nb_Merveilles_baties < 7 && j->getnbMerveilles() > 0){

				
			int autreJoueur = nbjoueur % 2 + 1;
			action_realise = false;
			std::string nomMerveille;

			Carte* merveilleChoisie = affichageChoixMerveillesJoueur(j);

			if (merveilleChoisie != nullptr) {
				//construction de la merveille si la merveille est dans la liste
				if (j->construireMerveille(merveilleChoisie)) action_realise = 3;
				else action_realise = 0;
				if (action_realise) nb_Merveilles_baties++;

			}
			else {
				action_realise = 0;
			}
		}
		else
		{
			std::cout << "Deja 7 merveilles baties ! " << std::endl;
			action_realise = 0;
		}
		break;
		

	}
	case 4:
	{
		action_realise = 4;
	}
	// fin du tour

	}
	return action_realise;
}



bool Controleur::tourJoueur(int nbjoueur) {
	Joueur* joueurCourant = getJoueur(nbjoueur);
	size_t action_realise = 4;
	Arbre* arbre_carte_choisi = nullptr;
	Carte* carte_choisie = nullptr;
	Controleur::getInstance().viderListe_accessible();
	
	do 
	{
		if (action_realise == 4) {

			std::cout << "\n********************************** " << std::endl;
			std::cout << " ----- " << std::endl;
			std::cout << " Nous sommes a l'age " << getAge() <<std::endl;
			std::cout << " ----- " << std::endl;
			getEspaceDeJeu()->getPlateauCartes().afficher_age();
			
			std::cout << "       " << std::endl;
			std::cout << "    " << std::endl;

			afficher_ressourceJoueur(nbjoueur);
			std::cout << "    " << std::endl;

			
			//choisir une carte
			std::string nom_cartChoisie;
			nom_cartChoisie = "";

			if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
				// Vider le buffer d'entrée
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			}
	
			bool accessible = false;
			while ((nom_cartChoisie == "") || (arbre_carte_choisi == nullptr) || (accessible == false)) {
				nom_cartChoisie = affichage_getNomCarte();
				arbre_carte_choisi = getEspaceDeJeu()->getPlateauCartes().getArbre(nom_cartChoisie);
				
				if ((arbre_carte_choisi!= nullptr) && (arbre_carte_choisi->getCarte() != nullptr) && (arbre_carte_choisi->getCarte()->isAccessible()==true)) {
					accessible = true;
				}
				else
				{
					std::cout << nom_cartChoisie << "\n Carte non trouvee ou non accessible." << std::endl;
				}

			} 
			
	
			std::cout << "    " << std::endl;
			std::cout << "    " << std::endl;
			std::cout << "    " << std::endl;

			afficher_infoCarte(arbre_carte_choisi->getCarte());
			carte_choisie = arbre_carte_choisi->getCarte();
		}
	

		// afficher l'arbre actualiser
		//getEspaceDeJeu()->getPlateauCartes().actualiser_age();


		// afficher les options et exécuter
	
		//getEspaceDeJeu()->getPlateauCartes().afficher_age();
		action_realise = actionJoueur(nbjoueur, carte_choisie);

	} while (action_realise == 0 || action_realise == 4);
	if (action_realise != 3) {
		// supprimer la carte de l'arbre
		arbre_carte_choisi->resetCarte();
		// afficher l'arbre actualiser
		getEspaceDeJeu()->getPlateauCartes().actualiser_age();

	}
	
	//check vitoire
	bool fin = checkFinPartie();
	std::cout << "FIN DU TOUR du joueur" << nbjoueur << std::endl;
	Controleur::getInstance().setListe_choix_tour(3);
	return fin;
}




bool Controleur::jouerCurrentAge() {
	// installer arbre
	bool finParti = false;
	nb_carteJoue = 0;
	espaceDeJeu->getPlateauCartes().construire_age();

	//choix du joueur 
	dernierJoueur = choixDuJoueur(dernierJoueur);

	//lancer les tours
	while ((nb_carteJoue < 20) && (!finParti))
	{
		finParti = tourJoueur(dernierJoueur);
		nb_carteJoue++;
		dernierJoueur = dernierJoueur % 2 + 1;
	}
	std::cout << " L'age " << getAge() << " est termine. \n" << std::endl;
	return finParti;
}


bool Controleur::checkFinPartie() {
	// victoire Militaire ?
	bool fin = false;
	fin = getEspaceDeJeu()->getPlateauConflit().check_victoireMilitaire();
	if (fin == true) {
		std::cout << "Le joueur " << dernierJoueur << "a gagne militairement !" << std::endl;
	}

	if (getJoueur(dernierJoueur)->getNbJeton() == 6) {
		fin = true;
		std::cout << "Le joueur " << dernierJoueur << "a gagne scientifiquement !" << std::endl;

	}
	// victoire scientifique ?
	return fin;
}





Arbre* Controleur::trouverDansArbre(Arbre* racine, std::string nom_carte) {
	if (racine == nullptr) {
		return nullptr;
	}

	if ((racine->getCarte() != nullptr) && (racine->getCarte()->getNom() == nom_carte)) {
		return racine;
	}

	Arbre* trouveGauche = nullptr;
	if (racine->getfils_gauche() != nullptr) {
		trouveGauche = trouverDansArbre(racine->getfils_gauche(), nom_carte);
		if (trouveGauche != nullptr) {
			return trouveGauche;
		}
	}

	if (racine->getfils_droit() != nullptr) {
		Arbre* trouveDroit = trouverDansArbre(racine->getfils_droit(), nom_carte);
		if (trouveDroit != nullptr) {
			return trouveDroit;
		}
	}

	return nullptr;
}

Arbre* Controleur::chercherCarte(const std::string& nom_carte) {
	if (getAge() == 1) {
		Arbre* racine = getEspaceDeJeu()->getPlateauCartes().get_racine11();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);

		racine = getEspaceDeJeu()->getPlateauCartes().get_racine12();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);
	}

	if (getAge() == 2) {
		Arbre* racine = getEspaceDeJeu()->getPlateauCartes().get_racine21();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);

		racine = getEspaceDeJeu()->getPlateauCartes().get_racine22();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);

		racine = getEspaceDeJeu()->getPlateauCartes().get_racine23();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);
		racine = getEspaceDeJeu()->getPlateauCartes().get_racine24();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);

		racine = getEspaceDeJeu()->getPlateauCartes().get_racine25();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);

		racine = getEspaceDeJeu()->getPlateauCartes().get_racine26();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);
	}

	if (getAge() == 3) {
		Arbre* racine = getEspaceDeJeu()->getPlateauCartes().get_racine31();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);

		racine = getEspaceDeJeu()->getPlateauCartes().get_racine32();
		if (racine == nullptr) {
			return nullptr;
		}
		return trouverDansArbre(racine, nom_carte);
	}

	return nullptr;
}


//void Controleur::ActuArbre() {
//	std::vector<Arbre*> racines;
//
//	if (Controleur::getInstance().getAge() == 1) {
//		racines = { PlateauCartes::get_racine11(), PlateauCartes::get_racine12() };
//	}
//	else if (Controleur::getInstance().getAge() == 2) {
//		racines = {
//				PlateauCartes::get_racine21(), PlateauCartes::get_racine22(),
//				PlateauCartes::get_racine23(), PlateauCartes::get_racine24(),
//				PlateauCartes::get_racine25(), PlateauCartes::get_racine26()
//		};
//	}
//	else if (Controleur::getInstance().getAge() == 3) {
//		racines = { PlateauCartes::get_racine31(), PlateauCartes::get_racine32() };
//	}
//
//	for (Arbre* racine : racines) {
//		if (racine != nullptr) {
//			ActuAbr(racine);
//		}
//	}
//}

//Arbre* Controleur::ActuAbr(Arbre* racine) {
//	if (racine == nullptr) {
//		return nullptr;
//	}
//
//    if (racine->getfils_gauche() == nullptr && racine->getfils_droit() == nullptr) {
//        racine->getCarte()->setVisible();
//        racine->getCarte()->setAccessible();
//    }
//
//	if (racine->getfils_gauche() != nullptr) {
//		ActuAbr(racine->getfils_gauche());
//	}
//
//	if (racine->getfils_droit() != nullptr) {
//		ActuAbr(racine->getfils_droit());
//	}
//
//	return nullptr;
//}
//void Controleur::ActuArbre() {
//	std::vector<Arbre*> racines;
//
//	if (Controleur::getInstance().getAge() == 1) {
//		racines = { getEspaceDeJeu()->getPlateauCartes().get_racine11(), getEspaceDeJeu()->getPlateauCartes().get_racine12() };
//	}
//	else if (Controleur::getInstance().getAge() == 2) {
//		racines = {
//				getEspaceDeJeu()->getPlateauCartes().get_racine21(), getEspaceDeJeu()->getPlateauCartes().get_racine22(),
//				getEspaceDeJeu()->getPlateauCartes().get_racine23(), getEspaceDeJeu()->getPlateauCartes().get_racine24(),
//				getEspaceDeJeu()->getPlateauCartes().get_racine25(), getEspaceDeJeu()->getPlateauCartes().get_racine26()
//		};
//	}
//	else if (Controleur::getInstance().getAge() == 3) {
//		racines = { getEspaceDeJeu()->getPlateauCartes().get_racine31(), getEspaceDeJeu()->getPlateauCartes().get_racine32() };
//	}
//
//	for (Arbre* racine : racines) {
//		if (racine != nullptr) {
//			ActuAbr(racine);
//		}
//	}
//}

void Controleur::game_test() {
	initCarte();
	initMerveille();
	affichage_Merveilles(listMerveille,12);
	initJetonsProgres();
	
	espaceDeJeu->getPlateauCartes().construire_age();
	espaceDeJeu->getPlateauCartes().afficher_age();

	std::string nom_cartChoisie = "Chantier";
	Arbre* arbre_carte_choisi = getEspaceDeJeu()->getPlateauCartes().getArbre(nom_cartChoisie);
	Carte* carte_choisie = arbre_carte_choisi->getCarte();
	afficher_infoCarte(carte_choisie);



	std::vector<std::string>nom_cartChoisies = { "Chantier", "Exploitation","Gisement"};
	for (auto nom_cartChoisie : nom_cartChoisies) {
		Arbre * arbre_carte_choisi = getEspaceDeJeu()->getPlateauCartes().getArbre(nom_cartChoisie);
		Carte * carte_choisie = arbre_carte_choisi->getCarte();
		Joueur* j = getJoueur(2);
		bool action_realise = j->construire2(carte_choisie);
	}
	afficher_ressourceJoueur(2);

	for (int i = 0; i < 4; i++) {
		getJoueur1()->choixMerveilleParJoueur(*listMerveille[i]);
	}
	for (int i = 4; i < 12; i++) {
		getJoueur2()->choixMerveilleParJoueur(*listMerveille[i]);
	}

	getJoueur1()->setPieces(30);
	/*getJoueur1()->SetRessources(0, 1, 3);
	getJoueur1()->SetRessources(1, 1, 3);
	getJoueur1()->SetRessources(2, 1, 3);*/

	getJoueur2()->setPieces(30);
	getJoueur2()->SetRessources(0, 0, 0);

	Joueur* j = getJoueur(1);
	j->choisirJetonProgres();

	setnextAge();

	espaceDeJeu->getPlateauCartes().construire_age();
	espaceDeJeu->getPlateauCartes().afficher_age();

	/*std::string nom_cartChoisie = "Temple";
	Arbre* arbre_carte_choisi = getEspaceDeJeu()->getPlateauCartes().getArbre(nom_cartChoisie);
	Carte *carte_choisie = arbre_carte_choisi->getCarte();
	*/
	bool action_realise = j->construire2(carte_choisie);
	afficher_ressourceJoueur(1);


	//dernierJoueur = 2;
	//Carte* merveilleChoisie = affichageChoixMerveillesJoueur(getJoueur(2));

	////construction de la merveille si la merveille est dans la liste
	//bool action_realise = getJoueur(2)->construireMerveille(merveilleChoisie);
	//afficher_ressourceJoueur(2);

	//dernierJoueur = 1;
	//merveilleChoisie = affichageChoixMerveillesJoueur(getJoueur(1));

	////construction de la merveille si la merveille est dans la liste
	//action_realise = getJoueur(1)->construireMerveille(merveilleChoisie);
	afficher_ressourceJoueur(1);
	//afficher_ressourceJoueur(2);


	
	/*Carte* carte_choisie = arbre_carte_choisi->getCarte(); 
	Joueur* j = getJoueur(1);
	bool action_realise = j->construire2(carte_choisie);
	afficher_ressourceJoueur(1);*/

	////setnextAge();
	//setnextAge();

	//espaceDeJeu->getPlateauCartes().construire_age();
	//espaceDeJeu->getPlateauCartes().afficher_age();

	//nom_cartChoisie = "Dispensaire";
	//arbre_carte_choisi = getEspaceDeJeu()->getPlateauCartes().getArbre(nom_cartChoisie);
	//carte_choisie = arbre_carte_choisi->getCarte();
	//j = getJoueur(1);
	//action_realise = j->construire2(carte_choisie);
	//afficher_ressourceJoueur(1);

	//std::cout << "fin" << std::endl;



	/*espaceDeJeu->getPlateauCartes().construire_age();
	espaceDeJeu->getPlateauCartes().afficher_age();
	std::cout << std::endl;
	std::cout << std::endl;

	setnextAge();
	espaceDeJeu->getPlateauCartes().construire_age();
	espaceDeJeu->getPlateauCartes().afficher_age();
	std::cout << std::endl;
	std::cout << std::endl;

	setnextAge();
	espaceDeJeu->getPlateauCartes().construire_age();
	espaceDeJeu->getPlateauCartes().afficher_age();*/


	/*std::string nom_cartChoisie = "Verrerie";
	Arbre* arbre_carte_choisi = getEspaceDeJeu()->getPlateauCartes().getArbre(nom_cartChoisie);
	Carte* carte_choisie = arbre_carte_choisi->getCarte();*/

	//TEST CONSTRUCTION ET ACCES CARTES
	/*std::vector<Carte*> test = getEspaceDeJeu()->getPlateauCartes().parcoursArbre();
	std::cout << "        " << std::endl;
	std::vector<Carte*> accessible = getEspaceDeJeu()->getPlateauCartes().getAccessible_ageI();
	for (auto c : accessible) {
		std::cout << c->getNom() << std::endl;
	}*/
	//int nbjoueur = 1;

	//int autreJoueur = nbjoueur % 2 + 1;
	//Joueur* j = getJoueur(nbjoueur);
	//bool action_realise = j->construire2(carte_choisie);
	////ask question again if cannot be built
	//affichage_listCartes(getJoueur(nbjoueur)->getCite(), getJoueur(nbjoueur)->getNbCartes());

}

void Controleur::init_gameInterface() {
	initMerveille();

}

int Controleur::compterPointsJoueur(int j) {
	Joueur* joueur = getJoueur(j);

	// on est allé au bout des âges

	//compter les pv des batimes et merveill et progrès
		// dejà fait lors de l'application des effets
		
	// appliquer les effets de fin
	for (int i = 0; i < joueur->getNbCartes();i++) {
		Carte* c = joueur->getCite()[i];
		std::vector<Effet*> effetsFin = c->getEffetsFin();
		joueur->add_pvd(1);
		if (effetsFin.size() != 0) {
			/*for (Effet* e : effetsFin) {
				e->apply(*joueur);
			}*/
		}
	}
	// compter les points de vitoire militaire
	// dejà fait lors des mouvements du pions

	// chaque lot de 3 pièce rapport 1 point
	joueur->add_pvd(joueur->getPieces() / 3);


	return joueur->get_pdv();
}

int Controleur::compterPointsJoueurBleu(int j) {
	Joueur* joueur = getJoueur(j);
	int total = 0;
	// on est allé au bout des âges

	for (int i = 0; i < joueur->getNbCartes(); i++) {
		Carte* c = joueur->getCite()[i];
		if (c->getCouleur() == Couleur::Bleu) {
			for (int i = 0; i < c->getNbEffets();i++) {
				Effet* e = c->getEffets()[i];
				AjoutVictoire* eAV = dynamic_cast<AjoutVictoire*>(e);
				if (eAV != nullptr) total += eAV->getPDV();
			}
		}
	}
	
	return total;
}

void Controleur::init_game() {
	//Debug.WriteLine("Method1");

	welcome();
	string name_joueur1 = ask_name("Joueur 1");
	string name_joueur2 = ask_name("Joueur 2");
	getJoueur1()->setNom(name_joueur1);
	getJoueur2()->setNom(name_joueur2);
	choixIA_1();
	choixIA();
	choixExtension();


	//MARCHE
	initMerveille();
	affichage_choixDesMerveille();

	choixMerveilleTour(1, 12);
	std::cout << " FIN DU PREMIER TOUR DE CHOIX \n" << std::endl;
	choixMerveilleTour(2, 8);
	std::cout << " FIN DU SECOND TOUR DE CHOIX\n" << std::endl;
	dernierJoueur = 1;

	//test
	for (int i = 1; i < 3; i++) {
		Joueur* j = getJoueur(i);
		Carte** m = j->getMerveilles();
		std::cout << "le Joueur " << j->getNom() << " possede " << j->getnbMerveilles() << " merveilles." << std::endl;
		for (int k = 0; k < 4; k++) {
			std::cout << k << m[k]->getNom() << std::endl;
		}
		std::cout << "-------------- \n" << std::endl;

	}



	initCarte();
	initJetonsProgres();

	// CARTE, INITIALISER ET MELANGER
	
	bool finParti = false;
	while (!finParti && currentAge<4)
	{
		finParti = jouerCurrentAge();
		currentAge++;
	}

	if (currentAge == 4) {

		int pdvJ1 = compterPointsJoueur(1);
		int pdvJ2 = compterPointsJoueur(2);
		std::cout << "********************\n";
		if (pdvJ1 > pdvJ2) {
			std::cout << "Le joueur " << getJoueur(1)->getNom() << " a gagne avec " << pdvJ1 << " points contre " << pdvJ2 << " points !" << std::endl;
			
			exit(0);
		}
					
		if (pdvJ2 > pdvJ1) {
			std::cout << "Le joueur " << getJoueur(2)->getNom() << " a gagne avec " << pdvJ2 << " points contre " << pdvJ1 << " points !" << std::endl; 
			exit(0);
		}
			
		
		int pdvBleuJ1 = compterPointsJoueurBleu(1);
		int pdvBleuJ2 = compterPointsJoueurBleu(2);

		if (pdvBleuJ1 > pdvBleuJ2) {
			std::cout << "Le joueur " << getJoueur(1)->getNom() << " a gagne grace aux cartes bleus " << pdvBleuJ1 << " points contre " << pdvBleuJ2 << " points !" << std::endl;
			exit(0);
		}
		
		if (pdvBleuJ2 > pdvBleuJ1) {
			std::cout << "Le joueur " << getJoueur(2)->getNom() << " a gagne grace aux cartes bleus " << pdvBleuJ2 << " points contre " << pdvBleuJ1 << " points !" << std::endl; 
			exit(0);
		}
		
		std::cout << " Egalite !" << std::endl;
		// si egalité: compter les points de victoire des batimes civils bleues

	}
	else {
		bool fin = getEspaceDeJeu()->getPlateauConflit().check_victoireMilitaire();
		if (fin == true) {
			std::cout << "Le joueur " << getJoueur(dernierJoueur)->getNom() << " a gagne militairement" << std::endl;
		}

		if (getJoueur(dernierJoueur)->getNbJeton() == 6) {
			fin = true;
			std::cout << "Le joueur " << getJoueur(dernierJoueur)->getNom() << " a gagne scientifiquement" << std::endl;

		}
	}
	// on est allé au bout des ages

	// compter les points


}


