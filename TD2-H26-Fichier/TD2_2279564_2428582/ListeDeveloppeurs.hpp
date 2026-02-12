#pragma once
#include "Developpeur.hpp"

class ListeDeveloppeurs
{
public:
	ListeDeveloppeurs();
	~ListeDeveloppeurs();

	void afficher() const;
	void ajouterDeveloppeur(Developpeur* developpeur);
	void retirerDeveloppeur(Developpeur* developpeur);

private:
	unsigned nElements;
	unsigned capacite;
	Developpeur** elements;
};
