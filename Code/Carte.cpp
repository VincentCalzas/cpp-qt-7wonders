#pragma once
#include "Carte.h"
#include "effet.h"
#include "Controleur.h"
#include "Plateau.h"
#include "joueur.h"
#include "main.h"

int sizeSymboles = 7;
int sizeJetons = 10;
int sizeRessources = 5;

int indice_ressource(Ressource const& r) {
    if (r == Ressource::Bois) {
        return 0;
    }
    else if (r == Ressource::Argile) {
        return 1;
    }
    else if (r == Ressource::Pierre) {
        return 2;
    }
    else if (r == Ressource::Verre) {
        return 3;
    }
    else if (r == Ressource::Papyrus) {
        return 4;
    }
    else {
        return -1;
    }
}
//
int indice_symbole_s(const std::string nom) {
    if (nom == "globe") {
        return 0;
    }
    else if (nom == "balance") {
        return 1;
    }
    else if (nom == "cadran") {
        return 2;
    }
    else if (nom == "mortier") {
        return 3;
    }
    else if (nom == "charpente") {
        return 4;
    }
    else if (nom == "plume") {
        return 5;
    }
    else if (nom == "roue") {
        return 6;
    }
    else {
        return -1;
    }
}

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


bool Carte::scanChainage(Joueur& joueur){
    Carte** cite_temp = joueur.getCite();
    unsigned int nbCartes = joueur.getNbCartes();
    for (unsigned int i = 0; i<nbCartes; i++ ){
        if (getChainageRequis() == cite_temp[i]) {
            return true;
        }
    }
    return false;
}

void Carte::apply(Joueur& joueur) {
    for (size_t i = 0; i < nbEffet; i++) {
        effets[i]->apply(joueur);
    }
}

//void QT_7Wapp::applyQT(Joueur& joueur) { // a mettre dans construire 3 à la place de apply
//    for (size_t i = 0; i < nbEffet; i++) {
//        //comparaison nom
//        // switch
//
//
//
//        sinon
//            effets[i]->apply(joueur);
//    }
//}



void Carte::supprimerCarteArbre() {
    Arbre* arbre_carte_choisi = Controleur::getInstance().chercherCarte(Nom);
    Carte* carte_choisie = arbre_carte_choisi->getCarte();
    arbre_carte_choisi->resetCarte();

    /*if (Controleur::getInstance().getAge() == 1) {
        Arbre* racine = PlateauCartes::get_racine11();
        supprimerCarteArbreRacine(racine);

        racine = PlateauCartes::get_racine12();
        supprimerCarteArbreRacine(racine);
    }

    if (Controleur::getInstance().getAge() == 2) {
        Arbre* racine = PlateauCartes::get_racine21();
        supprimerCarteArbreRacine(racine);

        racine = PlateauCartes::get_racine22();
        supprimerCarteArbreRacine(racine);

        racine = PlateauCartes::get_racine23();
        supprimerCarteArbreRacine(racine);

        racine = PlateauCartes::get_racine24();
        supprimerCarteArbreRacine(racine);

        racine = PlateauCartes::get_racine25();
        supprimerCarteArbreRacine(racine);

        racine = PlateauCartes::get_racine26();
        supprimerCarteArbreRacine(racine);

    }

    if (Controleur::getInstance().getAge() == 3) {
        Arbre* racine = PlateauCartes::get_racine31();
        supprimerCarteArbreRacine(racine);

        racine = PlateauCartes::get_racine32();
        supprimerCarteArbreRacine(racine);
    }*/




}

void Carte::supprimerCarteArbreRacine(Arbre* racine) {

    if (racine->getfils_gauche() != nullptr) {
        if (racine->getfils_gauche()->getCarte() == this) {
            delete racine->getfils_gauche();
            racine->setfils_gauche(nullptr);
        } else {
            this->supprimerCarteArbreRacine(racine->getfils_gauche());
        }
    }
    if (racine->getfils_droit() != nullptr) {
        if (racine->getfils_droit()->getCarte() == this) {
            delete racine->getfils_droit();
            racine->setfils_droit(nullptr);
        } else {
            this->supprimerCarteArbreRacine(racine->getfils_droit());
        }
    }
}



// Initialise Cartes


// On construit l'ensemble des cartes  de la partie


