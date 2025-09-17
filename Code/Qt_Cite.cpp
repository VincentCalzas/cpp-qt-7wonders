#include "Qt_cite.h"

CiteWidget::CiteWidget(QWidget* parent)
        : QWidget(parent) {
    m_layout = new QVBoxLayout(this);
    setLayout(m_layout);
}

void CiteWidget::addCarte(Carte* carte) {
    CardWidget* cardWidget = new CardWidget(carte, 220, 350, this);
    m_layout->addWidget(cardWidget);
}
