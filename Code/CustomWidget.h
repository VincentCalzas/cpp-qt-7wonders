#pragma once
#include <QPushButton>
#include <QObject>
#include <string>
#include <QWidget>
#include <QLayout>
#include <QGridLayout>
#include <vector>
#include <QDebug>
#include <QLabel>
#include <QDialog>

#include "Carte.h"
#include "Controleur.h"
#include "joueur.h"
#include "QT_7Wapp.h"
#include "ui_QT_7Wapp.h"
#include "JoueurUi.h"

class DialogVisu : public QWidget {

	Q_OBJECT

public:
	DialogVisu(QWidget* parent = nullptr,Carte  *c=nullptr , std::string path="") : QWidget(parent, Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint | Qt::Window), carte(c) {
		glayout = new QGridLayout();
		this->setLayout(glayout);

		button = new QPushButton();
		int r = 14;
		QSize size = QSize(20 * r, 20 * r);
		QIcon icon = QIcon(QString::fromStdString(path));
		button->setIcon(icon);
		button->setIconSize(size);
		button->setFixedSize(size);
		button->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
		glayout->addWidget(button);
	};

	~DialogVisu() {
		delete glayout;
		delete button;
	}

	


private:
	QGridLayout* glayout;
	QPushButton* button;
	Carte* carte;
};
//dialog = QtWidgets.QDialog()
//lay = QtWidgets.QVBoxLayout(dialog)
//label = QtWidgets.QLabel()
//lay.addWidget(label)
//pixmap = QtGui.QPixmap("/path/of/image")
//label.setPixmap(pixmap)
//dialog.exec_()


class buttonCarteVisu : public QPushButton {
	Q_OBJECT

public:
	buttonCarteVisu(const QString& text = "", QWidget* parent = nullptr, Carte* c = nullptr, int id = 0, std::string path="") : QPushButton(text, parent), carte(c), id(id), path(path) {
		connect(this, SIGNAL(clicked()), this, SLOT(showCard()));

		int r = 3;
		QSize size = QSize(20 * r, 13 * r);
		QIcon icon = QIcon(QString::fromStdString(path));
		this->setIcon(icon);
		this->setIconSize(size);
		this->setFixedSize(size);
		this->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			
		if (icon.isNull() ) {
			this->setText(QString::fromStdString(c->getNom()));
		}

		visu = new DialogVisu(this, carte,path);

	};
	~buttonCarteVisu() = default;

	void setId(int i) { id = i; }
	int getId(int i) { return id; }



	void setCarte(Carte* c) { carte = c; }
	Carte* getCarte() { return carte; }


public slots:

	void showCard() {
		if (display) { visu->hide(); display = false; }
		else { visu->show(); display = true; }
		
		//delete visu;
	}


private:
	Carte* carte;
	int id;
	std::string path;
	DialogVisu* visu = nullptr;
	bool display = false;


};

class buttonCarte : public QPushButton {

	Q_OBJECT
		// obliger pour connecter les slots + ne pas oublier de mettre les arguments des slots quand ils sont écrit dans connect

public:
	buttonCarte(const QString& text = "", QWidget* parent = nullptr, Carte* c = nullptr, int id = 0) : QPushButton(text, parent), carte(c), id(id) {
		connect(this, SIGNAL(clicked(bool)), this, SLOT(handleTriggered(bool)));
	};
	~buttonCarte() = default;

	void setId(int i) { id = i; }
	int getId(int i) { return id; }

	void setCarte(Carte* c) { carte = c; }
	Carte* getCarte() { return carte; }

signals:
	void triggered2(bool check, int id);

public slots:
	void handleTriggered(bool checked);


private:
	Carte* carte;
	int id;

};


class WidgetChoixMerveille : public QWidget {

public:
	void clicked_MerveilleChoisie(bool checked, int id);
	void Fin() { p->finChoixMerveille(); }

public:
	WidgetChoixMerveille(QT_7Wapp* parent = nullptr): p(parent) , QWidget(parent){
		mainLayout = new QGridLayout(this);
		label = new QLabel("");
		mainLayout->addWidget(label,3,0);
		this->setLayout(mainLayout);
		setButonMerveilles();
		choixMerveilleRound();
		updateAffichageMerveilles();
		
	};
	~WidgetChoixMerveille() {
		delete b1;
		delete mainLayout;
	}



private:
	QT_7Wapp* p;
	QGridLayout* mainLayout;
	buttonCarte* b1;
	QLabel* label;
	int nb_choix = 0;
	int joueurcourrant = 1;

	std::vector<buttonCarte*> listBoutonMerveille;
	int nb = 0;
	int nb_MerveilleRestante = 12;

	Carte** listMerveillesChoisies = nullptr;
	int nb_listMerveillesChoisies = 0;

	void setButonMerveilles() // initialise les boutons sans images, sans id
	{
		for (int i = 0; i < 4; i++) {
			listBoutonMerveille.push_back(new buttonCarte("", this, nullptr,i));
			mainLayout->addWidget(listBoutonMerveille[i],i/2,i%2);
			connect(listBoutonMerveille[i], &buttonCarte::triggered2, this ,&WidgetChoixMerveille::clicked_MerveilleChoisie);
			listBoutonMerveille[i]->setStyleSheet("background-color: rgba(255, 255, 255, 0);");

		}
	}

	void updateAffichageMerveilles();

	void choixMerveilleRound() {
		// choix de 4 merveilles parmis la list de carte
		listMerveillesChoisies = Controleur::getInstance().choisi4Merveilles(nb_MerveilleRestante);
		nb_MerveilleRestante -= 4;
		
		//set the button
		for (int i = 0; i < 4; i++) {
			listBoutonMerveille[i]->setCarte(listMerveillesChoisies[i]);
		}

	}

	void nextRound() {
		listMerveillesChoisies = Controleur::getInstance().choisi4Merveilles(nb_MerveilleRestante);
		for (int i = 0; i < 4; i++) {
			listBoutonMerveille[i]->setCarte(listMerveillesChoisies[i]);
		}
		//joueurcourrant = joueurcourrant % 2 + 1;

		updateAffichageMerveilles();

	}

	void finRound() {
		std::string listm = "";
		Joueur* j1 = Controleur::getInstance().getJoueur1();
		Carte** m = j1->getMerveilles();
		p->getUiJ(1)->setMerveilles(m);
		
		
		listm = "";
		Joueur* j2 = Controleur::getInstance().getJoueur2();
		m = j2->getMerveilles();
		p->getUiJ(2)->setMerveilles(m);

		QT_7Wapp::getInstance().setInstruction(" Fin du Choix des Merveilles");

		Fin();

	}
};