Carte** InitialisationDeckCarteMerveille() {

    Carte** TableauMerveilles = new Carte * [12];


    Carte* LeCircusMaximus = new Carte("Le Circus Maximus", Couleur::Merveille, 0, Age::Age0);
    LeCircusMaximus->setCoutDeConstruction( 1, 0, 2, 1, 0 );// Bois, Argile, pierre, verre, papyrus
    //Le joueur place dans la défausse une carte grise (produit manufacturé)  desonchoixconstruiteparsonadversaire.
    Defausser_adversaire* defausseCircusMaximus = new Defausser_adversaire(Couleur::Grise);
    defausseCircusMaximus->setNom("defausseCircusMaximus");
    Combat* combatCircusMaximus = new Combat(1);
    AjoutVictoire* PVCircusMaximus = new AjoutVictoire(3);
    LeCircusMaximus->addEffect(defausseCircusMaximus);
    LeCircusMaximus->addEffect(combatCircusMaximus);
    LeCircusMaximus->addEffect(PVCircusMaximus);
    TableauMerveilles[0] = LeCircusMaximus;



    Carte* LeColosse = new Carte("Le Colosse", Couleur::Merveille, 0, Age::Age0);
    LeColosse->setCoutDeConstruction( 0, 3, 0, 1, 0 );
    Combat* combatLeColosse = new Combat(2);
    AjoutVictoire* PVLeColosse = new AjoutVictoire(3);
    LeColosse->addEffect(combatLeColosse);
    LeColosse->addEffect(PVLeColosse);
    TableauMerveilles[1] = LeColosse;


    Carte* LeGrandPhare = new Carte("Le Grand Phare", Couleur::Merveille, 0, Age::Age0);
    LeGrandPhare->setCoutDeConstruction( 1, 0, 1, 0, 2 );
    AjoutRessourceComplexe* ResssourceLeGrandPhare = new AjoutRessourceComplexe(Ressource::Bois);
    AjoutVictoire* PVLeGrandPhare = new AjoutVictoire(4);
    LeGrandPhare->addEffect(ResssourceLeGrandPhare);
    LeGrandPhare->addEffect(PVLeGrandPhare);
    TableauMerveilles[2] = LeGrandPhare;


    Carte* LesJardinsSuspendus = new Carte("Les Jardins Suspendus", Couleur::Merveille, 0, Age::Age0);
    LesJardinsSuspendus->setCoutDeConstruction( 2, 0, 0, 1, 1 );
    Rejouer* RejouerLesJardinsSuspendus = new Rejouer();
    AjoutPiece* PieceLesJardinsSuspendus = new AjoutPiece(6);
    AjoutVictoire* PVLesJardinsSuspendus = new AjoutVictoire(3);
    LesJardinsSuspendus->addEffect(RejouerLesJardinsSuspendus);
    LesJardinsSuspendus->addEffect(PieceLesJardinsSuspendus);
    LesJardinsSuspendus->addEffect(PVLesJardinsSuspendus);
    TableauMerveilles[3] = LesJardinsSuspendus;



    Carte* LaGrandeBibliotheque = new Carte("La Grande Bibliotheque", Couleur::Merveille, 0, Age::Age0);
   /* Le joueur tire aléatoirement 3 jetons Progrès parmi ceux écartés au
       débutdepartie.Ilenchoisitunet remet les2autresdanslaboîte.
       Cette Merveillerapporte4pointsdevictoire.*/
    LaGrandeBibliotheque->setCoutDeConstruction( 3, 0, 0, 1, 1 );
    TirageJetonSpecial* TirageJetonLaGrandeBibliotheque = new TirageJetonSpecial(3,1);
    TirageJetonLaGrandeBibliotheque->setNom("TirageJetonLaGrandeBibliotheque");
    AjoutVictoire* PVLaGrandeBibliotheque = new AjoutVictoire(4);
    LaGrandeBibliotheque->addEffect(TirageJetonLaGrandeBibliotheque);
    LaGrandeBibliotheque->addEffect(PVLaGrandeBibliotheque);
    TableauMerveilles[4] = LaGrandeBibliotheque;



    Carte* LeMausolee = new Carte("Le Mausolee", Couleur::Merveille, 0, Age::Age0);
    LeMausolee->setCoutDeConstruction( 0, 2, 0, 2, 1 );
    TirageCarteDefaussee* TirageDefausseLeMausolee = new TirageCarteDefaussee();
    TirageDefausseLeMausolee->setNom("TirageDefausseLeMausolee");
    AjoutVictoire* PVLeMausolee = new AjoutVictoire(2);
    LeMausolee->addEffect(TirageDefausseLeMausolee);
    LeMausolee->addEffect(PVLeMausolee);
    TableauMerveilles[5] = LeMausolee;



    Carte* LePiree = new Carte("Le Piree", Couleur::Merveille, 0, Age::Age0);
    LePiree->setCoutDeConstruction( 2, 1, 1, 0, 0 );
    AjoutRessourceComplexe* ResssourceLePiree = new AjoutRessourceComplexe(Ressource::Verre);
    AjoutVictoire* PVLePiree = new AjoutVictoire(2);
    LePiree->addEffect(ResssourceLePiree);
    LePiree->addEffect(PVLePiree);
    TableauMerveilles[6] = LePiree;


    Carte* LesPyramides = new Carte("Les Pyramides", Couleur::Merveille, 0, Age::Age0);
    LesPyramides->setCoutDeConstruction( 0, 0, 3, 0, 1 );
    AjoutVictoire* PVLesPyramides = new AjoutVictoire(9);
    LesPyramides->addEffect(PVLesPyramides);
    TableauMerveilles[7] = LesPyramides;


    Carte* LeSphinx = new Carte("Le Sphinx", Couleur::Merveille, 0, Age::Age0);
    LeSphinx->setCoutDeConstruction( 0, 1, 1, 2, 0 );
    Rejouer* RejouerLeSphinx = new Rejouer(/*Controleur & c*/);
    AjoutVictoire* PVLeSphinx = new AjoutVictoire(6);
    LeSphinx->addEffect(RejouerLeSphinx);
    LeSphinx->addEffect(PVLeSphinx);
    TableauMerveilles[8] = LeSphinx;

    Carte* LaStatuedeZeus = new Carte("La Statue de Zeus", Couleur::Merveille, 0, Age::Age0);
    LaStatuedeZeus->setCoutDeConstruction( 1, 1, 1, 0, 2 );
    Defausser_adversaire* defausseLaStatuedeZeus = new Defausser_adversaire(Couleur::Marron);
    defausseLaStatuedeZeus->setNom("defausseLaStatuedeZeus");
    Combat* combatLaStatuedeZeus = new Combat(1);
    AjoutVictoire* PVLaStatuedeZeus = new AjoutVictoire(3);
    LaStatuedeZeus->addEffect(defausseLaStatuedeZeus);
    LaStatuedeZeus->addEffect(combatLaStatuedeZeus);
    LaStatuedeZeus->addEffect(PVLaStatuedeZeus);
    TableauMerveilles[9] = LaStatuedeZeus;


    Carte* LeTempledArtemis = new Carte("Le Temple d Artemis", Couleur::Merveille, 0, Age::Age0);
    LeTempledArtemis->setCoutDeConstruction( 1, 0, 1, 1, 1 );
    Rejouer* RejouerLeTempledArtemis = new Rejouer(/*Controleur & c*/);
    AjoutPiece* PieceLeTempledArtemis = new AjoutPiece(12);
    LeTempledArtemis->addEffect(RejouerLeTempledArtemis);
    LeTempledArtemis->addEffect(PieceLeTempledArtemis);
    TableauMerveilles[10] = LeTempledArtemis;


    Carte* LaViaAppia = new Carte("La Via Appia", Couleur::Merveille, 0, Age::Age0);
    LaViaAppia->setCoutDeConstruction( 0, 2, 2, 0, 1 );
    Rejouer* RejouerLaViaAppia = new Rejouer();
    AjoutPiece* PieceLaViaAppia = new AjoutPiece(3);
    ajoutPieceAdversaire* PertePiece = new ajoutPieceAdversaire(-3);
    AjoutVictoire* PVLaViaAppia = new AjoutVictoire(3);
    LaViaAppia->addEffect(RejouerLaViaAppia);
    LaViaAppia->addEffect(PieceLaViaAppia);
    LaViaAppia->addEffect(PertePiece);
    LaViaAppia->addEffect(PVLaViaAppia);
    TableauMerveilles[11] = LaViaAppia;


    return TableauMerveilles;
}



