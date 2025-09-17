#pragma once
#include <vector>
#include <iostream>
#include <string>
#include <cstdlib> 
#include <map>
#include <queue>


extern class Carte;
extern class EspaceDeJeu;
extern class Joueur;
extern class JetonsProgres;
extern class Arbre;
extern class WidgetChoixMerveille;
extern class QT_7Wapp;

class Controleur {

private:
	friend WidgetChoixMerveille;
	friend QT_7Wapp;
	size_t ia = 0;
	size_t ia_1 = 0;
	size_t ia_compl = 0;
	Joueur* joueur1;
	Joueur* joueur2;
	EspaceDeJeu* espaceDeJeu;
	Carte** listAge1;
	Carte** listAge2;
	Carte** listAge3;
	Carte** listGuilde;
	Carte** listMerveille;
	JetonsProgres** listJetonsProgres;
	std::vector<JetonsProgres*> defausseJetonsProgres;
	size_t liste_choix_tour = 3;
	int dernierJoueur;

	int nb_Age1;
	int nb_Age2;
	int nb_Age3;
	int nb_Guilde;
	int nb_Merveille;
	int nb_Merveilles_baties = 0;
	int currentAge;
	int nb_Jetons;

	Controleur();

	~Controleur() {
		delete joueur1;
		delete joueur2;
		delete espaceDeJeu;
		delete listJetonsProgres;
		//delete all the cards from all the lists except listGuilde

	}

	Controleur(const Controleur& p) = delete;
	// init espace de Jeu directement, appel au constructeur de l'espace de jeu
	// appel aux autres fonctions de Init: initialisation des cartes
	// initialisation des set de jeu de cartes

	const Controleur& operator=(const Controleur& p) = delete;

	void creePaquetCarte();


	void choixMerveille(int id_premierJoueur);
	void choixMerveilleTour(int id_premierJoueur, int nb_MerveilleRestante);
	Carte** choisi4Merveilles(int nb_Merveille);
	Carte* affichageChoixMerveillesJoueur(Joueur* j);


	//Tour
	int choixDuJoueur(int id_joueur);
	bool jouerCurrentAge();
	size_t actionJoueur(int nbjoueur, Carte* carte_choisie);

	//void choixCarteBatiment(Joueur& j);

	
	std::vector<Carte*> liste_accessible;
	int nb_carteJoue = 0;

public:
	bool checkFinPartie();
	int compterPointsJoueur(int j);
	int compterPointsJoueurBleu(int j);

	int getNbCarteJouees() { return nb_carteJoue; }
	void add1NbCarteJouees() { nb_carteJoue++; }
	void setNbCarteJouees(int i) { nb_carteJoue = i; }

	size_t getListe_choix_tour() const {return liste_choix_tour;}
	void setListe_choix_tour(size_t val) { liste_choix_tour = val; }
	std::vector<Carte*> getListe_accessible() { return liste_accessible; }
	void setListe_accessible(Carte* c) { liste_accessible.push_back(c); }
	void viderListe_accessible() {liste_accessible.clear(); }
	size_t getIa() const { return ia; }
	void setIa(size_t val) { ia = val; }

	size_t getIa1() const { return ia_1; }
	void setIa1(size_t val) { ia_1 = val; }

	size_t getIaCompl() const { return ia_compl; }
	void setIaCompl(size_t val) { ia_compl = val; }

	void setAge(int i) { currentAge = i; }

	static Controleur& getInstance() {
		static Controleur instance;
		return instance;

	} // TODO: a definir dans le .cpp ?

	void init_game();
	void init_gameInterface();
	void game_test();
	void initJetonsProgres();


	bool tourJoueur(int j);

	Joueur* getJoueur1() { return joueur1; }
	Joueur* getJoueur2() { return joueur2; }
	Joueur* getJoueur(int id) {
		if (id == 2) return joueur2;
		return joueur1;
	}
	Joueur* getJoueurInactif() {
		int j = dernierJoueur % 2 + 1;
		return getJoueur(j);
	}
	int getDernierJoueur() { return dernierJoueur; }


	EspaceDeJeu* getEspaceDeJeu() { return espaceDeJeu; }

	// get the list of the cards
	Carte** getListBatimentAge1() { return listAge1; };
	Carte** getListBatimentAge2() { return listAge2; };
	Carte** getListBatimentAge3() { return listAge3; };
	Carte** getListMerveille() { return listMerveille; };
	JetonsProgres** getListJetonsProgres() { return listJetonsProgres; }


	unsigned int getAge() { return currentAge; }
    unsigned int setAge(unsigned int n) { currentAge = n;}
	void setnextAge() { currentAge++; }
	Arbre* trouverDansArbre(Arbre* racine, std::string nom_carte);
	Arbre* chercherCarte(const std::string& nom_carte); //renvoie un arbre 
	void ActuArbre(); //cette methode est a utiliser pour actu l'arbre
	Arbre* ActuAbr(Arbre* racine);

	int get_nb_jetons() { return nb_Jetons; }
	void ajoutJetonsProgresDefausse(JetonsProgres* j) {
		defausseJetonsProgres.push_back(j);
	}
	std::vector<JetonsProgres*> getDefausseJetonsProgres() { return defausseJetonsProgres; }

	void removeJetonsProgresDefausse(JetonsProgres* j) {
		for (int i = 0; i < defausseJetonsProgres.size(); i++) {
			JetonsProgres* jeton = defausseJetonsProgres[i];

			if (jeton == j) {
				defausseJetonsProgres[i] = defausseJetonsProgres.back();
				defausseJetonsProgres.pop_back();
				break;
			}
		}
	}
	void removeJetonsProgres(JetonsProgres* j) {
		for (int i = 0; i < nb_Jetons; i++) {
			JetonsProgres* jeton = listJetonsProgres[i];
			if (jeton == j) {
				listJetonsProgres[i] = listJetonsProgres[nb_Jetons];
				listJetonsProgres[nb_Jetons] = nullptr;
				nb_Jetons--;
				ajoutJetonsProgresDefausse(jeton);
				break;
			}
		}
	}

	void setDernierJoueur(int j) { dernierJoueur = j; };


//Toutes les instances sont initialisés à partir du moment où le controleur est crée en faisant un appel successif aux constructeurs de chaque classe
	void initCarte();

    void initMerveille();
};

// get a specific card by name
Carte* getCarte(Carte** listCarte, size_t len, std::string nomCarte);

// remove a specific card from a list
void enleverCarteListe(Carte** listCarte, size_t len, Carte* carte);

void shuffle(Carte** listCarte, size_t len);
void shuffle(JetonsProgres** listJeton, size_t len);
