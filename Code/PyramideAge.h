#pragma once
#include <iostream>
#include <ostream>
#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QString>
#include <QPixmap>
#include <QSplitter>
#include <QGridLayout>
#include <QScrollArea>
#include <queue>
#include <string>
#include <sstream>
#include "Carte.h"
#include "Controleur.h"
#include "Plateau.h"
extern enum class Couleur;
extern class QT_7Wapp;


QWidget* createCardWidget(Carte* carte, int width, int height, QT_7Wapp* parent = nullptr);
QWidget* createPyramide_age1(QT_7Wapp* parent = nullptr);
QWidget* createPyramide_age2(QT_7Wapp* parent = nullptr);
QWidget* createPyramide_age3(QT_7Wapp* parent = nullptr);
