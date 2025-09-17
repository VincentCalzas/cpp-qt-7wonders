#include <iostream>

// Classe mère
class Mere {
public:
    virtual void methodeCommune(int val) = 0;
   virtual ~Mere() {} // Nécessaire pour la destruction polymorphique
};

// Classe fille_1
class Fille_1 : public Mere {
public:
    Fille_1(int val) : val_1(val) {}
   void methodeCommune(int va) {
        std::cout << "Ceci est la méthode commune appelé depuis la fille 1 et de val = " << va << std::endl;
    }

    // Méthode spécifique a fille_1
    void methodeSpecifique_1() {
        std::cout << "Méthode spécifique fille 1 \n";
    }

private:
    int val_1;
};

// Classe fille_2
class Fille_2 : public Mere {
public:
    Fille_2(int val1,int val2) : val_1(val1), val_2(val2) {}
   void methodeCommune(int val) {
        std::cout << "Ceci est la méthode commune appelé depuis la fille 2 et de val = " << val<<std::endl;
    }

    // Méthode spécifique a fille_2
    void methodeSpecifique_2() {
        std::cout << "Méthode spécifique fille 2 \n";
    }
private:
    int val_1;
    int val_2;
};

int main() {
    const int taille = 2; // Taille du tableau
    Mere** tableauMeres = new Mere*[taille];

    // Ajout de formes au tableau
    tableauMeres[0] = new Fille_1(2);
    tableauMeres[1] = new Fille_2(2,3);

    // Utilisation de méthodes spécifiques aux classes filles
    for (size_t i = 0; i <2; i++){
        tableauMeres[i]->methodeCommune(4);
        if (Fille_1* fille = dynamic_cast<Fille_1*>(tableauMeres[i])) {
            fille->methodeSpecifique_1();
        }
    
        if (Fille_2* fille = dynamic_cast<Fille_2*>(tableauMeres[i])) {
            fille->methodeSpecifique_2();
        }
    }
    

    // Nettoyage de la mémoire (libération des ressources allouées dynamiquement)
    for (int i = 0; i < taille; ++i) {
        delete tableauMeres[i];
    }
    delete[] tableauMeres;

    return 0;
}
