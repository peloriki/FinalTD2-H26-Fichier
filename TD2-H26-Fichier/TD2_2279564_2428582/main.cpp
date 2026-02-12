/*
 * INF1015 - Programmation orientée objet avancée
 * Travail dirigé No. 2 - Passage de paramètres, allocation dynamique, classes
 */

#include "Jeu.hpp"
#include "Designer.hpp"
#include "ListeDesigners.hpp"
#include "ListeJeux.hpp"
#include "Developpeur.hpp"
#include "ListeDeveloppeurs.hpp"
#include <iostream>
#include <fstream>
#include <span>
#include "cppitertools/range.hpp"
#include "bibliotheque_cours.hpp"
#include "verification_allocation.hpp"
#include "debogage_memoire.hpp"  // Ajout des numéros de ligne des "new" dans le rapport de fuites.  Doit être après les include du système, qui peuvent utiliser des "placement new" (non supporté par notre ajout de numéros de lignes).

using namespace std;
using namespace iter;

static constexpr unsigned CAPACITE_MINIMALE = 1;

#pragma region "Fonctions de base pour vous aider"
typedef uint8_t UInt8;
typedef uint16_t UInt16;
UInt8 lireUint8(istream& fichier)
{
	UInt8 valeur = 0;
	fichier.read((char*)&valeur, sizeof(valeur));
	return valeur;
}
UInt16 lireUint16(istream& fichier)
{
	UInt16 valeur = 0;
	fichier.read((char*)&valeur, sizeof(valeur));
	return valeur;
}
string lireString(istream& fichier)
{
	string texte;
	texte.resize(lireUint16(fichier));
	fichier.read((char*)&texte[0], streamsize(sizeof(texte[0])) * texte.length());
	return texte;
}
#pragma endregion

//TODO: Fonction qui cherche un designer par son nom dans une ListeJeux.  Devrait utiliser span.
Designer* trouverDesigner(const ListeJeux& listeJeux, const string& nom)
{
	for (Jeu* pJeu : span(listeJeux.elements, listeJeux.nElements))
	{
		for (Designer* pDesigner : span(pJeu->designers.elements, pJeu->designers.nElements))
		{
			if (pDesigner->nom == nom)
				return pDesigner;
		}
	}
	return nullptr;
}

static void changerTailleListeDesigners(ListeDesigners& liste, unsigned nouvelleCapacite)
{
	if (nouvelleCapacite == 0)
	{
		delete[] liste.elements;
		liste.elements = nullptr;
		liste.capacite = 0;
		liste.nElements = 0;
		return;
	}
	Designer** nouveauTableau = new Designer*[nouvelleCapacite];
	for (unsigned i : range(liste.nElements))
		nouveauTableau[i] = liste.elements[i];
	delete[] liste.elements;
	liste.elements = nouveauTableau;
	liste.capacite = nouvelleCapacite;
}

static void ajouterDesigner(ListeDesigners& liste, Designer* designer)
{
	if (liste.nElements >= liste.capacite)
	{
		unsigned nouvelleCapacite = (liste.capacite != 0) ? (liste.capacite * 2) : CAPACITE_MINIMALE;
		changerTailleListeDesigners(liste, nouvelleCapacite);
	}
	liste.elements[liste.nElements] = designer;
	liste.nElements++;
}

// Conservée pour symétrie avec ajouterDesigner et pour usage futur (ex. retrait d'un designer d'un jeu).
[[maybe_unused]] static void enleverDesigner(ListeDesigners& liste, Designer* designer)
{
	for (unsigned i : range(liste.nElements))
	{
		if (liste.elements[i] == designer)
		{
			liste.elements[i] = liste.elements[liste.nElements - 1];
			liste.nElements--;
			return;
		}
	}
}

//TODO: Fonction qui change la taille du tableau de jeux de ListeJeux.
static void changerTailleListeJeux(ListeJeux& liste, unsigned nouvelleCapacite)
{
	if (nouvelleCapacite == 0)
	{
		delete[] liste.elements;
		liste.elements = nullptr;
		liste.capacite = 0;
		liste.nElements = 0;
		return;
	}
	Jeu** nouveauTableau = new Jeu*[nouvelleCapacite];
	for (unsigned i : range(liste.nElements))
		nouveauTableau[i] = liste.elements[i];
	delete[] liste.elements;
	liste.elements = nouveauTableau;
	liste.capacite = nouvelleCapacite;
}

