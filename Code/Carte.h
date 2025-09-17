#pragma once
#include <string>
#include <map>
#include <iostream>
#include <cstdlib>
#include <vector>

extern class Joueur;
extern class Effet;
extern class Arbre;

extern enum class Ressource;
extern enum class Couleur;

extern enum class Age;
//verif pour class ou pas class
class Carte {
public:
	Carte(std::string nom, Couleur couleur, int prix, Age age)
		: Visible(false), Nom(nom), Couleur(couleur), chainage_requis(NULL), prix(prix), CoutDeConstruction(new int[5]), Age(age), Accessible(false), effets(new Effet*[0]), nbEffet(0) {}

	Carte(const Carte& carte) = delete;

	Carte& operator=(const Carte& c) = delete;


	~Carte(){ 
		deleteEffects();
		delete[] effets;
		delete[] CoutDeConstruction;
		
	}//rajouter le destructeur de carte.h

	void apply(Joueur& joueur);
	bool scanChainage(Joueur& joueur);

	std::string getNom() const { return Nom; }
	void setNom(std::string newNom) { Nom = newNom; }

	Couleur getCouleur() const { return Couleur; }
	void setCouleur(Couleur newColor) { Couleur = newColor; }



	Effet** getEffets() { return effets; }

	int getNbEffets() const { return nbEffet; }


    std::vector<Effet*> getEffetsConstant() { return effetsConstant; }
    std::vector<Effet*> getEffetsFin() { return effetsFin; }

	void addEffetsFin(Effet* e) { effetsFin.push_back(e); }
	void addEffetsConstant(Effet* e) { effetsConstant.push_back(e); }

	int getPrix() const { return prix; }
	void setPrix(int newPrix) { prix = newPrix; }

	int* getCoutDeConstruction() { return CoutDeConstruction; }
	void setCoutDeConstruction(int a, int b, int c, int d, int e) { 
		CoutDeConstruction[0] = a;
		CoutDeConstruction[1] = b;
		CoutDeConstruction[2] = c;
		CoutDeConstruction[3] = d;
		CoutDeConstruction[4] = e;
	}



	Carte* getChainageRequis() const { return chainage_requis; }

	void setVisible() { Visible = true; }
    bool isVisible() const { return Visible;}
	void setAccessible() { Accessible = true; }
	bool isAccessible() const { return Accessible; }

	void supprimerCarteArbre();
	void supprimerCarteArbreRacine(Arbre* racine);

	

	void resizeArrayEffect() { // Dans aucun cas on ne devra réduire la taille d'un tableau d'effets.
								// On va donc simplement aggrandir le tableau de 1 à chaque fois
		
		Effet** newArr = new Effet * [nbEffet + 1];

		for (int i = 0; i < nbEffet; ++i) {
			newArr[i] = effets[i];
		}

		delete[] effets;

		effets = newArr;
		nbEffet += 1;
	}

	virtual void addEffect(Effet* newEffect) {

		resizeArrayEffect();
		effets[nbEffet - 1] = newEffect;
	}


	void deleteEffects() {
		for (int i = 0; i < nbEffet; i++) {
			delete effets[i];

		}
	};

	void setChainageRequis(Carte* carte) {
		chainage_requis = carte;
	}

	bool getVisible() const { return Visible; }

protected:
	std::string Nom;
	Couleur Couleur;
	Carte* chainage_requis;
	int prix;
	Effet** effets;
	std::vector<Effet*> effetsFin;
	std::vector<Effet*> effetsConstant;
	int nbEffet;
	int* CoutDeConstruction;
	Age Age;
	bool Accessible;
	bool Visible;

};

// Initialise Cartes


// On construit l'ensemble des cartes  de la partie

Carte** InitialisationDeckCarteMerveille();
Carte** InitialisationDeckCarteAge1();
Carte** InitialisationDeckCarteAge2();
Carte** InitialisationDeckCarteAge3();
Carte** InitialisationDeckCarteGuilde();
void InitialisationChainages(Carte** DeckAge1, Carte** DeckAge2, Carte** DeckAge3);

