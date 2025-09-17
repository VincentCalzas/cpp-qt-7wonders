#pragma once
#include <string>
//#include "joueur.h"
//#include "carte.h" //inclurz tout
//#include "controleur.h"
//#include "plateau.h"
//#include "Affichage.h"
using namespace std;


extern class Joueur;
extern class Effet;
extern class Arbre;
extern class JetonsProgres;
//extern class Controleur;
extern class Carte;
extern class PlateauConflit;



extern enum class Ressource;
extern enum class Couleur;

//enum Ressource { Pierre, Bois, Argile, Verre, Papyrus };
//enum Couleur { Merveille, Jeton, Piece, Marron, Grise, Bleu, Jaune, Rouge, Vert, Violette, MarronETGrise };


int compterCarteJoueur(Joueur const& j, Couleur batiment); // fonction qui retourne le nombre de carte dans la cité d'un joueur donné, de la couleur donné


class Effet {
	std::string nomEffet = "";
	std::string etape = "";

public:
	void setNom(std::string nom) { nomEffet = nom;}
	std::string getNom() { return nomEffet; }
	void setEtape(std::string etape) { etape = etape; }
	virtual void apply(Joueur& joueur) = 0;
	Effet(std::string nom = "", std::string e = "") : nomEffet(nom),etape(e) {};
	virtual ~Effet() {}//pour le static_cast
};




class ReductionNbRessourceConstruction : public Effet { // Ajoute une règle de construction. Lorsque le joueur crée le batiment évoqué, il peut choisir deux ressources qu'il retire au cout de construction.
private:

	Couleur carte;
public:

	ReductionNbRessourceConstruction(Couleur typecarte) : carte(typecarte), Effet("ReductionNbRessourceConstructio") {}; //Marche que pour Merveille et bleu
	~ReductionNbRessourceConstruction() = default;

	void apply(Joueur& joueur);

};


class RecupereCommerce : public Effet { // Ajoute une règle au jeu. Désormais, quand le joueur adverse du joueur ayant joué le jeton achète une ressource pour construire un batiment, le joueur gagne les pièces dépensées
private:
	//pas d'attribut

public:

	RecupereCommerce() : Effet("RecupereCommerce") {};
	~RecupereCommerce() = default;
	void apply(Joueur& joueur);



};

class AjoutRegleComptagePV : public Effet { // On ajoute une règle supplémentaire pour le comptage des points de victoire
private:
	Couleur carte;
	int nbPV; // Pas nécessaire car cela sera dans la fonction associée

public:

	AjoutRegleComptagePV(Couleur typecarte, int nb) : nbPV(nb), carte(typecarte),Effet("AjoutRegleComptagePV") {}; // marche que pour { Merveille, jeton, piece, marronETgrise, bleu, jaune, rouge, vert }
	~AjoutRegleComptagePV() = default;

	void apply(Joueur& joueur);


};


class AjoutBouclierStrategie : public Effet { // Ajoute la règle stratégie au jeu, pour le joueur ayant joué le jeton. Désormais ses cartes rouges possède un bouclieer supplémentaire
private:
	//pas d'attribut

public:

	AjoutBouclierStrategie(): Effet("AjoutBouclierStrategie") {}
	~AjoutBouclierStrategie() = default;

	void apply(Joueur& joueur);



};

class AjoutRejouerMerveilles : public Effet { // Toutes les Merveilles du joueur ayant joué le jeton gagne l'effet "rejouer" si elles ne l'ont pas déjà
private:
	

public:

	AjoutRejouerMerveilles() : Effet("AjoutRejouerMerveilles") {}

	~AjoutRejouerMerveilles() = default;

	void apply(Joueur& joueur);

};


class AjoutUrbanisme : public Effet { // Ajoute la règle "urbanisme" au jeu pour le joueur ayant joué le jeton. Désormais s'il construit un batiment par chainage il gagne X pièces d'or
private:
	//pas d'attribut

public:

	AjoutUrbanisme() : Effet("AjoutUrbanisme") {}

	~AjoutUrbanisme() = default;

	void apply(Joueur& joueur);




};



class AjoutRessourceComplexe : public Effet { // ajoute les ressources mutuellement exclusives au joueur
private:

	Ressource nomRessource; // On part du principe que l'on écrit soit Bois soit Verre, et pas les autres ressources

public:

	AjoutRessourceComplexe(Ressource ressource) : nomRessource(ressource), Effet("AjoutRessourceComplexe") {};

	~AjoutRessourceComplexe() = default;

	void apply(Joueur& joueur);


};


class AjoutPieceParBatimentJoueurActif : public Effet { // On compte le nombre de batiment concerné chez le joueur actif, et on lui attribue un nombre de pièce défini
private:

	Couleur nomBatiment; // Valide que pour Merveille, grise, marron, jaune, rouge
	int nbpiece;

public:

	AjoutPieceParBatimentJoueurActif(Couleur batiment, int nb) : nomBatiment(batiment), nbpiece(nb), Effet("AjoutPieceParBatimentJoueurActif") {};
	~AjoutPieceParBatimentJoueurActif() = default;

