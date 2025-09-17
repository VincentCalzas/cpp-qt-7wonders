#pragma once

#include <string>
#include <iostream>
#include <vector>
//#include "Plateau.h"
//const int sizeJetons = 10;
using namespace std;

using namespace std;

extern class Effet;
extern class PlateauCartes;
extern class Defausse;
extern class Carte;

extern enum class Ressource;
extern int sizeSymboles;
extern int sizeRessources;
extern enum class Couleur;
extern class JetonsProgres;



class Joueur {
public:
	Joueur(size_t num) :ressources(new int* [sizeRessources]), numero(num), nbCartesCite(0), nbMerveilles(0),
		pieces(7), point_de_victoire(0), cite(nullptr), nbJetons(0), nom(""),
		symbolesScient(new int[sizeSymboles]), commerce(new int[sizeRessources]) {

		merveilles = new Carte*[4];
		
		for (size_t i = 0; i < sizeSymboles; i++) {
			symbolesScient[i] = 0;
		}
		for (size_t i = 0; i < sizeRessources; i++) {
			ressources[i] = new int[2];
			for (int j = 0; j < 2; j++) {
				ressources[i][j] = 0;
			}
		}
		for (size_t i = 0; i < sizeRessources; i++) {
			commerce[i] = 0;
		}
	}

	~Joueur() {
		delete[] cite;
		delete[] merveilles;
		delete[] symbolesScient;
		delete[] commerce;
		for (size_t i = 0; i < sizeRessources; i++) delete ressources[i];
		delete[] ressources;
	}

	//void achatRessource();

	int compterCarteJoueur(Couleur batiment) const;
	int getNbCartesJaunes() const;
	void ajout_carte_cite_venant_de_defausse(Carte& c);
	void ajout_carte_cite(Carte& c);
	void enlever_carte_cite(Carte* c);

	void defausserCarte(Carte& c);

	//int pickCarte(Carte& c, Joueur& j2);
	
	int compterSymbolesScient() const;
	bool verif_nb_symbole_scient() const;
	bool verif_tirage_jeton() const;

	void choixMerveilleParJoueur(Carte& c);

	bool deplacerMerveilleCite(Carte& c);

	void activeJetonProgres(JetonsProgres* jetonChoisi);

	void majCommerce(Joueur& j2);

	int calculCoutCommerce(Carte& c);

	int* choisirRessourcesAReduire(Carte* carte);

	int** get_ressource() const { return ressources; }
	int* get_symbolesScient() const { return symbolesScient; }
	int get_pdv() const { return point_de_victoire; }
	void set_pdv(int val) { point_de_victoire = val; }
	void add_pvd(int val) { point_de_victoire += val;
	if (point_de_victoire < 0) point_de_victoire = 0;
	}
	size_t getNumero() const { return numero; }
	int getPieces() const { return pieces; }
	int getnbMerveilles() const { return nbMerveilles; }

	void setPieces(int val) { pieces = val; }
	void addPieces(int val) {
		pieces += val;
		if (pieces < 0) pieces = 0;	}

	
	
	unsigned int getNbJeton() const { return nbJetons; }
	unsigned int getNbCartes() const { return nbCartesCite; }
	void setNbCartes(int val) { nbCartesCite += val; }
	int* getCommerce() { return commerce; }
	Carte** getCite() { return cite; }
 	//void construire (std::string nom_carte);
	bool construire2(Carte* c);
	bool construireSansApply(Carte* carte);

	bool construireMerveille(Carte* carte);



	bool getReducMerveille() { return ReducMerveille; }
	bool getReducBatBleu() { return ReducBatBleu; }
	bool getDonneCommerce() { return DonneCommerce; }
	size_t getStrategie() { return Strategie; }
	bool getUrbanisme() { return Urbanisme; }
	bool getReglePVMerveille() { return ReglePVMerveille; }
	bool getReglePVJeton() { return ReglePVJeton; }
	bool getReglePVPiece() { return ReglePVPiece; }
	bool getReglePVMarronETGrise() { return ReglePVMarronETGrise; }
	bool getReglePVBleu() { return ReglePVBleu; }
	bool getReglePVJaune() { return ReglePVJaune; }
	bool getReglePVRouge() { return ReglePVRouge; }
	bool getReglePVVert() { return ReglePVVert; }
	Carte** getMerveilles() { return merveilles; }
	Carte** getCite() const { return cite;  }
	std::vector<JetonsProgres*> const getJetons() { return jetons; }




