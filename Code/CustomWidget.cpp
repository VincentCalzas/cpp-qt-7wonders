#pragma once
#include "CustomWidget.h"
#include "joueur.h"


void buttonCarte::handleTriggered(bool checked) {
	
	emit triggered2(checked, id);
}


void WidgetChoixMerveille::clicked_MerveilleChoisie(bool checked, int id) {
	

	/*std::string text = "C'est au joueur " + std::to_string(joueurcourrant) + " de jouer";
	label->setText(QString::fromStdString(text));*/

	std::string path = "..\\..\\QT_app_7wonders\\Images\\Cartes\\Merveilles\\blank.jpg";

	Carte* merveilleChoisie = listBoutonMerveille[id]->getCarte();
	if (merveilleChoisie != nullptr){
		listBoutonMerveille[id]->setIcon(QIcon(QString::fromStdString((path))));
		listBoutonMerveille[id]->setCarte(nullptr);
		Controleur::getInstance().getJoueur(joueurcourrant)->choixMerveilleParJoueur(*merveilleChoisie);

		//listBoutonMerveille.erase(listBoutonMerveille.begin() + id);

		//reallocate id that matche the new position in vector

		/*for (int i = 0; i < listBoutonMerveille.size(); i++) {
			listBoutonMerveille[i]->setId(i);
		}*/
		nb_choix += 1;

		
		if (nb_choix == 1 || nb_choix == 3 || nb_choix == 4 || nb_choix == 5 || nb_choix == 7) joueurcourrant = joueurcourrant % 2 + 1;
		std::string text = "C'est au joueur " + std::to_string(joueurcourrant) + Controleur::getInstance().getJoueur(joueurcourrant)->getNom() + " de jouer";
		QT_7Wapp::getInstance().setInstruction(text);
		//label->setText(QString::fromStdString(text));

		

	}
	if (nb_choix == 4) {
		//load new merveille set
		nextRound();

	}
	if (nb_choix == 8) {
		finRound();
		//fin choix merveille
	}
};
//void intAction::triggeredInt(bool checked, int id) {
//}


void WidgetChoixMerveille::updateAffichageMerveilles() {

	// affiche les cartes présentes
	std::string text = "C'est au joueur " +  std::to_string(Controleur::getInstance().getJoueur(joueurcourrant)->getNumero()) + " de jouer";
	QT_7Wapp::getInstance().setInstruction(text);
	//label->setText(QString::fromStdString(text));
	for (int i = 0; i < listBoutonMerveille.size(); i++) {
		listBoutonMerveille[i]->setId(i);

		// change pictures
		std::string path = "..\\..\\QT_app_7wonders\\Images\\Cartes\\Merveilles\\" + listBoutonMerveille[i]->getCarte()->getNom() + ".jpg";
		int r = 10;
		QSize size = QSize(20 * r, 13 * r);
		QIcon icon = QIcon(QString::fromStdString(path));
		listBoutonMerveille[i]->setIcon(icon);
		//listBoutonMerveille[i]->setIconSize(listBoutonMerveille[i]->rect().size());
		listBoutonMerveille[i]->setIconSize(size);
		listBoutonMerveille[i]->setFixedSize(size);

	}


}
