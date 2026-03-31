// chimie.cpp
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Flacon
{
private:
  string nom;
  double volume;
  double pH;

public:
  /*****************************************************
    Compléter le code à partir d'ici
  *******************************************************/
  Flacon(string n, double v, double p) : nom(n), volume(v), pH(p) {}

  ostream& etiquette(ostream& sortie) const {
      sortie << nom << " : " << volume << " ml, pH " << pH;
      return sortie;
  }

  double getVolume() const { return volume; }
  double getPH() const { return pH; }
  string getNom() const { return nom; }
};

ostream& operator<<(ostream& os, const Flacon& f) {
    return f.etiquette(os);
}

Flacon operator+(const Flacon& f1, const Flacon& f2) {
    string newNom = f1.getNom() + " + " + f2.getNom();
    double newVolume = f1.getVolume() + f2.getVolume();
    double c1 = f1.getVolume() * pow(10.0, -f1.getPH());
    double c2 = f2.getVolume() * pow(10.0, -f2.getPH());
    double newPH = -log10((c1 + c2) / newVolume);
    return Flacon(newNom, newVolume, newPH);
}

#ifdef BONUS
Flacon& operator+=(Flacon& f1, const Flacon& f2) {
    double c1 = f1.getVolume() * pow(10.0, -f1.getPH());
    double c2 = f2.getVolume() * pow(10.0, -f2.getPH());
    f1 = Flacon(f1.getNom() + " + " + f2.getNom(),
                f1.getVolume() + f2.getVolume(),
                -log10((c1 + c2) / (f1.getVolume() + f2.getVolume())));
    return f1;
}
#endif

/*******************************************
 * Ne rien modifier après cette ligne.
 *******************************************/

void afficher_melange(Flacon const& f1, Flacon const& f2)
{
  cout << "Si je mélange " << endl;
  cout << "\t\"" << f1 << "\"" << endl;
  cout << "avec" << endl;
  cout << "\t\"" << f2 << "\"" << endl;
  cout << "j'obtiens :" << endl;
  cout << "\t\"" << (f1 + f2) << "\"" << endl;
}

int main()
{
  Flacon flacon1("Eau", 600.0, 7.0);
  Flacon flacon2("Acide chlorhydrique", 500.0, 2.0);
  Flacon flacon3("Acide perchlorique",  800.0, 1.5);

  afficher_melange(flacon1, flacon2);
  afficher_melange(flacon2, flacon3);

  return 0;

}
