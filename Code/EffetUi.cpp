
#include "EffetUi.h"
#include "Carte.h"
#include "main.h"
#include "joueur.h"
#include "Plateau.h"
#include "Controleur.h"
#include "effet.h"
#include "QT_7Wapp.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QMainWindow>
#include <QObject>


//// BOUTONS


buttonSelection::buttonSelection(const QString& text, QWidget* parent, Carte* c, std::string path, int h, int w) :
	QPushButton(parent), h(h), w(w), objet(c), path(path) {
	connect(this, SIGNAL(clicked(bool)), this, SLOT(triggeredHandler(bool)));

	int r = 3;
	QSize size = QSize(h * r, w * r);
	QIcon icon = QIcon(QString::fromStdString(path));
	this->setIcon(icon);
	this->setIconSize(size);
	this->setFixedSize(size);
	this->setStyleSheet("background-color: rgba(255, 255, 255, 0);");

	if (icon.isNull()) {
		this->setText(QString::fromStdString(c->getNom()));
	}
}


buttonJetonSelection::buttonJetonSelection(const QString& text, QWidget* parent, JetonsProgres* c, std::string path, int h, int w) :
	QPushButton(parent), h(h), w(w), objet(c), path(path) {
	connect(this, SIGNAL(clicked(bool)), this, SLOT(triggeredHandler(bool)));

	int r = 3;
	QSize size = QSize(h * r, w * r);
	QIcon icon = QIcon(QString::fromStdString(path));
	this->setIcon(icon);
	this->setIconSize(size);
	this->setFixedSize(size);
	this->setStyleSheet("background-color: rgba(255, 255, 255, 0);");

	if (icon.isNull()) {
		this->setText(QString::fromStdString(c->getNom()));
	}
}

//// BASE

choixWindowBase::choixWindowBase(QWidget* parent, std::vector<Carte*> lo) : QMainWindow(parent), listobject(lo) {
	labelInstruction = new QLabel(this);
	centralWidget = new QWidget(this);
	layout = new QHBoxLayout(this);
	centralWidget->setLayout(layout);
	setCentralWidget(centralWidget);

	//QObject::connect(this, &choixWindow::objetSelectionne, effetDefausseCarte);


	for (int i = 0; i < listobject.size(); i++) {
		buttonSelection* button = new buttonSelection("", this, listobject[i], "..\\..\\QT_app_7wonders\\Images\\Cartes\\Age\\" + listobject[i]->getNom() + ".jpg", 35, 26);
		layout->addWidget(button);
		connect(button, &buttonSelection::triggered, this, &choixWindowBase::objectSelectionneHandler);
	}

};


choixWindowJetonsBase::choixWindowJetonsBase(QWidget* parent, std::vector<JetonsProgres*> lo) : QMainWindow(parent), listobject(lo) {
	labelInstruction = new QLabel(this);
	centralWidget = new QWidget(this);
	layout = new QHBoxLayout(this);
	centralWidget->setLayout(layout);
	setCentralWidget(centralWidget);

	//QObject::connect(this, &choixWindow::objetSelectionne, effetDefausseCarte);


	for (int i = 0; i < listobject.size(); i++) {
		buttonJetonSelection* button = new buttonJetonSelection("", this, listobject[i], "..\\..\\QT_app_7wonders\\Images\\Plateau, Jetons militaires et scientifiques\\" + listobject[i]->getNom() + ".png", 35, 26);
		layout->addWidget(button);
		connect(button, &buttonJetonSelection::triggered, this, &choixWindowJetonsBase::objectSelectionneHandler);
	}

};





// WINDOW CHOISIR CARTES / JETONS

// DEFAUSSE CARTE GRISE MARRON
// fonction get object
std::vector<Carte*> getJoueurInactifCarte(Couleur c) {
	Joueur* j = Controleur::getInstance().getJoueurInactif();
	Carte** cite = j->getCite();
	int nb = j->getNbCartes();
	std::vector<Carte*> listcarte;
	for (int i = 0; i < nb; i++) {
		if (cite[i]->getCouleur() == c) {
			listcarte.push_back(cite[i]);
		}
	}

	return listcarte;
}

// windows

void effetDefausseCarteWin(Couleur c) {
	// chercher les cartes de l'adverssaire
	std::vector<Carte*> listcartes = getJoueurInactifCarte(c);
	// afficher la fenetre
	choixWindow* WindowChoix = new choixWindow(nullptr,listcartes);
	//QObject::connect(WindowChoix, &choixWindow::objetSelectionne, effetDefausseCarte);
	//effetDefausseCarte(obj);


	WindowChoix->show();


}

// effets

