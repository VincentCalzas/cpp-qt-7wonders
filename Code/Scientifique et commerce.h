#pragma once
#include "Plateau.h"
#include "Joueur.h"
#include <map>


class SymbolesScientifiques { // Les symboles scientifiques gagnés grâce aux cartes vertes, 
							//permettant de gagner ou d'obtenir des Jeton progrès
private:					// on pourrait faire juste un tableau ou un dictionnaire encore
	string Nom;				// et que ça soit un attribut direct de chaque joueur
	unsigned int nombre;


public:
	string getNom();
	unsigned int getNombre();
	void PiocherJeton();


};



class JetonProgres { // Les jetons progrès ayant un effet

private:
	string Nom;
	string Effet;
	bool Actif;

public:


};

class Commerce { //cette classe représente le prix d'achat d'une ressource en pièce pour un joueur
				//ça pourrait être un attribut de Joueur directement, même format que ressources par joueur

private:
	std::map<char, int* > dict; // c'est le seul attribut qu'il faut, c'est un dictionnaire

public:
	Commerce() {
		dict = {{"Bois",0},{"",0},{"",0},{"",0},{"",0}}; // Je pense que ça marche pas car c'est une classe
							//ça marchera mieux en tant qu'attribut

	
	};


