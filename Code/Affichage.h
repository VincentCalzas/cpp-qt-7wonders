#pragma once
#include "Carte.h"
#include <string>
#include <ostream>

void welcome();
void annonceTour(int j);
std::string ask_name(std::string personne);

void affichage_choixDesMerveille();
void affichage_Merveilles(Carte** listMerveillesChoisies, int nb);
void affichage_listCartes(Carte** listCartes, int nb);
void affichage_jeton();

int affichage_getMerveilleChoisie(int nb);

int affichage_ChoixJoueur(int dernierJoueur);

std::string affichage_getNomCarte();

int affichage_getAction(int dernierJoueur);


void afficher_infoCarte(Carte* c);

void afficher_ressourceJoueur(int j);

void affichagePlateauConflit();
void affichagePlateauScientifique();

void choixIA();
void choixExtension();
void choixIA_1();