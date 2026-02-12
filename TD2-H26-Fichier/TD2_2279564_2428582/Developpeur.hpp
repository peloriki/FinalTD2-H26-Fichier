#pragma once
#include <string>
#include <utility>
#include "ListeJeux.hpp"

class Developpeur
{
public:
	explicit Developpeur(const std::string& nom);
	~Developpeur();

	std::string getNom() const;
	unsigned compterJeux(const ListeJeux& listeJeux) const;
	void mettreAJourListeJeux(const ListeJeux& listeJeux);
	void afficher() const;

private:
	std::pair<std::string, ListeJeux> paireNomJeux_;
};