void effetDefausseCarte(Carte* c) {
	Joueur* joueur = Controleur::getInstance().getJoueurInactif();

	//suppression des ressources au joueur
	for (size_t i = 0; i < c->getNbEffets(); i++) {
		Effet* effet_i = c->getEffets()[i];
		if (AjoutRessource* ress = dynamic_cast<AjoutRessource*>(effet_i)) {
			int index_ressource = indice_ressource(ress->getRessource());
			joueur->get_ressource()[index_ressource][0] -= ress->getQuantite();
		}
	}

	//on place la cartes dans la defausse
	Controleur::getInstance().getEspaceDeJeu()->getDefausse().ajout_carte_defausse(c);

	//on supprime la carte de la cite du joueur
	joueur->enlever_carte_cite(c);
}

// handler

void choixWindow::objectSelectionneHandler(bool checked, Carte* obj) {
	effetDefausseCarte(obj);
	QT_7Wapp::getInstance().finTour();
	this->close();

	//emit objetSelectionne(obj);
}





// EFFET DEFAUSSE CARTE DEFAUSSE

// windows

void effetDefausseCarteDefausseWin() {
	// chercher les cartes de l'adverssaire
	std::vector<Carte*> listcartes = Controleur::getInstance().getEspaceDeJeu()->getDefausse().getCartes();
	// afficher la fenetre
	choixWindowDefausse* WindowChoix = new choixWindowDefausse(nullptr, listcartes);
	//QObject::connect(WindowChoix, &choixWindow::objetSelectionne, effetDefausseCarte);
	//effetDefausseCarte(obj);

	WindowChoix->show();
}

// effets

void effetDefausseCarteDefausse(Carte* c) {
	Joueur* joueur = Controleur::getInstance().getJoueurInactif();

	//construction gratuite de la carte
	c->apply(*joueur);
	joueur->ajout_carte_cite(*c);
	Controleur::getInstance().getEspaceDeJeu()->getDefausse().suppression_carte_defausse(c->getNom());
	QT_7Wapp::getInstance().setInstruction("Carte " + c->getNom() + " batie avec succes a partir de la defausse.");

}

// handler

void choixWindowDefausse::objectSelectionneHandler(bool checked, Carte* obj) {
	effetDefausseCarteDefausse(obj);
	QT_7Wapp::getInstance().finTour();
	this->close();
}


// EFFET CHOISIR JETONS DEFAUSSE

// window
void effetDefausseJetonsDefausseWin() {
	// chercher les cartes de l'adverssaire
	std::vector<JetonsProgres*> listjeton = Controleur::getInstance().getDefausseJetonsProgres();
	// afficher la fenetre
	choixWindowJetons* WindowChoix = new choixWindowJetons(nullptr, listjeton);
	//QObject::connect(WindowChoix, &choixWindow::objetSelectionne, effetDefausseCarte);
	//effetDefausseCarte(obj);

	WindowChoix->show();
}

// effet
void effetDefausseJetons(JetonsProgres* j) {
	Joueur* joueur = Controleur::getInstance().getJoueur( Controleur::getInstance().getDernierJoueur());

	joueur->activeJetonProgres(j);
	Controleur::getInstance().removeJetonsProgresDefausse(j);
	QT_7Wapp::getInstance().setInstruction("Jeton " + j->getNom() + " recupere avec succes de la defausse.");

}

// handler

void choixWindowJetons::objectSelectionneHandler(bool checked, JetonsProgres* obj) {
	effetDefausseJetons(obj);
	QT_7Wapp::getInstance().finTour();
	this->close();
}



// choix jetons Controleur si matche symbole scientifique
// window
void effetDefausseJetonsControleurWin() {
	// chercher les cartes de l'adverssaire
	JetonsProgres** listptrjetons = Controleur::getInstance().getListJetonsProgres();
	int taille = Controleur::getInstance().get_nb_jetons();
	std::vector<JetonsProgres*> listjeton;
	for (int i = 0; i < taille; i++) {
		listjeton.push_back(listptrjetons[i]);
	}

	//std::vector<JetonsProgres*> listjeton = Controleur::getInstance().getDefausseJetonsProgres();
	// afficher la fenetre
	choixWindowJetonsControleur* WindowChoix = new choixWindowJetonsControleur(nullptr, listjeton);
	//QObject::connect(WindowChoix, &choixWindow::objetSelectionne, effetDefausseCarte);
	//effetDefausseCarte(obj);

	WindowChoix->show();
}

// effet
void effetControlleurJetons(JetonsProgres* j) {
	Joueur* joueur = Controleur::getInstance().getJoueur(Controleur::getInstance().getDernierJoueur()%2 + 1);
	joueur->activeJetonProgres(j);
	Controleur::getInstance().removeJetonsProgres(j);
	QT_7Wapp::getInstance().setInstruction("Jeton " + j->getNom() + " recupere avec succes de la defausse.");

}

// handler

void choixWindowJetonsControleur::objectSelectionneHandler(bool checked, JetonsProgres* obj) {
	effetControlleurJetons(obj);
	QT_7Wapp::getInstance().finTour();
	this->close();
}