Carte** InitialisationDeckCarteAge1() {

    Carte** TableauAge1 = new Carte * [23];


    Carte* Chantier = new Carte("Chantier", Couleur::Marron, 0, Age::Age1);
    Chantier->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceChantier = new AjoutRessource(Ressource::Bois, 1); //  0 = Bois
    Chantier->addEffect(ResssourceChantier);
    TableauAge1[0] = Chantier;


    Carte* Exploitation = new Carte("Exploitation", Couleur::Marron, 1, Age::Age1);
    Exploitation->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceExploitation = new AjoutRessource(Ressource::Bois, 1); //  0 = Bois
    Chantier->addEffect(ResssourceExploitation);
    TableauAge1[1] = Exploitation;


    Carte* BassinArgileux = new Carte("Bassin Argileux", Couleur::Marron, 0, Age::Age1);
    BassinArgileux->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceBassinArgileux = new AjoutRessource(Ressource::Argile, 1); //  1 = Argile
    BassinArgileux->addEffect(ResssourceBassinArgileux);
    TableauAge1[2] = BassinArgileux;

    Carte* Cavite = new Carte("Cavite", Couleur::Marron, 1, Age::Age1);
    Cavite->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceCavite = new AjoutRessource(Ressource::Argile, 1); //  1 = Argile
    Cavite->addEffect(ResssourceCavite);
    TableauAge1[3] = Cavite;


    Carte* Gisement = new Carte("Gisement", Couleur::Marron, 0, Age::Age1);
    Gisement->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceGisement = new AjoutRessource(Ressource::Pierre, 1); //  2 = Pierre
    Gisement->addEffect(ResssourceGisement);
    TableauAge1[4] = Gisement;

    Carte* Mine = new Carte("Mine", Couleur::Marron, 1, Age::Age1);
    Mine->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceMine = new AjoutRessource(Ressource::Pierre, 1); //  2 = Pierre
    Mine->addEffect(ResssourceMine);
    TableauAge1[5] = Mine;


    Carte* Verrerie = new Carte("Verrerie", Couleur::Grise, 1, Age::Age1);
    Verrerie->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceVerrerie = new AjoutRessource(Ressource::Verre, 1); //  3 = Verre
    Verrerie->addEffect(ResssourceVerrerie);
    TableauAge1[6] = Verrerie;


    Carte* Presse = new Carte("Presse", Couleur::Grise, 1, Age::Age1);
    Presse->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourcePresse = new AjoutRessource(Ressource::Papyrus, 1); //  4 = Papyrus
    Presse->addEffect(ResssourcePresse);
    TableauAge1[7] = Presse;


    Carte* TourdeGarde = new Carte("Tour de Garde", Couleur::Rouge, 0, Age::Age1);
    TourdeGarde->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    Combat* combatTourdeGarde = new Combat(1);
    TourdeGarde->addEffect(combatTourdeGarde);
    TableauAge1[8] = TourdeGarde;


    Carte* Ecuries = new Carte("Ecuries", Couleur::Rouge, 0, Age::Age1);
    Ecuries->setCoutDeConstruction( 1, 0, 0, 0, 0 );
    Combat* combatEcuries = new Combat(1);
    Ecuries->addEffect(combatEcuries);
    TableauAge1[9] = Ecuries;

    Carte* Caserne = new Carte("Caserne", Couleur::Rouge, 0, Age::Age1);
    Caserne->setCoutDeConstruction( 0, 1, 0, 0, 0 );
    Combat* combatCaserne = new Combat(1);
    Caserne->addEffect(combatCaserne);
    TableauAge1[10] = Caserne;


    Carte* Palissade = new Carte("Palissade", Couleur::Rouge, 2, Age::Age1);
    Palissade->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    Combat* combatPalissade = new Combat(1);
    Palissade->addEffect(combatPalissade);
    TableauAge1[11] = Palissade;

    Carte* Atelier = new Carte("Atelier", Couleur::Vert, 0, Age::Age1);
    Atelier->setCoutDeConstruction( 0, 0, 0, 0, 1 );
    AjoutVictoire* PVAtelier = new AjoutVictoire(1);
    Atelier->addEffect(PVAtelier);
    AjoutSymboleScientifique* AjoutsymboleAtelier = new AjoutSymboleScientifique("charpente");
    Atelier->addEffect(AjoutsymboleAtelier);
    TableauAge1[12] = Atelier;


    Carte* Apothicaire = new Carte("Apothicaire", Couleur::Vert, 0, Age::Age1);
    Apothicaire->setCoutDeConstruction( 0, 0, 0, 1, 0 );
    AjoutVictoire* PVApothicaire = new AjoutVictoire(1);
    Apothicaire->addEffect(PVApothicaire);
    AjoutSymboleScientifique* Ajoutsymboleapothicaire = new AjoutSymboleScientifique("roue");
    Apothicaire->addEffect(Ajoutsymboleapothicaire);
    TableauAge1[13] = Apothicaire;


    Carte* Scriptorium = new Carte("Scriptorium", Couleur::Vert, 2, Age::Age1);
    Scriptorium->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutSymboleScientifique* Ajoutsymbolescript = new AjoutSymboleScientifique("plume");
    Scriptorium->addEffect(Ajoutsymbolescript);
    TableauAge1[14] = Scriptorium;


    Carte* Officine = new Carte("Officine", Couleur::Vert, 2, Age::Age1);
    Officine->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutSymboleScientifique* Ajoutsymbole = new AjoutSymboleScientifique("mortier");
    Officine->addEffect(Ajoutsymbole);
    TableauAge1[15] = Officine;


    Carte* DepotdePierre = new Carte("Depot de Pierre", Couleur::Jaune, 3, Age::Age1);
    DepotdePierre->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    ModificationCommerce* ModifCommerceDepotdePierre = new ModificationCommerce(Ressource::Pierre); // 2 = Pierre
    DepotdePierre->addEffect(ModifCommerceDepotdePierre);
    TableauAge1[16] = DepotdePierre;


    Carte* DepotdArgile = new Carte("Depot d Argile", Couleur::Jaune, 3, Age::Age1);
    DepotdArgile->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    ModificationCommerce* ModifCommerceDepotdArgile = new ModificationCommerce(Ressource::Argile); // 1 = Argile
    DepotdArgile->addEffect(ModifCommerceDepotdArgile);
    TableauAge1[17] = DepotdArgile;


    Carte* DepotdeBois = new Carte("Depot de Bois", Couleur::Jaune, 3, Age::Age1);
    DepotdeBois->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    ModificationCommerce* ModifCommerceDepotdeBois = new ModificationCommerce(Ressource::Bois); // 0 = Bois
    DepotdeBois->addEffect(ModifCommerceDepotdeBois);
    TableauAge1[18] = DepotdeBois;


    Carte* Taverne = new Carte("Taverne", Couleur::Jaune, 0, Age::Age1);
    Taverne->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutPiece* PieceTaverne = new AjoutPiece(4);
    Taverne->addEffect(PieceTaverne);
    TableauAge1[19] = Taverne;


    Carte* Theatre = new Carte("Theatre", Couleur::Bleu, 0, Age::Age1);
    Theatre->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutVictoire* PVTheatre = new AjoutVictoire(3);
    Theatre->addEffect(PVTheatre);
    TableauAge1[20] = Theatre;


    Carte* Autel = new Carte("Autel", Couleur::Bleu, 0, Age::Age1);
    Autel->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutVictoire* PVAutel = new AjoutVictoire(3);
    Autel->addEffect(PVAutel);
    TableauAge1[21] = Autel;


    Carte* Bains = new Carte("Bains", Couleur::Bleu, 0, Age::Age1);
    Bains->setCoutDeConstruction( 0, 0, 1, 0, 0 );
    AjoutVictoire* PVBains = new AjoutVictoire(3);
    Bains->addEffect(PVBains);
    TableauAge1[22] = Bains;

    return TableauAge1;

}