//TODO: Fonction pour ajouter un Jeu à ListeJeux.
static void ajouterJeu(ListeJeux& liste, Jeu* jeu)
{
	if (liste.nElements >= liste.capacite)
	{
		unsigned nouvelleCapacite = (liste.capacite != 0) ? (liste.capacite * 2) : CAPACITE_MINIMALE;
		changerTailleListeJeux(liste, nouvelleCapacite);
	}
	liste.elements[liste.nElements] = jeu;
	liste.nElements++;
}

//TODO: Fonction qui enlève un jeu de ListeJeux.
static void enleverJeu(ListeJeux& liste, Jeu* jeu)
{
	for (unsigned i : range(liste.nElements))
	{
		if (liste.elements[i] == jeu)
		{
			liste.elements[i] = liste.elements[liste.nElements - 1];
			liste.nElements--;
			return;
		}
	}
}

Designer* lireDesigner(istream& fichier, ListeJeux& listeJeux, Jeu* jeu)
{
	Designer designer = {};
	designer.nom = lireString(fichier);
	designer.anneeNaissance = lireUint16(fichier);
	designer.pays = lireString(fichier);
	designer.listeJeuxParticipes = {};

	//TODO: Ajouter en mémoire le designer lu. Il faut revoyer le pointeur créé.
	// TIP: Afficher un message lorsque l'allocation du designer est réussie pour aider au débogage.
	// Vous pouvez enlever l'affichage une fois que le tout fonctionne.
	Designer* ptrDesigner = trouverDesigner(listeJeux, designer.nom);
	if (ptrDesigner == nullptr)
	{
		ptrDesigner = new Designer{ designer.nom, designer.anneeNaissance, designer.pays, {} };
	}
	ajouterDesigner(jeu->designers, ptrDesigner);
	ajouterJeu(ptrDesigner->listeJeuxParticipes, jeu);
	
	return ptrDesigner;  //TODO: Retourner le pointeur vers le designer crée.
}

Jeu* lireJeu(istream& fichier, ListeJeux& listeJeux)
{
	//TODO: Ajouter en mémoire le jeu lu. Il faut revoyer le pointeur créé.
	// TIP: Afficher un message lorsque l'allocation du jeu est réussie pour aider au débogage.
	// Vous pouvez enlever l'affichage une fois que le tout fonctionne.
	Jeu* jeu = new Jeu{};
	jeu->titre = lireString(fichier);
	jeu->anneeSortie = lireUint16(fichier);
	jeu->developpeur = lireString(fichier);
	unsigned nDesigners = lireUint8(fichier);
	jeu->designers = {};

	for ([[maybe_unused]] unsigned i : range(nDesigners))
	{
		lireDesigner(fichier, listeJeux, jeu);  //TODO: Mettre le designer dans la liste des designer du jeu.
		//TODO: Ajouter le jeu à la liste des jeux auquel a participé le designer.
	}
	return jeu;  //TODO: Retourner le pointeur vers le nouveau jeu.
}

ListeJeux creerListeJeux(const string& nomFichier)
{
	ifstream fichier(nomFichier, ios::binary);
	fichier.exceptions(ios::failbit);
	unsigned nElements = lireUint16(fichier);
	ListeJeux listeJeux = {};
	listeJeux.nElements = 0;
	listeJeux.capacite = 0;
	listeJeux.elements = nullptr;

	for ([[maybe_unused]] unsigned n : range(nElements))
	{
		Jeu* jeu = lireJeu(fichier, listeJeux);  //TODO: Ajouter le jeu à la ListeJeux.
		ajouterJeu(listeJeux, jeu);
	}
	return listeJeux;  //TODO: Renvoyer la ListeJeux.
}

