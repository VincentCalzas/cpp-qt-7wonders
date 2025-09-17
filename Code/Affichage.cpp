#pragma once
#include "Affichage.h"
#include <ostream>
#include <iostream>
#include "Controleur.h"
#include "joueur.h"
#include "Carte.h"
#include "effet.h"

//hel
void welcome() {
	std::cout << "Bienvenue sur Seven Wonders Duel ! " << std::endl;
	std::cout << std::endl;
	std::cout << "Commencons par le choix des noms des joueurs. " << std::endl;
	std::cout << "Le joueur 1 commence. \n" << std::endl;
}

void choixIA() {
	size_t ia = 0;
	std::cout << std::endl;
	std::cout << "Veux-tu que le joueur 2 soit une IA ? 1: oui, 0: non" << std::endl;
	std::cin >> ia;
	
	// Vider le buffer d'entrée
	if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
		// Vider le buffer d'entrée
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}

	Controleur::getInstance().setIa(ia);

	if (ia == 1) {
		int choix_niveau = 0;
		std::cout << "Quel niveau d'adversite choisis tu pour l'IA ? 0: basique" << std::endl;
		std::cin >> choix_niveau;
		std::cout << std::endl;

		//dans tous les cas...
		Controleur::getInstance().setIaCompl(0);
	}
}


void choixIA_1() {
	size_t ia = 0;
	std::cout << std::endl;
	std::cout << "Veux-tu que le joueur 1 soit une IA ? 1: oui, 0: non" << std::endl;
	std::cin >> ia;

	// Vider le buffer d'entrée
	if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
		// Vider le buffer d'entrée
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}

	Controleur::getInstance().setIa1(ia);

	if (ia == 1) {
		int choix_niveau = 0;
		std::cout << "Quel niveau d'adversite choisis tu pour l'IA ? 0: basique" << std::endl;
		std::cin >> choix_niveau;
		std::cout << std::endl;
	}
}

void choixExtension() {
	int choix_extension = 0;
	std::cout << "Extensions possibles : " << std::endl;
	std::cout << "0: Pas d'extension" << std::endl;
	std::cout << "Entre le numero de l'extension souhaitee : " << std::endl;
	std::cin >> choix_extension;
	// Vider le buffer d'entrée
	if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
		// Vider le buffer d'entrée
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	std::cout << std::endl;
}

void annonceTour(int j) {
	std::string name = Controleur::getInstance().getJoueur(j)->getNom();
	std::cout << "\nC'est au joueur " << j << " : " << name << " de jouer. " << std::endl;
}


std::string ask_name(std::string personne) {
	std::string name;
	/*std::cin.ignore();*/
	std::cout << "Quel est le nom de " << personne << " ? " << std::endl;
	std::cin >> name;

	if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
		// Vider le buffer d'entrée
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}

	return name;
}



std::string affichage_getNomCarte() {
	std::cout << "Choisis une carte, parmi celles **accessibles**" << std::endl;
	std::string nom;
	
	if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
		if (Controleur::getInstance().getIaCompl() == 0) {
			std::vector<Carte*> liste_acc = Controleur::getInstance().getListe_accessible();
			size_t taille = liste_acc.size();
			nom = liste_acc[rand() % taille]->getNom();
		}
	}
	else {
		
		std::cin.clear(); // Réinitialiser l'état de cin
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vider le buffer d'entrée	
		
		std::getline(std::cin,nom);
		

	}
	return nom;
}

int affichage_getAction(int dernierJoueur) {
	std::cout << "Le joueur peut desormais \n 1. Defausser contre de l'argent \n 2. Batir le batiment \n 3. Batir une merveille \n 4. Choisir un autre batiment" << std::endl;
	int action;
	if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
		if (Controleur::getInstance().getIaCompl() == 0) {
			action = Controleur::getInstance().getListe_choix_tour();
			Controleur::getInstance().setListe_choix_tour(action - 1);
		}
		
	}
	else {
		do
		{
			std::cin>> action;	
		} while (action < 0 || action > 4);
	}
	return action;

}

