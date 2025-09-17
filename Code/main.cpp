#include "QT_7Wapp.h"
#include <QtWidgets/QApplication>
#include "Controleur.h"


int main(int argc, char *argv[])
{//testpush

    Controleur::getInstance().initCarte(); //marche que si initCarte et initMerveille sont modifie en public 
    Controleur::getInstance().initMerveille();
    Controleur::getInstance().initJetonsProgres();

   

    QApplication a(argc, argv);
    QT_7Wapp::getInstance().show();
 

    QT_7Wapp::getInstance().lancerParti();

    /*QT_7Wapp w;
    w.show();*/
    return a.exec();
}