//TODO: Fonction pour détruire un jeu (libération de mémoire allouée).
// TIP: Afficher un message lorsque le jeu est détruit pour aider au débogage.
// Vous pouvez enlever l'affichage une fois que le tout fonctionne.
static void detruireJeu(Jeu* jeu)
{
	for (Designer* pDesigner : span(jeu->designers.elements, jeu->designers.nElements))
	{
		Designer* d = pDesigner;
		enleverJeu(d->listeJeuxParticipes, jeu);
		if (d->listeJeuxParticipes.nElements == 0)
		{
			delete[] d->listeJeuxParticipes.elements;
			d->listeJeuxParticipes.elements = nullptr;
			delete d;
		}
	}
	delete[] jeu->designers.elements;
	delete jeu;
}

//TODO: Fonction pour détruire une ListeJeux et tous ses jeux.
static void detruireListeJeux(ListeJeux& listeJeux)
{
	for (Jeu* pJeu : span(listeJeux.elements, listeJeux.nElements))
		detruireJeu(pJeu);
	delete[] listeJeux.elements;
	listeJeux.elements = nullptr;
	listeJeux.nElements = 0;
	listeJeux.capacite = 0;
}

//TODO: Fonction pour afficher les infos d'un designer.
static void afficherDesigner(const Designer* designer)
{
	cout << "  " << designer->nom << ", " << designer->anneeNaissance << " (" << designer->pays << ")" << endl;
}

//TODO: Fonction pour afficher les infos d'un jeu ainsi que ses designers.
static void afficherJeu(const Jeu* jeu)
{
	cout << jeu->titre << " (" << jeu->anneeSortie << ")" << endl;
	cout << "  Developpeur : " << jeu->developpeur << endl;
	cout << "  Designers :" << endl;
	for (Designer* pDesigner : span(jeu->designers.elements, jeu->designers.nElements))
		afficherDesigner(pDesigner);
}

//TODO: Fonction pour afficher tous les jeux de ListeJeux, séparés par un ligne.
// Votre ligne de séparation doit être différent de celle utilisée dans le main.
static void afficherListeJeux(const ListeJeux& listeJeux)
{
	static const string ligneSeparationListe = "\n\033[36m----------------------------------------\033[0m\n";
	for (Jeu* pJeu : span(listeJeux.elements, listeJeux.nElements))
	{
		afficherJeu(pJeu);
		cout << ligneSeparationListe;
	}
}

#pragma region "Partie 2 - Classes Developpeur et ListeDeveloppeurs"

Developpeur::Developpeur(const string& nom) : paireNomJeux_(nom, {})
{
	paireNomJeux_.second.nElements = 0;
	paireNomJeux_.second.capacite = 0;
	paireNomJeux_.second.elements = nullptr;
}

Developpeur::~Developpeur()
{
	delete[] paireNomJeux_.second.elements;
	paireNomJeux_.second.elements = nullptr;
	paireNomJeux_.second.nElements = 0;
	paireNomJeux_.second.capacite = 0;
}

string Developpeur::getNom() const
{
	return paireNomJeux_.first;
}

unsigned Developpeur::compterJeux(const ListeJeux& listeJeux) const
{
	unsigned compte = 0;
	for (Jeu* pJeu : span(listeJeux.elements, listeJeux.nElements))
	{
		if (pJeu->developpeur == paireNomJeux_.first)
			compte++;
	}
	return compte;
}

void Developpeur::mettreAJourListeJeux(const ListeJeux& listeJeux)
{
	delete[] paireNomJeux_.second.elements;
	paireNomJeux_.second.nElements = 0;
	unsigned nJeux = compterJeux(listeJeux);
	paireNomJeux_.second.capacite = (nJeux != 0) ? nJeux : CAPACITE_MINIMALE;
	paireNomJeux_.second.elements = new Jeu*[paireNomJeux_.second.capacite];
	for (Jeu* pJeu : span(listeJeux.elements, listeJeux.nElements))
	{
		if (pJeu->developpeur == paireNomJeux_.first)
		{
			paireNomJeux_.second.elements[paireNomJeux_.second.nElements] = pJeu;
			paireNomJeux_.second.nElements++;
		}
	}
}

void Developpeur::afficher() const
{
	cout << paireNomJeux_.first << " a fait " << paireNomJeux_.second.nElements << " jeu(x)." << endl;
	for (Jeu* pJeu : span(paireNomJeux_.second.elements, paireNomJeux_.second.nElements))
		cout << "  - " << pJeu->titre << endl;
}

