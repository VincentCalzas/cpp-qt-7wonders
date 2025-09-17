#pragma once
#include <vector>
#include <string>
extern class JetonsProgres;
extern class Carte;
extern class Arbre;
using namespace std;


class PlateauScientifique {
public:
	PlateauScientifique() {
		list_jetonsProgres = new JetonsProgres * [5];
		nb_jetonsProgres =0 ;
		
		//init_jetonsProgres(); // appel au controleur lors de la création du controleur => Erreur
	};
	~PlateauScientifique() {
		for (size_t i = 0; i < nb_jetonsProgres; ++i) {
            		delete list_jetonsProgres[i];
        	}
        	delete[] list_jetonsProgres;
	};
	PlateauScientifique(const PlateauScientifique& p) = delete;
	PlateauScientifique& operator=(const PlateauScientifique& p) = delete;
	void ajout_jetonsProgres(JetonsProgres* j);
	void suppression_jetonsProgres( JetonsProgres* j);
	void init_jetonsProgres();
	size_t getNbJetons(){ return nb_jetonsProgres; }

	JetonsProgres** getListJetonsProgres() { return list_jetonsProgres; }


private:
	// TODO appeler la bonne classe jetons pour créer le tableau
	JetonsProgres** list_jetonsProgres;
	JetonsProgres** liste_jetons;
	size_t nb_jetonsProgres;

};

class PlateauConflit {
public:
	PlateauConflit() : position(0) {};
	~PlateauConflit() = default;
	PlateauConflit(const PlateauConflit& p) = delete;
	PlateauConflit& operator=(const PlateauConflit& p) = delete;


	bool check_victoireMilitaire() {
		if (abs(position) >= 9) {
			return true;
		}
		else
		{
			return false;
		}
	}

	// negatif = avancer vers joueur 1, positif = avancer vers joueur 2, mené
	void avancer_PionJ1(size_t val);
	void avancer_PionJ2(size_t val);

	int getPosition() { return position; }
	int getJoueurMene() { //mené, joueur perdant
		if (position < 0) {
			return 1;
		}
		else if (position > 0) {
			return 2;
		}
		else {
			return 0;
		}
	}

private:

	int position = 0; // TODO ajouter type à l'UML
	// 0 indique que le jetons militaire est toujours en place
	// represente -2 et -5 pièces si mis à 0
	int memoirePositionJ1[3] = { 0, 0,0 };
	int memoirePositionJ2[3] = { 0, 0,0 };

};

class Defausse {
public:
	void ajout_carte_defausse(Carte* c);

	Defausse() = default;
	~Defausse() = default;
	Defausse(const Defausse& d) = delete;
	Defausse& operator=(const Defausse& d) = delete;


	Carte* suppression_carte_defausse(string nom); //TODO modifier input UML
	void ajout_jetonsProgres_defausse(JetonsProgres* j);
	vector<JetonsProgres*>  getJetonsProgres() { return list_jetonDefausse; }
	vector<Carte*> getCartes() { return list_carteDefausse; }

	//void construire_defausse(Joueur& j, Carte* const Carte* tab); // SYNTAX passer un tableau the pointeur const ?

private:
	vector<Carte*> list_carteDefausse;
	vector<JetonsProgres*> list_jetonDefausse;

};


class PlateauCartes {
public:
	PlateauCartes() = default;
	~PlateauCartes() = default;
	PlateauCartes(const PlateauCartes& p) = delete;
	PlateauCartes& operator=(const PlateauCartes& p) = delete;
	/*void update_carteCachees();
	void update_carteVisibles();*/
	void InitAge();

	void actualiser(Arbre* parent);
	void actualiser_age();
	void actualiser_ageI();
	void actualiser_ageII();
	void actualiser_ageIII();



	void construire_age();
	void construire_ageI();
	void construire_ageII();
	void construire_ageIII();


	void afficher_age();
	void afficher_ageI();
	void afficher_ageII();
	void afficher_ageIII();

	Arbre* getArbre_ageI(std::string nom);
	Arbre* getArbre_ageII(std::string nom);
	Arbre* getArbre_ageIII(std::string nom);

	Arbre* getArbre(std::string nom_carte);


	std::vector<Carte*> getAccessible_ageI();
	std::vector<Carte*> parcoursArbre();

	Arbre* get_racine11() { return racine11; }
	Arbre* get_racine12() { return racine12; }

	Arbre* get_racine21() { return racine21; }
	Arbre* get_racine22() { return racine22; }
	Arbre* get_racine23() { return racine23; }
	Arbre* get_racine24() { return racine24; }
	Arbre* get_racine25() { return racine25; }
	Arbre* get_racine26() { return racine26; }

	Arbre* get_racine31() { return racine31; }
	Arbre* get_racine32() { return racine32; }
	bool isLeaf(Arbre* arbre);
	std::vector<Carte*> getAccessible_age();
	

private:
	Arbre* racine11;
	Arbre* racine12; //chez moi ça me met unknow type donc a voir
	// ou stockage en file/pile a voir ou chaqune aurait les racines des abres
	Arbre* racine21;
	Arbre* racine22;
	Arbre* racine23;
	Arbre* racine24;
	Arbre* racine25;
	Arbre* racine26;

	Arbre* racine31;
	Arbre* racine32;
	

	//std::vector<Carte*> listeCartes[85]; // liste ou on initialise tout nos carte après création
	//std::vector<Carte*> listeCartesI[20];
	//std::vector<Carte*> listeCartesII[20];
	//std::vector<Carte*> listeCartesIII[20];

};
class EspaceDeJeu {

private:
	PlateauCartes* plateauCartes;
	PlateauScientifique* plateauScientifique;
	PlateauConflit* plateauConflit;
	Defausse* defausse;

public:
	EspaceDeJeu() : plateauCartes(new PlateauCartes),
	plateauConflit(new PlateauConflit),
	defausse(new Defausse),
	plateauScientifique(new PlateauScientifique) {};

	~EspaceDeJeu() {
		delete plateauCartes;
		delete plateauScientifique;
		delete plateauConflit;
		delete defausse;
	};
	const EspaceDeJeu& operator=(const EspaceDeJeu&) = delete;
	EspaceDeJeu(const EspaceDeJeu&) = delete;

	PlateauCartes& getPlateauCartes() { return *plateauCartes; }
	PlateauConflit& getPlateauConflit() { return *plateauConflit; }
	PlateauScientifique& getPlateauScientifiquet() { return *plateauScientifique; }
	Defausse& getDefausse() { return *defausse; }


};



class Arbre {
public:
    ~Arbre(){
        delete fils_gauche;
        delete fils_droit;
    };

    Arbre* getfils_gauche() const {return fils_gauche;}

    Arbre* getfils_droit() const {return fils_droit;}

    int getprofondeur() const {return profondeur;}

    void setfils_gauche(Arbre *fils) { fils_gauche = (fils); }

    void setfils_droit(Arbre *fils) { fils_droit = (fils); }

    void racine(Arbre *fils) { fils_gauche = (fils); }
	void setfrere_droit(Arbre* fils) { fils_droit = (fils); }


    Carte* getCarte() const {return carte;}
	void resetCarte() { carte = nullptr; }


    Arbre(Carte* c = nullptr, Arbre* fg = nullptr, Arbre* fd = nullptr, int p = 0,Arbre* fdd= nullptr)
            : carte(c), fils_gauche(fg), fils_droit(fd), profondeur(p),frere_droit(fdd) {}


protected:

    Carte* carte;
    Arbre* fils_gauche;
    Arbre* fils_droit;
	Arbre* frere_droit;
    int profondeur;

};