Carte** InitialisationDeckCarteAge2() {

    Carte** TableauAge2 = new Carte *[23];


    Carte* Scierie = new Carte("Scierie", Couleur::Marron, 2, Age::Age2);
    Scierie->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceScierie = new AjoutRessource(Ressource::Bois, 2); //  0 = Bois
    Scierie->addEffect(ResssourceScierie);
    TableauAge2[0] = Scierie;


    Carte* Briqueterie = new Carte("Briqueterie", Couleur::Marron, 2, Age::Age2);
    Briqueterie->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceBriqueterie = new AjoutRessource(Ressource::Argile, 2); //  1 = Argile
    Briqueterie->addEffect(ResssourceBriqueterie);
    TableauAge2[1] = Briqueterie;


    Carte* Carriere = new Carte("Carriere", Couleur::Marron, 2, Age::Age2);
    Carriere->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceCarriere = new AjoutRessource(Ressource::Pierre, 2); //  2 = Pierre
    Carriere->addEffect(ResssourceCarriere);
    TableauAge2[2] = Carriere;


    Carte* Soufflerie = new Carte("Soufflerie", Couleur::Grise, 0, Age::Age2);
    Soufflerie->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceSoufflerie = new AjoutRessource(Ressource::Verre, 1); //  3 = Verre
    Soufflerie->addEffect(ResssourceSoufflerie);
    TableauAge2[3] = Soufflerie;


    Carte* Sechoir = new Carte("Sechoir", Couleur::Grise, 0, Age::Age2);
    Sechoir->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutRessource* ResssourceSechoir = new AjoutRessource(Ressource::Papyrus, 1); //  4 = Papyrus
    Sechoir->addEffect(ResssourceSechoir);
    TableauAge2[4] = Sechoir;


    Carte* Muraille = new Carte("Muraille", Couleur::Rouge, 0, Age::Age2);
    Muraille->setCoutDeConstruction( 0, 0, 2, 0, 0 );
    Combat* combatMuraille = new Combat(2);
    Muraille->addEffect(combatMuraille);
    TableauAge2[5] = Muraille;


    Carte* Haras = new Carte("Haras", Couleur::Rouge, 0, Age::Age2);
    Haras->setCoutDeConstruction( 1, 1, 0, 0, 0 );
    Combat* combatHaras = new Combat(1);
    Haras->addEffect(combatHaras);
    TableauAge2[6] = Haras;


    Carte* Baraquements = new Carte("Baraquements", Couleur::Rouge, 3, Age::Age2);
    Baraquements->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    Combat* combatBaraquements = new Combat(1);
    Baraquements->addEffect(combatBaraquements);
    TableauAge2[7] = Baraquements;


    Carte* ChampdeTir = new Carte("Champ de Tir", Couleur::Rouge, 0, Age::Age2);
    ChampdeTir->setCoutDeConstruction( 1, 0, 1, 0, 1 );
    Combat* combatChampdeTir = new Combat(2);
    ChampdeTir->addEffect(combatChampdeTir);
    TableauAge2[8] = ChampdeTir;


    Carte* PlacedArmes = new Carte("Place d'Armes", Couleur::Rouge, 0, Age::Age2);
    PlacedArmes->setCoutDeConstruction( 0, 2, 0, 1, 0 );
    Combat* combatPlacedArmes = new Combat(2);
    PlacedArmes->addEffect(combatPlacedArmes);
    TableauAge2[9] = PlacedArmes;


    Carte* Bibliotheque = new Carte("Bibliotheque", Couleur::Vert, 0, Age::Age2);
    Bibliotheque->setCoutDeConstruction( 1, 0, 1, 1, 0 );
    AjoutVictoire* PVBibliotheque = new AjoutVictoire(2);
    Bibliotheque->addEffect(PVBibliotheque);
    AjoutSymboleScientifique* Ajoutbibliotheque = new AjoutSymboleScientifique("plume");
    Bibliotheque->addEffect(Ajoutbibliotheque);
    TableauAge2[10] = Bibliotheque;


    Carte* Dispensaire = new Carte("Dispensaire", Couleur::Vert, 0, Age::Age2);
    Dispensaire->setCoutDeConstruction( 0, 2, 1, 0, 0 );
    AjoutVictoire* PVDispensaire = new AjoutVictoire(2);
    Dispensaire->addEffect(PVDispensaire);
    AjoutSymboleScientifique* AjoutDispensaire = new AjoutSymboleScientifique("mortier"); 
    Dispensaire->addEffect(AjoutDispensaire);
    TableauAge2[11] = Dispensaire;


    Carte* Ecole = new Carte("Ecole", Couleur::Vert, 0, Age::Age2);
    Ecole->setCoutDeConstruction( 1, 0, 0, 0, 2 );
    AjoutVictoire* PVEcole = new AjoutVictoire(1);
    Ecole->addEffect(PVEcole);
    AjoutSymboleScientifique* AjoutEcole = new AjoutSymboleScientifique("roue");
    Ecole->addEffect(AjoutEcole);
    TableauAge2[12] = Ecole;


    Carte* Laboratoire = new Carte("Laboratoire", Couleur::Vert, 0, Age::Age2);
    Laboratoire->setCoutDeConstruction( 1, 0, 0, 2, 0 );
    AjoutVictoire* PVLaboratoire = new AjoutVictoire(1);
    Laboratoire->addEffect(PVLaboratoire);
    AjoutSymboleScientifique* AjoutLaboratoire = new AjoutSymboleScientifique("charpente"); 
    Laboratoire->addEffect(AjoutLaboratoire);
    TableauAge2[13] = Laboratoire;


    Carte* Douanes = new Carte("Douanes", Couleur::Jaune, 4, Age::Age2);
    Douanes->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    ModificationCommerce* ModifCommerceDouanesVerre = new ModificationCommerce(Ressource::Verre); // 3 = Verre
    ModificationCommerce* ModifCommerceDouanesPapyrus = new ModificationCommerce(Ressource::Papyrus); // 4 = Papyrus
    Douanes->addEffect(ModifCommerceDouanesVerre);
    Douanes->addEffect(ModifCommerceDouanesPapyrus);
    TableauAge2[14] = Douanes;


    Carte* Forum = new Carte("Forum", Couleur::Jaune, 3, Age::Age2);
    Forum->setCoutDeConstruction( 0, 1, 0, 0, 0 );
    AjoutRessourceComplexe* ResssourceForum = new AjoutRessourceComplexe(Ressource::Verre);
    Forum->addEffect(ResssourceForum);
    TableauAge2[15] = Forum;


    Carte* Caravanserail = new Carte("Caravanserail", Couleur::Jaune, 2, Age::Age2);
    Caravanserail->setCoutDeConstruction( 0, 0, 0, 1, 1 );
    AjoutRessourceComplexe* ResssourceCaravanserail = new AjoutRessourceComplexe(Ressource::Bois);
    Caravanserail->addEffect(ResssourceCaravanserail);
    TableauAge2[16] = Caravanserail;


    Carte* Brasserie = new Carte("Brasserie", Couleur::Jaune, 0, Age::Age2);
    Brasserie->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    AjoutPiece* PieceBrasserie = new AjoutPiece(6);
    Brasserie->addEffect(PieceBrasserie);
    TableauAge2[17] = Brasserie;


    Carte* Tribunal = new Carte("Tribunal", Couleur::Bleu, 0, Age::Age2);
    Tribunal->setCoutDeConstruction( 2, 0, 0, 1, 0 );
    AjoutVictoire* PVTribunal = new AjoutVictoire(5);
    Tribunal->addEffect(PVTribunal);
    TableauAge2[18] = Tribunal;


    Carte* Statue = new Carte("Statue", Couleur::Bleu, 0, Age::Age2);
    Statue->setCoutDeConstruction( 0, 2, 0, 0, 0 );
    AjoutVictoire* PVStatue = new AjoutVictoire(4);
    Statue->addEffect(PVStatue);
    TableauAge2[19] = Statue;


    Carte* Temple = new Carte("Temple", Couleur::Bleu, 0, Age::Age2);
    Temple->setCoutDeConstruction( 1, 0, 0, 0, 1 );
    AjoutVictoire* PVTemple = new AjoutVictoire(4);
    Temple->addEffect(PVTemple);
    TableauAge2[20] = Temple;


    Carte* Aqueduc = new Carte("Aqueduc", Couleur::Bleu, 0, Age::Age2);
    Aqueduc->setCoutDeConstruction( 0, 0, 3, 0, 0 );
    AjoutVictoire* PVAqueduc = new AjoutVictoire(5);
    Aqueduc->addEffect(PVAqueduc);
    TableauAge2[21] = Aqueduc;


    Carte* Rostres = new Carte("Rostres", Couleur::Bleu, 0, Age::Age2);
    Rostres->setCoutDeConstruction( 1, 0, 1, 0, 0 );
    AjoutVictoire* PVRostres = new AjoutVictoire(4);
    Rostres->addEffect(PVRostres);
    TableauAge2[22] = Rostres;

    return TableauAge2;
}