ListeDeveloppeurs::ListeDeveloppeurs() : nElements(0), capacite(0), elements(nullptr) {}

ListeDeveloppeurs::~ListeDeveloppeurs()
{
	delete[] elements;
	elements = nullptr;
	nElements = 0;
	capacite = 0;
}

void ListeDeveloppeurs::afficher() const
{
	for (Developpeur* pDev : span(elements, nElements))
		pDev->afficher();
}

void ListeDeveloppeurs::ajouterDeveloppeur(Developpeur* developpeur)
{
	for (unsigned i : range(nElements))
	{
		if (elements[i] == developpeur)
			return;
	}
	if (nElements >= capacite)
	{
		unsigned nouvelleCapacite = (capacite != 0) ? (capacite * 2) : CAPACITE_MINIMALE;
		Developpeur** nouveauTableau = new Developpeur*[nouvelleCapacite];
		for (unsigned i : range(nElements))
			nouveauTableau[i] = elements[i];
		delete[] elements;
		elements = nouveauTableau;
		capacite = nouvelleCapacite;
	}
	elements[nElements] = developpeur;
	nElements++;
}

void ListeDeveloppeurs::retirerDeveloppeur(Developpeur* developpeur)
{
	for (unsigned i : range(nElements))
	{
		if (elements[i] == developpeur)
		{
			elements[i] = elements[nElements - 1];
			nElements--;
			return;
		}
	}
}

#pragma endregion

int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv)
{
#pragma region "Bibliothèque du cours"
	// Permet sous Windows les "ANSI escape code" pour changer de couleur
	// https://en.wikipedia.org/wiki/ANSI_escape_code ; les consoles Linux/Mac
	// les supportent normalement par défaut.
	bibliotheque_cours::activerCouleursAnsi();
#pragma endregion

	ListeJeux listeJeux = creerListeJeux("jeux.bin");  //TODO: Appeler correctement votre fonction de création de la liste de jeux.

	static const string ligneSeparation = "\n\033[35m════════════════════════════════════════\033[0m\n";
	cout << ligneSeparation << endl;
	cout << "Premier jeu de la liste :" << endl;
	//TODO: Afficher le premier jeu de la liste (en utilisant la fonction).  Devrait être Chrono Trigger.
	if (listeJeux.nElements != 0)
		afficherJeu(listeJeux.elements[0]);

	cout << ligneSeparation << endl;
	//TODO: Appel à votre fonction d'affichage de votre liste de jeux.
	cout << "Tous les jeux :" << endl;
	afficherListeJeux(listeJeux);

	cout << ligneSeparation << endl;
	//TODO: Faire les appels à toutes vos fonctions/méthodes pour voir qu'elles fonctionnent et avoir 0% de lignes non exécutées dans le programme (aucune ligne rouge dans la couverture de code; c'est normal que les lignes de "new" et "delete" soient jaunes).  Vous avez aussi le droit d'effacer les lignes du programmes qui ne sont pas exécutée, si finalement vous pensez qu'elle ne sont pas utiles.
	cout << "Partie 2 - ListeDeveloppeurs :" << endl;
	ListeDeveloppeurs listeDeveloppeurs;
	Developpeur* devSquare = new Developpeur("Square");
	devSquare->mettreAJourListeJeux(listeJeux);
	listeDeveloppeurs.ajouterDeveloppeur(devSquare);
	Developpeur* devNintendo = new Developpeur("Nintendo");
	devNintendo->mettreAJourListeJeux(listeJeux);
	listeDeveloppeurs.ajouterDeveloppeur(devNintendo);
	listeDeveloppeurs.ajouterDeveloppeur(devSquare);
	listeDeveloppeurs.afficher();
	listeDeveloppeurs.retirerDeveloppeur(devNintendo);
	cout << "Apres retrait de Nintendo :" << endl;
	listeDeveloppeurs.afficher();
	delete devNintendo;
	delete devSquare;

	//TODO: Détruire tout avant de terminer le programme.  Devrait afficher "Aucune fuite detectee." a la sortie du programme; il affichera "Fuite detectee:" avec la liste des blocs, s'il manque des delete.
	detruireListeJeux(listeJeux);
}