void afficher_ressourceJoueur(int j) {
	std::string poubelle;
	Joueur* joueur = Controleur::getInstance().getJoueur(j);
	std::cout << " ======== INFO JOUEUR " << joueur->getNumero() << " " << joueur->getNom() << " ======== " << std::endl;
	std::cout << "PIECES : " << joueur->getPieces() << std::endl;
	std::cout << "SYMBOLES : ";
	for (int i = 0; i < sizeSymboles; i++) {
		std::cout << i << ":" << joueur->get_symbolesScient()[i] << " / ";

	}
	std::cout << std::endl;
	std::cout << "JETONS : ";
	for (int i = 0; i < joueur->getJetons().size(); i++) {
		std::cout << i << ":" << joueur->getJetons()[i]->getNom() << " / ";

	}
	std::cout << std::endl;
	std::cout << "PV : " << joueur->get_pdv() << std::endl;

	std::cout << std::endl;
	std::cout << " RESSOURCES : " << std::endl;
	int** ressource = joueur->get_ressource();

	std::cout << "bois: " << ressource[0][0] << ","<< ressource[0][1] << std::endl;
	std::cout << "argile: " << ressource[1][0] << "," << ressource[1][1] << std::endl;
	std::cout << "pierre: " << ressource[2][0] << "," << ressource[2][1] << std::endl;
	std::cout << "verre: " << ressource[3][0] << "," << ressource[3][1] << std::endl;
	std::cout << "papyrus: " << ressource[4][0] << "," << ressource[4][1] << std::endl;
	
	std::cout << std::endl << " CARTES : " << std::endl;
	Carte**  cite = joueur->getCite();
	for (unsigned int i = 0; i < joueur->getNbCartes(); i++) {
		std::cout << cite[i]->getNom() << " - ";
	}
	std::cout << std::endl;
	std::cout << std::endl;
	

}

void afficher_infoCarte(Carte * c) {
	std::cout << " ------- INFO CARTE " << c->getNom() << " ------- " << std::endl;

	std::cout << "prix : " << c->getPrix() << std::endl;
	int* ressource = c->getCoutDeConstruction();
	std::cout << "bois: " << ressource[0] << std::endl;
	std::cout << "argile: " << ressource[1] <<  std::endl;
	std::cout << "pierre: " << ressource[2] << std::endl;
	std::cout << "verre: " << ressource[3]<< std::endl;
	std::cout << "papyrus: " << ressource[4] <<  std::endl;

	std::cout << "effets : ";
	Effet** effets = c->getEffets();
	for (int i = 0; i < c->getNbEffets(); i++) {
		Effet* effet = effets[i];
		std::cout << effet->getNom() << " - ";

		//std::cout<< ", " << typeid(effet).name() << std::endl;
	}
	std::cout << std::endl;

}


void affichage_choixDesMerveille() {
	std::cout << "Le jeu commence par le choix des merveilles. Le joueur 1 commence." << std::endl;
}

void affichage_Merveilles(Carte** listMerveillesChoisies, int nb) {
	for (int i = 0; i < nb; i++) {
		std::cout << "Merveille " << i << ": " << listMerveillesChoisies[i]->getNom() << std::endl;
	}
}

void affichage_listCartes(Carte** listCartes, int nb) {
	for (int i = 0; i < nb; i++) {
		std::cout << "Carte " << i << ": " << listCartes[i]->getNom() << std::endl;
	}
}



int affichage_getMerveilleChoisie(int nb) {
	int nb_l;
	
	
	if (Controleur::getInstance().getDernierJoueur() == 2 && Controleur::getInstance().getIa() == 1 || Controleur::getInstance().getDernierJoueur() == 1 && Controleur::getInstance().getIa1() == 1) {
		if (Controleur::getInstance().getIaCompl() == 0) {
			int r = rand() % nb;
			return r;
		}
	}
	else {
		do
		{
			std::cout << " Entrez le numero de la carte :" << std::endl;
			std::cin >> nb_l;
			
			// Vider le buffer d'entrée
			if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
				// Vider le buffer d'entrée
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			}

		} while (nb_l > nb || nb_l < 0);
		return nb_l;
	}
}

void affichage_jeton() {
	std::cout << "\n***********************************\n";
	for (int i = 0; i < 5; i++) {
		std::cout << Controleur::getInstance().getListJetonsProgres()[i]->getNom() << std::endl;
	}
	std::cout << "\n***********************************\n";
}

int affichage_ChoixJoueur(int dernierJoueur) {
	int joueur;
	std::cout << "Le Joueur " << dernierJoueur << " peut choisir le joueur qui commence " << std::endl;
	if (dernierJoueur == 2 && Controleur::getInstance().getIa() == 1 || dernierJoueur == 1 && Controleur::getInstance().getIa1() == 1) {
		if (Controleur::getInstance().getIaCompl() == 0) {
			joueur = rand() % 2 + 1;
		}
	}
	else {
		do
		{
			std::cout << "Entrer 1 ou 2 " << std::endl;
			// ajouter des sécurités
			std::cin >> joueur;

			// Vider le buffer d'entrée
			if (std::cin.peek() != '\n' && std::cin.peek() != EOF) {
				// Vider le buffer d'entrée
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			}
		} while (joueur > 2 || joueur < 0);
	}
	 
	cout << "Le joueur : "<< joueur <<" commence.";
	return joueur;
}

void affichagePlateauConflit() {

}
void affichagePlateauScientifique() {

}

//std::ostream& operator<<(std::ostream& f, const Carte& c) {
//	f << "Nom" << c.getNom() << std::endl;
//	return f;
//}