Carte** InitialisationDeckCarteAge3() {

    Carte** TableauAge3 = new Carte *[20];


    Carte* Arsenal = new Carte("Arsenal", Couleur::Rouge, 0, Age::Age3);
    Arsenal->setCoutDeConstruction( 2, 3, 0, 0, 0 );
    Combat* combatArsenal = new Combat(3);
    Arsenal->addEffect(combatArsenal);
    TableauAge3[0] = Arsenal;


    Carte* Pretoire = new Carte("Pretoire", Couleur::Rouge, 8, Age::Age3);
    Pretoire->setCoutDeConstruction( 0, 0, 0, 0, 0 );
    Combat* combatPretoire = new Combat(3);
    Pretoire->addEffect(combatPretoire);
    TableauAge3[1] = Pretoire;


    Carte* Fortifications = new Carte("Fortifications", Couleur::Rouge, 0, Age::Age3);
    Fortifications->setCoutDeConstruction( 0, 1, 2, 0, 1 );
    Combat* combatFortifications = new Combat(2);
    Fortifications->addEffect(combatFortifications);
    TableauAge3[2] = Fortifications;


    Carte* AtelierdeSiege = new Carte("Atelier de Siege", Couleur::Rouge, 0, Age::Age3);
    AtelierdeSiege->setCoutDeConstruction( 3, 0, 0, 1, 0 );
    Combat* combatAtelierdeSiege = new Combat(2);
    AtelierdeSiege->addEffect(combatAtelierdeSiege);
    TableauAge3[3] = AtelierdeSiege;


    Carte* Cirque = new Carte("Cirque", Couleur::Rouge, 0, Age::Age3);
    Cirque->setCoutDeConstruction( 0, 2, 2, 0, 0 );
    Combat* combatCirque = new Combat(2);
    Cirque->addEffect(combatCirque);
    TableauAge3[4] = Cirque;


    Carte* Academie = new Carte("Academie", Couleur::Vert, 0, Age::Age3);
    Academie->setCoutDeConstruction( 1, 0, 1, 2, 0 );
    AjoutVictoire* PVAcademie = new AjoutVictoire(3);
    Academie->addEffect(PVAcademie);
    AjoutSymboleScientifique* AjoutSymboleAcademie = new AjoutSymboleScientifique("cadran");
    Academie->addEffect(AjoutSymboleAcademie);
    TableauAge3[5] = Academie;


    Carte* Etude = new Carte("Etude", Couleur::Vert, 0, Age::Age3);
    Etude->setCoutDeConstruction( 2, 0, 0, 1, 1 );
    AjoutVictoire* PVEtude = new AjoutVictoire(3);
    Etude->addEffect(PVEtude);
    AjoutSymboleScientifique* AjoutSymboleAtelier = new AjoutSymboleScientifique("cadran");
    Etude->addEffect(AjoutSymboleAtelier);
    TableauAge3[6] = Etude;


    Carte* Universite = new Carte("Universite", Couleur::Vert, 0, Age::Age3);
    Universite->setCoutDeConstruction( 0, 1, 0, 1, 1 );
    AjoutVictoire* PVUniversite = new AjoutVictoire(2);
    Universite->addEffect(PVUniversite);
    AjoutSymboleScientifique* AjoutSymboleUniversite = new AjoutSymboleScientifique("globe");
    Universite->addEffect(AjoutSymboleUniversite);
    TableauAge3[7] = Universite;


    Carte* Observatoire = new Carte("Observatoire", Couleur::Vert, 0, Age::Age3);
    Observatoire->setCoutDeConstruction( 0, 0, 1, 0, 2 );
    AjoutVictoire* PVObservatoire = new AjoutVictoire(2);
    Observatoire->addEffect(PVObservatoire);
    AjoutSymboleScientifique* AjoutSymboleObservatoire = new AjoutSymboleScientifique("globe");
    Observatoire->addEffect(AjoutSymboleObservatoire);
    TableauAge3[8] = Observatoire;

    Carte* ChambredeCommerce = new Carte("Chambre de Commerce", Couleur::Jaune, 0, Age::Age3);
    ChambredeCommerce->setCoutDeConstruction( 0, 0, 0, 0, 2 );
    AjoutVictoire* PVChambredeCommerce = new AjoutVictoire(3);
    AjoutPieceParBatimentJoueurActif* AjoutPieceChambredeCommerce = new AjoutPieceParBatimentJoueurActif(Couleur::Grise, 3);
    ChambredeCommerce->addEffect(PVChambredeCommerce);
    ChambredeCommerce->addEffect(AjoutPieceChambredeCommerce);
    TableauAge3[9] = ChambredeCommerce;


    Carte* Port = new Carte("Port", Couleur::Jaune, 0, Age::Age3);
    Port->setCoutDeConstruction( 1, 0, 0, 1, 1 );
    AjoutVictoire* PVPort = new AjoutVictoire(3);
    AjoutPieceParBatimentJoueurActif* AjoutPiecePort = new AjoutPieceParBatimentJoueurActif(Couleur::Marron, 2);
    Port->addEffect(PVPort);
    Port->addEffect(AjoutPiecePort);
    TableauAge3[10] = Port;


    Carte* Armurerie = new Carte("Armurerie", Couleur::Jaune, 0, Age::Age3);
    Armurerie->setCoutDeConstruction( 0, 0, 2, 1, 0 );
    AjoutVictoire* PVArmurerie = new AjoutVictoire(3);
    AjoutPieceParBatimentJoueurActif* AjoutPieceArmurerie = new AjoutPieceParBatimentJoueurActif(Couleur::Rouge, 1);
    Armurerie->addEffect(PVArmurerie);
    Armurerie->addEffect(AjoutPieceArmurerie);
    TableauAge3[11] = Armurerie;


    Carte* Phare = new Carte("Phare", Couleur::Jaune, 0, Age::Age3);
    Phare->setCoutDeConstruction( 0, 2, 0, 1, 0 );
    AjoutVictoire* PVPhare = new AjoutVictoire(3);
    AjoutPieceParBatimentJoueurActif* AjoutPiecePhare = new AjoutPieceParBatimentJoueurActif(Couleur::Jaune, 1);
    Phare->addEffect(PVPhare);
    Phare->addEffect(AjoutPiecePhare);
    TableauAge3[12] = Phare;


    Carte* Arene = new Carte("Arene", Couleur::Jaune, 0, Age::Age3);
    Arene->setCoutDeConstruction( 1, 1, 1, 0, 0 );
    AjoutVictoire* PVArene = new AjoutVictoire(3);
    AjoutPieceParBatimentJoueurActif* AjoutPieceArene = new AjoutPieceParBatimentJoueurActif(Couleur::Merveille, 1);
    Arene->addEffect(PVArene);
    Arene->addEffect(AjoutPieceArene);
    TableauAge3[13] = Arene;


    Carte* Palace = new Carte("Palace", Couleur::Bleu, 0, Age::Age3);
    Palace->setCoutDeConstruction( 1, 1, 1, 2, 0 );
    AjoutVictoire* PVPalace = new AjoutVictoire(7);
    Palace->addEffect(PVPalace);
    TableauAge3[14] = Palace;


    Carte* HoteldeVille = new Carte("Hotel de Ville", Couleur::Bleu, 0, Age::Age3);
    HoteldeVille->setCoutDeConstruction( 2, 0, 3, 0, 0 );
    AjoutVictoire* PVHoteldeVille = new AjoutVictoire(7);
    HoteldeVille->addEffect(PVHoteldeVille);
    TableauAge3[15] = HoteldeVille;


    Carte* Obelisque = new Carte("Obelisque", Couleur::Bleu, 0, Age::Age3);
    Obelisque->setCoutDeConstruction( 0, 0, 2, 1, 0 );
    AjoutVictoire* PVObelisque = new AjoutVictoire(5);
    Obelisque->addEffect(PVObelisque);
    TableauAge3[16] = Obelisque;


    Carte* Jardins = new Carte("Jardins", Couleur::Bleu, 0, Age::Age3);
    Jardins->setCoutDeConstruction( 2, 2, 0, 0, 0 );
    AjoutVictoire* PVJardins = new AjoutVictoire(6);
    Jardins->addEffect(PVJardins);
    TableauAge3[17] = Jardins;


    Carte* Pantheon = new Carte("Pantheon", Couleur::Bleu, 0, Age::Age3);
    Pantheon->setCoutDeConstruction( 1, 1, 0, 0, 2 );
    AjoutVictoire* PVPantheon = new AjoutVictoire(6);
    Pantheon->addEffect(PVPantheon);
    TableauAge3[18] = Pantheon;


    Carte* Senat = new Carte("Senat", Couleur::Bleu, 0, Age::Age3);
    Senat->setCoutDeConstruction( 0, 2, 1, 0, 1 );
    AjoutVictoire* PVSenat = new AjoutVictoire(5);
    Senat->addEffect(PVSenat);
    TableauAge3[19] = Senat;

    return TableauAge3;
}