	void apply(Joueur& joueur);



};


class AjoutPieceParBatimentCiteMax : public Effet { // Chez le joueur ayant construit le plus de carte concerné, on les compte, et on lui ajoute un nb de pièce par batiment
private:
	// Valide que pour  griseETmarron, jaune, bleu, rouge, vert

	Couleur nomBatiment;
	int nbpiece;

public:

	AjoutPieceParBatimentCiteMax(Couleur batiment, int nb) : nomBatiment(batiment), nbpiece(nb), Effet("AjoutPieceParBatimentCiteMax") {};
	~AjoutPieceParBatimentCiteMax() = default;
	void apply(Joueur& joueur);



};

class AjoutPVParBatimentJoueurCiteMax : public Effet {
private:
	Couleur nomBatiment;
	int nbPV;

public:

	AjoutPVParBatimentJoueurCiteMax(Couleur batiment, int nb) : nomBatiment(batiment), nbPV(nb), Effet("AjoutPVParBatimentJoueurCiteMax") {};
	~AjoutPVParBatimentJoueurCiteMax() = default;
	void apply(Joueur& joueur);

};

class AjoutPVParBatimentJoueurRicheMax : public Effet {
private:
	int nbPV;

public:

	AjoutPVParBatimentJoueurRicheMax( int nb) : nbPV(nb), Effet("AjoutPVParBatimentJoueurRicheMax") {};
	~AjoutPVParBatimentJoueurRicheMax() = default;
	void apply(Joueur& joueur);

};



class AjoutRessource : public Effet {
protected:
	Ressource const nom;
	size_t quantite;
public:

	void apply(Joueur& joueur); //ajoute la ressource:quantité au joueur
	Ressource getRessource() const { return nom; }
	size_t getQuantite() const { return quantite; }
	AjoutRessource(Ressource const& n, size_t q) : nom(n), quantite(q),Effet("AjoutRessource") {}
};

class AjoutVictoire : public Effet {
protected:
	size_t point_de_victoire;
public:
	void apply(Joueur& joueur); //ajoute point de victoire aux joueurs
	AjoutVictoire(size_t pdv) : point_de_victoire(pdv), Effet("AjoutPointsVictoire") {}
	size_t getPDV() { return point_de_victoire; }

};

class AjoutSymboleScientifique : public Effet {
protected:
	const string nom_symbole;
public:
	const string getnomSymbol() { return nom_symbole; }
	AjoutSymboleScientifique(const string nom) : nom_symbole(nom), Effet("AjoutSymboleScientifique") {}
	void apply(Joueur& joueur);


};

//Fait = a corriger: au lieu de la liste, aller check dans controleur
class TirageJetonSpecial : public Effet {
	int a;
	int b;
public:
	TirageJetonSpecial(int a, int b): Effet("TirageJetonSpecial"), a(a),b(b){}
	void apply(Joueur& joueur);


};

class AjoutPVparJetons : public Effet {
	int nbPV;
public:
	AjoutPVparJetons(int nb) : nbPV(nb), Effet("AjoutPVparJetons") {};
	void apply(Joueur& joueur);
};


//vecteur de cartes 
//Fait = a corriger : peut être obtenu avec le controleur
class TirageCarteDefaussee :public Effet {
public:
	TirageCarteDefaussee() : Effet("TirageCarteDefausse"){};
	void apply(Joueur& joueur);



};

//Fait = a corriger : check dans joueur strategie
class Combat : public Effet {
protected:
	size_t bouclier;
public:
	Combat(size_t b) : bouclier(b), Effet("Combat") {}
	void apply(Joueur& joueur);


};

//Fait = a corriger : controleur peut etre récupérer automatiquement
class Rejouer : public Effet {
public:
	Rejouer() : Effet("Rejouer") {};
	void apply(Joueur& joueur);

};


class AjoutPiece : public Effet {//ajout et suppression
protected:
	int montant;
public:
	AjoutPiece(int val) : montant(val), Effet("AjoutPieces") {}
	void apply(Joueur& joueur);


};



class ajoutPieceAdversaire : public Effet {//ajout et suppression
protected:
	int montant;
public:
	ajoutPieceAdversaire(int val) : montant(val), Effet("AjoutPieceAdversaire") {}
	void apply(Joueur& joueur);


};


//Fait = a corriger : liste_carte_defauss à récupere avec getInstance() controleur
class Defausser_adversaire : public Effet {
protected:
	Couleur const couleur;
public:
    
	Defausser_adversaire(Couleur const c) : Effet("defausserAdversaire"), couleur(c) {}
	void apply(Joueur& joueur); //acceder à la liste des cartes d'un joueur puis defausser


};

class ModificationCommerce : public Effet {
protected:
	Ressource const ressource;
public:
	ModificationCommerce(Ressource const n) : ressource(n), Effet("ModificationCommerce") {}
	void apply(Joueur& joueur); //on va mettre à -1 le cout des ressources fixées


};


///////// EFFETS CONSTANT //////////////////
class EffetStrategie : public Effet {

public:
	void apply(Joueur& joueur);
};
