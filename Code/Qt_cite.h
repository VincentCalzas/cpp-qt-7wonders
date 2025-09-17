#ifndef CITEWIDGET_H
#define CITEWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include "Carte.h"
#include "Controleur.h"
#include "Qt_Cartes.h"

class CiteWidget : public QWidget {
Q_OBJECT

public:
    CiteWidget(QWidget* parent = nullptr);
    void addCarte(Carte* carte);

private:
    QVBoxLayout* m_layout;
};

#endif // CITEWIDGET_H