Carte** InitialisationDeckCarteGuilde() {

    Carte** TableauCartesGuilde = new Carte * [7];


    Carte* GuildedesCommercants = new Carte("Guilde des Commercants", Couleur::Violette, 0, Age::Age3);
    GuildedesCommercants->setCoutDeConstruction( 1, 1, 0, 1, 1 );
    AjoutPieceParBatimentCiteMax* PieceCommercants = new AjoutPieceParBatimentCiteMax(Couleur::Jaune, 1);
    AjoutRegleComptagePV* PVCommercants = new AjoutRegleComptagePV(Couleur::Jaune, 1);
    AjoutPVParBatimentJoueurCiteMax* PVAjout = new AjoutPVParBatimentJoueurCiteMax(Couleur::Jaune, 1);
    GuildedesCommercants->addEffect(PieceCommercants);
    GuildedesCommercants->addEffect(PVCommercants);
    GuildedesCommercants->addEffetsFin(PVAjout);

    TableauCartesGuilde[0] = GuildedesCommercants;


    Carte* GuildedesArmateurs = new Carte("Guilde des Armateurs", Couleur::Violette, 0, Age::Age3);
    GuildedesArmateurs->setCoutDeConstruction( 0, 1, 1, 1, 1 );
    AjoutPieceParBatimentCiteMax* PieceArmateurs = new AjoutPieceParBatimentCiteMax(Couleur::MarronETGrise, 1);
    AjoutRegleComptagePV* PVArmateurs = new AjoutRegleComptagePV(Couleur::MarronETGrise, 1);
    AjoutPVParBatimentJoueurCiteMax* PVAjoutArmateurs = new AjoutPVParBatimentJoueurCiteMax(Couleur::MarronETGrise, 1);
    GuildedesArmateurs->addEffetsFin(PVAjoutArmateurs);
    GuildedesArmateurs->addEffect(PieceArmateurs);
    GuildedesArmateurs->addEffect(PVArmateurs);
    TableauCartesGuilde[1] = GuildedesArmateurs;


    Carte* GuildedesBatisseurs = new Carte("Guilde des Batisseurs", Couleur::Violette, 0, Age::Age3);
    GuildedesBatisseurs->setCoutDeConstruction( 1, 1, 2, 1, 0 );
    AjoutRegleComptagePV* PVBatisseurs = new AjoutRegleComptagePV(Couleur::Merveille, 2);
    AjoutPVParBatimentJoueurCiteMax* PVAjoutBatisseurs = new AjoutPVParBatimentJoueurCiteMax(Couleur::Merveille, 2);
    GuildedesBatisseurs->addEffetsFin(PVAjoutBatisseurs);
    GuildedesBatisseurs->addEffect(PVBatisseurs);
    TableauCartesGuilde[2] = GuildedesBatisseurs;



    Carte* GuildedesMagistrats = new Carte("Guilde des Magistrats", Couleur::Violette, 0, Age::Age3);
    GuildedesMagistrats->setCoutDeConstruction( 2, 1, 0, 0, 1 );
    AjoutPieceParBatimentCiteMax* PieceMagistrats = new AjoutPieceParBatimentCiteMax(Couleur::Bleu, 1);
    AjoutRegleComptagePV* PVMagistrats = new AjoutRegleComptagePV(Couleur::Bleu, 1);
    AjoutPVParBatimentJoueurCiteMax* PVAjoutMagistrat = new AjoutPVParBatimentJoueurCiteMax(Couleur::Bleu, 1);
    GuildedesMagistrats->addEffetsFin(PVAjoutMagistrat);
    GuildedesMagistrats->addEffect(PieceMagistrats);
    GuildedesMagistrats->addEffect(PVMagistrats);
    TableauCartesGuilde[3] = GuildedesMagistrats;


    Carte* GuildedesScientifiques = new Carte("Guilde des Scientifiques", Couleur::Violette, 0, Age::Age3);
    GuildedesScientifiques->setCoutDeConstruction( 2, 2, 0, 0, 0 );
    AjoutPieceParBatimentCiteMax* PieceScientifiques = new AjoutPieceParBatimentCiteMax(Couleur::Vert, 1);
    AjoutRegleComptagePV* PVScientifiques = new AjoutRegleComptagePV(Couleur::Vert, 1);
    AjoutPVParBatimentJoueurCiteMax* PVAjoutScientifiques = new AjoutPVParBatimentJoueurCiteMax(Couleur::Vert, 1);
    GuildedesScientifiques->addEffetsFin(PVAjoutScientifiques);
    GuildedesScientifiques->addEffect(PieceScientifiques);
    GuildedesScientifiques->addEffect(PVScientifiques);
    TableauCartesGuilde[4] = GuildedesScientifiques;



    Carte* GuildedesUsuriers = new Carte("Guilde des Usuriers", Couleur::Violette, 0, Age::Age3);
    GuildedesUsuriers->setCoutDeConstruction( 2, 0, 2, 0, 0 );
    AjoutRegleComptagePV* PVUsuriers = new AjoutRegleComptagePV(Couleur::Piece, 1);
    AjoutPVParBatimentJoueurRicheMax* PVAjoutUsurier = new AjoutPVParBatimentJoueurRicheMax(1);
    GuildedesUsuriers->addEffetsFin(PVAjoutUsurier);
    GuildedesUsuriers->addEffect(PVUsuriers);
    TableauCartesGuilde[5] = GuildedesUsuriers;



    Carte* GuildedesTacticiens = new Carte("Guilde des Tacticiens", Couleur::Violette, 0, Age::Age3);
    GuildedesTacticiens->setCoutDeConstruction( 0, 1, 2, 0, 1 );
    AjoutPieceParBatimentCiteMax* PieceTacticiens = new AjoutPieceParBatimentCiteMax(Couleur::Rouge, 1);
    AjoutRegleComptagePV* PVTacticiens = new AjoutRegleComptagePV(Couleur::Rouge, 1);
    GuildedesTacticiens->addEffect(PieceTacticiens);
    GuildedesTacticiens->addEffect(PVTacticiens);
    TableauCartesGuilde[6] = GuildedesTacticiens;


    return TableauCartesGuilde;

}