	void SetReducMerveille(bool x) { ReducMerveille = x; }
	void SetReducBatBleu(bool x) { ReducBatBleu = x; }
	void SetDonneCommerce(bool x) { DonneCommerce = x; }
	void SetStrategie(size_t x) { Strategie = x; }
	void SetUrbanisme(bool x) { Urbanisme = x; }
	void SetReglePVMerveille(bool x) { ReglePVMerveille = x; }
	void SetReglePVJeton(bool x) { ReglePVJeton = x; }
	void SetReglePVPiece(bool x) { ReglePVPiece = x; }
	void SetReglePVMarronETGrise(bool x) { ReglePVMarronETGrise = x; }
	void SetReglePVBleu(bool x) { ReglePVBleu = x; }
	void SetReglePVJaune(bool x) { ReglePVJaune = x; }
	void SetReglePVRouge(bool x) { ReglePVRouge = x; }
	void SetReglePVVert(bool x) { ReglePVVert = x; }

	void SetRessources(int ressource, int type, int val) {
		int ressource_actuelle = ressources[ressource][type];
		ressources[ressource][type] = ressource_actuelle + val;
	}
	void choisirJetonProgres();
	void addSymboleScient(std::string nom);

	void setNom(std::string n) { nom = n; }
	std::string getNom() { return nom; }


private:
	size_t numero;
	std::string nom;
	Carte** cite;
	int pieces;
	int point_de_victoire;
	Carte** merveilles;
	int* symbolesScient;
	std::vector<JetonsProgres*> jetons;
	int** ressources; //ressources des cartes marrons et grise dans : ressources[nomRessource][0]
	int* commerce;//prix d'achat d'une ressource en pièce pour un joueur : 1:bois, 2:argile, 3:pierre, 4:verre, 5:papyrus
	unsigned int nbMerveilles;
	unsigned int nbCartesCite;
	unsigned int nbJetons;

	bool ReducMerveille = false;
	bool ReducBatBleu = false;
	bool DonneCommerce = false;
	size_t Strategie = 0;
	bool Urbanisme = false;
	bool ReglePVMerveille = false;
	bool ReglePVJeton = false;
	bool ReglePVPiece = false;
	bool ReglePVMarronETGrise = false;
	bool ReglePVBleu = false;
	bool ReglePVJaune = false;
	bool ReglePVRouge = false;
	bool ReglePVVert = false;

};

class JetonsProgres {

public:


	void apply(Joueur& joueur);
	std::string getNom() const { return nom; }
	JetonsProgres(const std::string& n, int nb) :nom(n), nbEffet(nb) {}





	//void resizeArrayEffect() { // Dans aucun cas on ne devra réduire la taille d'un tableau d'effets.
	//	// On va donc simplement aggrandir le tableau de 1 à chaque fois

	//	Effet** newArr = new Effet * [nbEffet + 1];

	//	for (int i = 0; i < nbEffet; ++i) {
	//		newArr[i] = effets[i];
	//	}

	//	delete[] effets;

	//	effets = newArr;
	//	nbEffet += 1;
	//}

	virtual void addEffect(Effet* newEffect) {
		effets.push_back(newEffect);
	}


	void deleteEffects() {
		for (int i = 0; i < nbEffet; i++) {
			delete effets[i];

		}
	};




private:
	
	std::string nom;
	std::vector<Effet*> effets;
	int nbEffet;


};

JetonsProgres* RecupJetonNom(std::string name, JetonsProgres** liste, int size);
JetonsProgres** InitialisationJetonProgres();
