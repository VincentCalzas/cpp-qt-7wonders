#include <string>
#pragma once


enum class Ressource { Bois, Argile, Pierre, Verre, Papyrus };
extern int sizeSymboles;
extern int sizeJetons ;
extern int sizeRessources;
enum class Couleur { Merveille, Jeton, Piece, Marron, Grise, Bleu, Jaune, Rouge, Vert, Violette, MarronETGrise };
enum class Age { Age0, Age1, Age2, Age3 }; // m/s^2 -- gravity is light on this planet
// ... other related constants

	//enum class Ressource;
	//int sizeSymboles;
	//int sizeJetons;
	//int sizeRessources;
	//enum class Couleur;
	//enum Age; // m/s^2 -- gravity is light on this planet
	// ... other related constants



// voici les fonctions qui nous serons utiles pour les tableaux qui remplaces les dicitonnaires



int indice_ressource(Ressource const& r); 
//
int indice_symbole_s(const std::string nom);

//std::string nom_jeton(size_t index) {
//	switch (index) {
//	case 0:
//		return "Agriculture";
//	case 1:
//		return "Architecture";
//	case 2:
//		return "Economie";
//	case 3:
//		return "Loi";
//	case 4:
//		return "Maconnerie";
//	case 5:
//		return "Mathématiques";
//	case 6:
//		return "Philosophie";
//	case 7:
//		return "Stratégie";
//	case 8:
//		return "Théologie";
//	case 9:
//		return "Urbanisme";
//	default:
//		return "Out range";
//	}
//}