void InitialisationChainages(Carte** DeckAge1, Carte** DeckAge2, Carte** DeckAge3) {

    DeckAge2[6]->setChainageRequis(DeckAge1[9]);
    DeckAge2[7]->setChainageRequis(DeckAge1[10]);
    DeckAge2[10]->setChainageRequis(DeckAge1[14]);
    DeckAge2[11]->setChainageRequis(DeckAge1[15]);
    DeckAge2[19]->setChainageRequis(DeckAge1[20]);
    DeckAge2[20]->setChainageRequis(DeckAge1[21]);
    DeckAge2[21]->setChainageRequis(DeckAge1[22]);

    DeckAge3[2]->setChainageRequis(DeckAge1[11]);
    DeckAge3[12]->setChainageRequis(DeckAge1[19]);

    DeckAge3[3]->setChainageRequis(DeckAge2[8]);
    DeckAge3[4]->setChainageRequis(DeckAge2[9]);
    DeckAge3[7]->setChainageRequis(DeckAge2[12]);
    DeckAge3[8]->setChainageRequis(DeckAge2[13]);
    DeckAge3[13]->setChainageRequis(DeckAge2[17]);
    DeckAge3[17]->setChainageRequis(DeckAge2[19]);
    DeckAge3[18]->setChainageRequis(DeckAge2[20]);
    DeckAge3[19]->setChainageRequis(DeckAge2[22]);

    return;

}
